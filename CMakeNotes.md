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

- Now, how to use CMake to enforce variables about paths: Make a configured/ and call configured_files() CMake function highlighting the name of auto generated file there. Then bind that as an Interface to Headers library to help cmake point to file to look for. Then just include #include<configured/filename> and use the variable directly.

