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
