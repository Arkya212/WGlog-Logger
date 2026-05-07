- Each of the dirs under src/ is compiled as separate library
- during add_library, we make the new library and link it to other libraries.
- target_include_directories() does creation and target_link_directories() does the linking.
- Only add_subdirectry() goes in CMake of src/ because it just includes. All linking etc happens in CMake of individual libraries.
- So there is Not global name for all the libraries of src/
- you can make a library from only .h files! In modern CMake, these are called Interface Libraries
  - In root of include/ just define add_library()
  - In subdirs, add_library and target_include_directories.

- target_include_directories() function point to include path.
  - This allows: #include "config/settings.h":
target_include_directories(WGlogSrcLib PUBLIC "${CMAKE_SOURCE_DIR}/include")

- If you strictly want #include "settings.h" (without the folder name): target_include_directories(WGlogSrcLib PUBLIC "${CMAKE_SOURCE_DIR}/include/config")

- So, best way is to have a common library and the call the function target_include_directories() and point it to include/. This will build all the files as Interface Library, which will be optimized during linking

- When building a library, add_subdirectories() in root CMake folder always, and include should be built before src to prevent any unrecognized errors.

- If a.h is in inc/A/ and b.h is in inc/ then writing #include "b.h" will work. Compiler searches path like that.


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

So if you inherit from std::basic_streambuf<CharT> using protected inheritance, then yes: all of its public and protected members become protected in your LogBuffer. That means you can still call pptr(), epptr(), etc. inside LogBuffer, but you cannot pass a LogBuffer* to std::ostream, because std::ostream expects a std::streambuf* and the conversion is blocked.

That’s why your _internal_stream{&_logbuf} line fails unless you use public inheritance. With public inheritance, LogBuffer<char>* can be treated as a std::streambuf*, which is exactly what std::ostream needs.
