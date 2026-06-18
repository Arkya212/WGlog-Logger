# WGlog-Logger

WGlog-Logger is a modern C++ logging extension built on top of Google’s `glog`.  
It adds a cleaner, more customizable logging workflow with support for advanced formatting, file-oriented logging helpers, and a modular architecture designed for maintainability and extensibility.

## Why this project?

Google's `glog` is a mature and widely used logging library, but it lacks several features that are often useful in modern C++ applications. WGlog-Logger was developed as an extension layer over `glog` to provide a more expressive, customizable, and developer-friendly logging experience while preserving the reliability of the underlying logging infrastructure.

The project focuses on improving usability, extensibility, and support for modern C++ programming patterns.

### Key Enhancements over Glog

#### STL Container Logging

Traditional `glog` does not provide direct logging support for many common STL containers. WGlog-Logger adds built-in support for logging:

* `std::vector`
* `std::map`
* `std::unordered_map`
* `std::pair`

This allows complex data structures to be logged directly without requiring manual iteration or custom formatting code.

#### Class Lifetime Tracking

WGlog-Logger introduces a **Class Tracker** utility that can automatically monitor object lifecycle events.

This feature helps developers:

* trace object construction and destruction
* debug ownership and lifetime issues
* understand object flow during execution
* simplify debugging of larger systems

#### fmt Integration

WGlog-Logger integrates the power of `fmt` with `glog`, enabling:

* modern type-safe formatting
* Python-style formatting syntax
* cleaner and more readable log statements
* improved formatting flexibility compared to stream-based logging alone

#### Customizable Log Appearance

The library provides mechanisms to customize log output, including:

* colored console output
* configurable formatting styles
* customizable log presentation

This improves readability and helps important messages stand out during debugging and development.

#### Extensible Sink Management

Unlike traditional `glog` usage, WGlog-Logger simplifies sink customization and management.

Users can:

* replace default sinks
* add custom sinks
* redirect log output with minimal configuration

#### File Logging Wrapper

WGlog-Logger provides a dedicated file logging abstraction that simplifies writing logs directly to files.

This wrapper offers a cleaner interface for file-based logging workflows without requiring developers to interact directly with lower-level logging infrastructure.

#### Modern C++ Design

The project is built using modern C++ practices and explores advanced language features including:

* templates and generic programming
* perfect forwarding
* RAII-based resource management
* compile-time type handling
* modular library design
* modern CMake workflows

## Project Goals

WGlog-Logger aims to:

* Extend Google's `glog` without replacing it
* Improve developer ergonomics
* Support modern C++ applications
* Enable easier customization and extension
* Serve as a platform for experimenting with high-performance logging techniques such as asynchronous logging and `io_uring`

## Project structure

The repository is organized into clearly separated components:

- `include/` — public headers and logging modules
- `src/` — implementation files
- `app/` — executable entry point
- `cmake/` — reusable CMake modules
- `configured/` — generated/configured headers and files in CMake
- `design/` — design under development
- `tests/` — basic tests that have been performed
- `tasks/` — demonstrates proof of concept for further features through small code
- `external/` — including external dependencies for in-source compilation.

## Tech stack

- **Language:** C++20
- **Build system:** CMake
- **Dependency management:** CPM
- **Logging:** Google glog
- **Formatting:** fmt

## Build instructions

### Prerequisites

- CMake 3.22 or newer
- A C++20-compatible compiler
- Git
- Internet access on first configure step, if dependencies are fetched through CPM
- Target Architecture: x86_64 (64-bit Linux)
- Host Machine and Compiler Version: gcc version 13.3.0 (Ubuntu 13.3.0-6ubuntu2~24.04.1)

_Currently, the present code is highly compiler and machine dependent, so to get best results, its recommended to stick to the versions. In future revisions, this dependency will be relaxed as much as possible_

### Configure and build

```bash
git clone https://github.com/Arkya212/WGlog-Logger.git
cd WGlog-Logger
cmake -S . -B build
cmake --build build -j
```

## Work in Progress

The project is actively being developed. The following features are currently under implementation or planned for upcoming releases.

### High-Performance File Logging with liburing

* Integrating Linux `liburing` for asynchronous file operations.
* Exploring submission/completion queue based log writes to reduce syscall overhead.
* Goal: improve throughput and explore the alternative to standard read()/write() UNIX system calls.

### Asynchronous Logging Architecture

* Implementing an asynchronous logging backend using a Producer–Consumer model.
* Decoupling application threads from file I/O operations.
* Dedicated worker thread(s) will process log records and flush them to disk.
* Designed to minimize blocking in performance-critical paths.

### Proof-of-Concept Experiments

* Small prototype implementations and experimental code has been published in the `tasks/` directory.
* These experiments are used to validate architectural decisions before integration into the main library.
* Examples include queue implementations of different types, file I/O strategies, and `liburing` prototypes.

### Benchmarking

* Expanding the benchmarking suite using Google Benchmark.
* Planned comparisons include:

  * Logging throughput under varying thread counts and tune variables based on that
  * File write performance with and without `liburing`

### Testing

* Increasing unit test coverage using GoogleTest.
* Adding edge-case validation, stress tests, concurrency tests, and integration tests.
* Goal: improve reliability and maintainability as the project grows.

### Give Different Toolchain Support

* CMake functions show a basic implementation of some toolchains.
* Plan is to extend the support as much as possible


