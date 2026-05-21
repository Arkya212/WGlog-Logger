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

So if you inherit from std::basic_streambuf<CharT> using protected inheritance, then yes: all of its public and protected members become protected in your LogBuffer. That means you can still call pptr(), epptr(), etc. inside LogBuffer, but you cannot pass a LogBuffer *to std::ostream, because std::ostream expects a std::streambuf* and the conversion is blocked.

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

- A function if evaluated at compile time returns constexpr, so that types tells if it can run at compile time (before ./main is loaded in process memory)
- static can be declared inside a class, but initialized outside it. After C++17, we have static inline which can initialize it inside a function

---

Template magic and how its evaluated at runtime
---

```cpp
#include <unistd.h>

template <bool ColorEnabled>
class Logger {
public:
    void log(const char* msg) {
        if constexpr (ColorEnabled) {
            // Compile-time optimized colored output path
        } else {
            // Compile-time optimized plain text path
        }
    }
};

// Runtime bridge function
void do_logging(const char* msg) {
    if (isatty(STDOUT_FILENO)) {
        Logger<true> logger;
        logger.log(msg);
    } else {
        Logger<false> logger;
        logger.log(msg);
    }
}
```

You are asking the exact right question. This is the core magic of how templates and runtime code interact in C++.
The compiler does not decide which block to discard at runtime. It discarded the blocks at compile time, long before ./main ever loaded into memory.
Because it happened at compile time, the compiler generated both versions of the function and put both of them into your binary file. At runtime, the program simply uses a standard runtime if/else statement to choose which already-compiled function to run.
Here is the exact breakdown of how this works across both stages:

## Phase 1: Inside the Compiler (Creating ./main)

When you run g++ main.cpp -o main, the compiler sees your bridge function do_logging. It notices you requested two different variations of the logger.
It duplicates and compiles your template code into two separate, frozen functions in the final binary:

   1. Function A (Logger<true>::log)

- The compiler processes if constexpr (true).
  - It throws away the plain text code.
  - Result in binary: A clean, optimized function that only knows how to print colors.

   1. Function B (Logger<false>::log)

- The compiler processes if constexpr (false).
  - It throws away the colored text code.
  - Result in binary: A clean, optimized function that only knows how to print plain text.

## Phase 2: Inside Memory (Running ./main)

When you execute ./main, your binary file contains both Function A and Function B.
When the CPU hits the do_logging function, it executes a completely standard, normal runtime if statement based on the system call:

void do_logging(const char* msg) {
    if (isatty(1)) {         // 1. Runtime system check happens here
        // 2. The CPU jumps directly to Function A (Color only)
        Logger<true> logger;
        logger.log(msg);
    } else {
        // 3. The CPU jumps directly to Function B (Plain text only)
        Logger<false> logger;
        logger.log(msg);
    }
}

## The Misconception

- What does NOT happen: The application does not modify its own machine code or rewrite itself in memory when it detects the terminal.
- What DOES happen: The application contains a fork in the road (if (isatty)). Both paths of the fork lead to completely different, highly-optimized, pre-compiled functions.

If you want to see how this looks under the hood, let me know:

- Would you like to see the pseudo-assembly/C code of what the compiler actually outputs to the binary?
- Do you want to optimize this so the isatty check only runs once at startup instead of every time a message is logged?

The compiler evaluates if constexpr by looking only at the template argument (ColorEnabled) during compilation. It completely ignores isatty() when processing the if constexpr block.
Here is exactly how the compiler separates the two steps to make this work:

## Step 1: The Compiler Creates Two Independent Functions

When the compiler reads your code, it sees that do_logging requests two different versions of the template. It compiles them one by one as completely separate entities:

- Entity 1: Logger<true>::log
The compiler substitutes ColorEnabled with true.
It reads: if constexpr (true).
Because true is known at compile time, the compiler discards the else branch.
- Entity 2: Logger<false>::log
The compiler substitutes ColorEnabled with false.
It reads: if constexpr (false).
Because false is known at compile time, the compiler discards the if branch.

