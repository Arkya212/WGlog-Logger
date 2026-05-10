- In C++, composition is almost always better than inheritance for a logger, especially in a destructor-based design.If LogStreamProxy inherits from your Formatter, you tightly couple the "stream management" to the "text processing." It also makes the destructor even heavier.Instead, let the LogStreamProxy use the Formatter as a tool.

---

## The C++ Language Issues

---

- Why using namespace classLogger doesn't work?
- For singletons there are 3 ways to declare: Ref, pointer, Mayer's singleton
- This error occurs because you are trying to initialize a static member variable directly inside the class definition, which is generally not allowed in C++ for "non-integral" types (like your custom class reference) unless they are constexpr
- to access singleton objkect we alwats need to have stativ valraibels?

- Namespace issues and Concept of Internal Linkage
namespace {
    template<class T, class CharT> class LogBuffer;
}

// later, outside the namespace
template<class T, class CharT>
class LogBuffer : public std::basic_streambuf<CharT> {
    // definition
};
then you’ve actually declared two different classes:

::(anonymous)::LogBuffer (inside the anonymous namespace, private to that file)

::LogBuffer (global scope, visible everywhere)

They are unrelated types. That’s why the compiler is confused.

- Inheritance Issues.

So if you inherit from std::basic_streambuf<CharT> using protected inheritance, then yes: all of its public and protected members become protected in your LogBuffer. That means you can still call pptr(), epptr(), etc. inside LogBuffer, but you cannot pass a LogBuffer*to std::ostream, because std::ostream expects a std::streambuf* and the conversion is blocked.

That’s why your _internal_stream{&_logbuf} line fails unless you use public inheritance. With public inheritance, LogBuffer<char>*can be treated as a std::streambuf*, which is exactly what std::ostream needs.

-----------------------

Formatter Lib Design
-----------------------

- We can have a Formatter Base class and other classes will inherit diff strategies from it like checking utf8 valid, Formatting Vectorchar, formatting diff strings, vectors, containers etc.

- This is risky code. glog_msg points to buff. But if buff overflows and reallocates, the glog_msg will become null (old mem is freed). Because glog_msg is a view pointing to that old memory, as soon as the vector grows, glog_msg becomes a dangling pointer mid-format.

```cpp
std::string_view format(std::vector<char>& buff)
    {
        std::string_view glog_msg {buff.data(), buff.size()};
        fmt::format_to(std::back_inserter(buff),
                    "WLOG_START | Data: {} | WLOG_END", glog_msg);
        
        return glog_msg;
    }
```

- In C++, you must not call virtual functions of the class being destroyed (Class A) inside its own destructor, as the object is already partially dismantled. However, calling a virtual function on a different object (like the formatter strategy) is perfectly safe and standard practice. <https://stackoverflow.com/questions/12092933/calling-virtual-function-from-destructor>

---

The consteval flaw
---

To understand why your code broke, we have to look at the transition from Templates (which are old) to Consteval (which is new) and how libfmt bridges the two.

## 1. The Theory: What is consteval?

Introduced in C++20, consteval specifies an Immediate Function.

- The Rule: Any call to a consteval function must produce a compile-time constant. If the compiler cannot resolve the result at compile-time, it is a hard error.
- The Difference: Unlike constexpr (which can run at runtime if needed), consteval must run at compile-time.

## 2. How fmt uses consteval

In modern libfmt, the fmt::format function looks roughly like this:

template <typename... Args>void format(fmt::format_string<Args...> fmt, Args&&... args);

The magic is in fmt::format_string<Args...>. Its constructor is marked consteval.
When you call fmt::format("hello {}", 42), the compiler:

   1. Sees the string "hello {}".
   2. Passes it to the consteval constructor of format_string.
   3. That constructor parses the string at compile-time, counts the {} markers, and compares them against the number of Args.
   4. If they don't match, the consteval function "fails" to produce a constant, and you get a compile-time error.

## 3. The Interaction: Why your code failed

When you wrote:

template <typename... Args>void log_formatted(..., std::string_view format_str, Args&&... args) {
    fmt::format(format_str, args...); // ERROR!
}

- fmt::format expects a format_string (which requires a consteval input).
- format_str is a parameter to your function. Even though your function is a template, the value of format_str is treated as runtime data within the body of that function.
- The Clash: You are trying to pass "runtime data" into a consteval constructor. This is illegal. A consteval function cannot "see" a variable unless that variable is itself a constexpr constant.

