#pragma once

#include <glog/logging.h>
#include <ostream>
#include <streambuf>

//Buffer internal to the istream logger
namespace
{
    class LogBuffer;
} // namespace


namespace wglog
{
    class LogStreamProxy;
}

/*
Define a buffer of vector<char> and connect it to
ostream, and have a feature to store it as a binary buffer.

Another thing to do:
we can connect the ostream<<() function with fmt library
so, without the internal buffer we can get the benefit
of optimized fmt and lot of formatting.
*/

/*
- ostream inserts data into the put area, and an istream extracts data from the get area

- By default, std::streambuf does not create any internal buffers or initial memory areas for you

- Full control of memory, and the buffer can write to mmaped file etc.

- std::streambuf is simply a typedef (alias) for std::basic_streambuf<char>.

- Here, we assume chars can be anything, so we use a type T and we assign it the characteristics of all possible character types by using char_traits. So, chars means not 1 byte but can be wide chars as well.

- xsputn(s, count) 
  => writes count chars to output arr whose first element is pointed to by s. The characters are written as if by repeated calls to sputc()
  => pptr() == epptr() - put area full, std allows us to do anything, either call overflow() or do anything else your wish

- overflow() 
  => this function ensures that there is space at the put area for at least one character.
  => Must follow the req otherwise invalid: https://en.cppreference.com/cpp/io/basic_streambuf/overflow#Implementation_requirements

- pbase(beginning of buff), pptr(curr ptr pos), epptr(end of buff + 1), pbump( int count ) - positions pptr by count (may be +ve or -ve - Bounded by INT_MAX) chars AND need to write the checks if it goes outside base area.

- setp( char_type* pbeg, char_type* pend ); - sets the buffer area
*/

//Default is char, T is a char ensured by traits class
template<typename T, class CharT= char>
class LogBuffer : std::basic_streambuf<CharT>
{
  using 
  private:
    std::vector<char> _buffer;

  public:
    explicit LogBuffer()
    {
        //setting put area

    }
};

class wglog::LogStreamProxy
{
  private:
    Severity _severity;
    const char* _file;
    int _line;
    std::ostream _internal_stream;

  public:
    explicit LogStreamProxy(Severity severity, 
                   const char* file, int line);
    ~LogStreamProxy();

    LogStreamProxy(const LogStream&) = delete;
    LogStreamProxy& operator=(const LogStream&) = delete;

    LogStreamProxy(LogStream&&) noexcept;
    LogStreamProxy&& operator=(LogStream&&) noexcept;

    template<typename T>
    LogStreamProxy& operator<<(T&& value);

    void flush();
};