At this point, if constexpr has finished its job. It does not exist in the final binary file.

## Step 2: The Compiler Links Them to a Normal Runtime if

Now, the compiler generates the code for the do_logging function. It replaces your template calls with the actual machine-code functions it just generated in Step 1:

// This is what the compiler actually writes into your binary file:void do_logging(const char* msg) {
    if (isatty(STDOUT_FILENO)) { // Normal RUNTIME check
        // Calls the pre-compiled, color-only function
        Logger_True_Log(msg);
    } else {
        // Calls the pre-compiled, plain-text-only function
        Logger_False_Log(msg);
    }
}

## The Key Takeaway

if constexpr is not evaluating isatty().

   1. if constexpr evaluates the compile-time constant ColorEnabled to generate two specialized functions.
   2. The standard, runtime if evaluates isatty() to choose which of those two pre-generated functions to run.

Would you like to see how to cache the isatty() result in a global pointer or function so your code doesn't execute a slow system call on every single log line?

---

## Designing a tempalte for Compile Time and RunTime and saving a mem leak

---

## The Core Challenge

The goal was to create a logging framework that can accept a custom file utility object (WglogFile), validate its type strictly at compile time, but defer expensive file system and operating system activities until runtime.
Achieving this required careful separation of compile-time meta-programming (types and routing) and runtime execution (disk checks and resource safety)
------------------------------

## 1. The Execution Flow: Compile-Time vs. Runtime

Here is exactly how the compiler splits the workload when a user calls:
LOG << wglog::WglogFile("app.log");

[USER CODE] LOG << wglog::WglogFile("app.log")

     |
     v
=================== COMPILE TIME ===================

 1. Constructor Validation:
    Compiler checks if "app.log" satisfies `FileChecker`. It matches `const char*`.
    The `constexpr` constructor is approved.
     |
     v
 2. Type Deduction inside Logger:
    `LOG << argument` calls the template function `parse_argument(T&& arg)`.
    `T` is deduced as the type `wglog::WglogFile`.

     |
     v
 3. Metaprogramming Routing (`if constexpr`):
    The compiler evaluates `if constexpr (wglog::IsWglogFile<RawT>)`.
    Because `RawT` is `WglogFile`, this evaluation is **TRUE**.
     |
     v
 4. Code Generation:
    The compiler generates code to execute the `true` branch.
    The `else` branches are completely discarded and dropped from the binary.

     |
     v
===================== RUNTIME =====================
 5. Object Assembly:
    A temporary `WglogFile` object is created.
    It holds only the path string. `fsz` is 0. No disk activity has occurred yet.
     |
     v
 6. Forwarding and Ownership Transfer:
    `std::forward<T>(arg)` executes. Because `arg` is already a `WglogFile`,
    the compiler bypasses your path constructor and invokes the implicit
    **Move Constructor**. The string data is moved into `log_file_item`.
     |
     v
 7. Deferred Execution:
    `log_file_item.checkFileStatusRuntime()` is called.
    The CPU finally contacts the OS kernel, checks permissions, and queries the disk for `fs::file_size`.

------------------------------

## 2. How std::forward<T>(arg) Behaved With the Wrapper

When you used the following pattern:

if constexpr (wglog::IsWglogFile<RawT>) {
    auto log_file_item = std::forward<T>(arg);
}

You wondered whether arg represents the inner file path string or the outer WglogFile struct.

- arg represents the entire struct: Because the if constexpr branch evaluates to true, the compiler already knows that the user passed a fully-formed WglogFile wrapper object into the function.
- The constructor is bypassed: When you pass an object of type X to initialize a new variable of type X, C++ uses its built-in copy or move mechanics. It does not invoke your templated const char* constructor. It executes a low-overhead, bitwise move of the data members from arg into log_file_item.