## 4. Templates: Compile-time vs. Runtime

You asked: Templates are compile-time things, how do they support runtime things?
Think of a template as a factory.

- Compile-time (The Factory): The compiler uses the template to "stamp out" a real function (instantiation) based on the Types you provided (e.g., std::vector<int>).
- Runtime (The Product): Once the function is stamped out, it’s just a normal function. The Values passed into it (like your format_str) are just bytes in memory at runtime.

The "In-Between":
To bridge this, C++ uses Template Arguments for compile-time values and Function Arguments for runtime values. libfmt tries to force a Function Argument to act like a Template Argument using consteval, which is why it only works with string literals (which are constants).

## Summary of the Error Chain

   1. Your Function: Takes format_str as a runtime argument.
   2. Inside: You call fmt::format.
   3. The Requirement: fmt::format demands its first argument be valid at compile-time.
   4. The Failure: The compiler says: "I can't guarantee what format_str contains until the program actually runs, so I cannot run the compile-time checks requested by fmt."

The Fix (fmt::runtime): This explicitly opts out of the consteval check, telling the compiler: "Skip the compile-time validation; I'll take the risk at runtime."
Do you want to see how to use source_location to automatically capture the file and line number so you don't have to pass them manually?

Yes, using fmt::runtime introduces a small overhead compared to standard fmt::format with a literal, but likely not for the reason you might expect.

## 1. The Myth: Validation Overhead

By default, the "compile-time" version of fmt::format actually parses the format string twice: [1, 2]

- At Compile Time: For safety checks (via consteval).
- At Runtime: To actually execute the formatting logic. [1, 3, 4]

Because the default fmt::format still parses the string at runtime, switching to fmt::runtime doesn't magically make the formatting itself slower—it just skips the compile-time safety check. [1, 4, 5]

## 2. The Real Performance Difference: FMT_COMPILE

If you are worried about tight loops, the true comparison isn't fmt::format vs fmt::runtime. It is fmt::format vs FMT_COMPILE. [3, 6]

- Standard fmt::format (Literal or Runtime): Parses the format string during execution to find {} markers. In a tight loop, this parsing happens every single time.
- FMT_COMPILE (Macro/UDL): "Bakes" the format string into a specialized object at compile-time. It generates code that "knows" where the arguments go without ever parsing the string at runtime. This is significantly faster in tight loops. [1, 3, 4, 7, 8]

## 3. Will it slow you down?

In a logging library, the bottleneck is almost always I/O (writing to a file, console, or network), not the string parsing. [6, 9]

- Negligible Impact: If you are logging to a file, the cost of fmt::runtime is invisible compared to the kernel call to write().
- High Performance: If you are formatting millions of strings per second into a memory buffer without printing them, fmt::runtime will be slower than FMT_COMPILE, but it is still roughly 50% faster than printf. [10]

## Summary Recommendation

| Feature [4, 9, 11, 12, 13] | Safety Check | Runtime Parsing | Speed |
|---|---|---|---|
| fmt::format("...") | Compile-time | Yes | Fast |
| fmt::runtime(str) | None | Yes | Fast |
| FMT_COMPILE("...") | Compile-time | No | Fastest |

Since your log_formatted function is designed to handle dynamic strings (because of your prepare_args transformation), fmt::runtime is your only viable path. The overhead will be entirely negligible compared to the rest of your logging infrastructure. [9, 11, 14]
Would you like to see how to use fmt::memory_buffer to further optimize the performance of your LogStreamProxy?

---

Pair And the reason for wrapper
---

```cpp
#include <iostream>
#include <utility> // Required for std::pair

template <typename PairType>
struct WglogPair {
    const PairType& pair_ref; // Reference to the original pair

    // Constructor is required to initialize the reference
    WglogPair(const PairType& p) : pair_ref(p) {}
};

int main() {
    // 1. Create an original pair
    std::pair<int, std::string> myPair = {1, "original"};

    // 2. Pass it to your struct (stores a reference, not a copy)
    WglogPair<std::pair<int, std::string>> logger(myPair);

    // 3. Accessing through the reference
    std::cout << "Through ref: " << logger.pair_ref.second << std::endl;

    return 0;
}
```