------------------------------

## 3. How We Avoided a Memory Vulnerability (Dangling Pointer / UB)

In your original implementation, the struct used a raw pointer to keep track of the file:

// ❌ The Vulnerable Designconst char*file_path;
if constexpr (std::is_convertible_v<T, const char*>) {
    file_path = file;
} else {
    file_path = file.c_str(); // CRITICAL FAULT
}

## The Bug Mechanism

If a developer passed a temporary std::string object into the log statement (WglogFile(std::string("test.log"))), the following chain reaction occurred:

   1. file.c_str() returned a direct pointer to the internal character array managed by that temporary std::string.
   2. file_path copied that raw pointer address.
   3. The constructor completed, and the expression finished executing.
   4. Because the std::string was a temporary object, its destructor ran immediately, freeing its internal buffer from memory.
   5. file_path was left as a dangling pointer pointing to unallocated memory.

When the logging pipeline attempted to call checkFileStatusRuntime() milliseconds later, the application would experience an immediate Segmentation Fault (Crash) or silently read garbage memory values (Undefined Behaviour). This isn't technically a memory leak (where memory is lost but remains allocated); it is a premature deallocation vulnerability.

## The Fix

We replaced const char* file_path with a managed resource container: std::string file_path.

//  The Safe Designstd::string file_path;
template <typename T>explicit constexpr WglogFile(T&& file) : file_path(std::forward<T>(file)) {}

By leveraging RAII (Resource Acquisition Is Initialization):

- If a user passes a string literal ("app.log"), std::string allocates internal memory and copies the text.
- If a user passes a temporary std::string, std::forward triggers the std::string move constructor. This transfers ownership of the character buffer directly into the struct with zero allocation overhead.
- The file path data is guaranteed to stay alive in memory exactly as long as your WglogFile object exists, completely neutralizing the dangling pointer threat.

Would you like to explore how to optimize this storage further using C++20's std::string_view if you can guarantee the lifetime of your input strings?

---

## The Problem of Binding to Any argument triggering infinite recursion at compile time

---
The reason Args&&... failed while T&& worked comes down to implicit conversions and how the C++ compiler picks the best matching function (Overload Resolution).

## 1. Args&&... is an Exact Match for Everything

When you passed wglog::WglogFile("open.txt"), the compiler had to choose between your two original overloads:

   1. log_formatted(Severity, const char*, int, Args&&...)
   2. log_formatted(Severity, const char*, int, std::string_view, Args&&...)

Because Args&&... can bind to absolutely anything without any conversions, it is considered an exact match.
To pick the second overload, the compiler would have to implicitly convert your wglog::WglogFile temporary object into a std::string_view. Since an exact match (Args&&...) requires zero conversions, the compiler greedily selected the first overload every single time. This triggered the infinite recursion and caused the hang.

## 2. Why T&& Fixed It

In C++, a non-variadic template (template <typename T>) is considered more specialized than a variadic template (template <typename... Args>).
When you introduced T&&:

- The compiler saw a single argument being passed.
- It had to choose between a function taking exactly one template argument (T&&) and a function taking an indefinite parameter pack (Args&&...).
- The rules of C++ state that a fixed-length template is a better match than a variadic pack.

By matching T&&, the compiler was forced into your new base-case function, which manually inserted the missing "{}" string view and broke the infinite loop.

## 3. Why the Temporary Failed Initially

When you tried WGLOGFILE(wglog::WglogFile("open.txt")) with your old Args&&... setup, it failed because the infinite runtime recursion hit a wall.
When you switched to a named variable (file), you gave it an lvalue type. If you were still using the unconstrained Args&&... code at that exact moment, it would still match Args&&..., but changing the code to T&& completely solved the type-matching hierarchy for both temporaries and named variables.
Would you like to see how to use C++ Concepts (requires) to clean this up further so you only need one master function instead of multiple overloads?
