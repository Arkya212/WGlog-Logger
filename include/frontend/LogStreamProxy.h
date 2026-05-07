#pragma once

#include <glog/logging.h>
#include <ostream>
#include <streambuf>
#include <iostream>
#include "config/ConfigLogger.h"

//Buffer internal to the istream logger
namespace
{
    constexpr std::size_t BUFFER_SIZE = 128; //128 bytes buffer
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

- If there is data in internal buffer, its called pending data bcz the user's ostream has NOT consumed it.

- xsputn(s, count) 
  => writes count chars to output arr whose first element is pointed to by s (s points to the string that user inputs). The characters are written as if by repeated calls to sputc()
  => pptr() == epptr() - put area full, std allows us to do anything, either call overflow() or do anything else your wish

- overflow() 
  => this function ensures that there is space at the put area (which is the buffer) for at least one character.
  => Must follow the req otherwise invalid: https://en.cppreference.com/cpp/io/basic_streambuf/overflow#Implementation_requirements

- pbase(beginning of buff), pptr(curr ptr pos where ch will be written), epptr(end of buff + 1), pbump( int count ) - positions pptr by count (may be +ve or -ve - Bounded by INT_MAX) chars AND need to write the checks if it goes outside base area.

- setp( char_type* pbeg, char_type* pend ); - sets the buffer area or put area
*/

//Default is char, T is a char ensured by traits class
// basic_stream buf template has 2 classes that need to be overloaded.
// Every basic_streambuf specialization has a traits_type typedef that points to the character traits in use (by default std::char_traits<CharT>). That class provides the static function eof()

namespace wglog::internal
{
    template<typename T, class CharT= char>
    class LogBuffer : public std::basic_streambuf<CharT>
    {
    using Base = std::basic_streambuf<CharT>;
    //member function defn
    using traits_type = typename Base::traits_type;
    using char_type = typename Base::char_type;
    using int_type = typename Base::int_type;

    //To call pptr() directly without Base::pptr()
    using Base::pptr;
    using Base::epptr;
    using Base::setp;
    using Base::pbase;
    using Base::pbump;


    private:
        std::vector<char_type> _buffer;

    protected:
        explicit LogBuffer()
        {
            _buffer.resize(BUFFER_SIZE);
            //setting put area
            Base::setp(_buffer.data(), _buffer.data() + _buffer.size());
        }

        virtual std::streamsize xsputn( const char_type* s, std::streamsize count ) override
        {
            if(Base::pptr() == Base::epptr())
            {
                Base::overflow();
            }

            return Base::xsputn(s, count);
        }

        virtual int_type overflow( int_type ch) override
        {
            //Req1
            if((ch != traits_type::eof()) && (pbase() != nullptr))
            {
                if(pptr() == epptr())
                {
                    std::ptrdiff_t r = pptr() - pbase();
                    //TODO: Instead of resizing flush to some place and then continue
                    _buffer.resize(_buffer.size()*2);
                    Base::setp(_buffer.data(), _buffer.data() + _buffer.size()); //consume twice the data from stream.

                    Base::pbump(static_cast<int> (r));
                }

                // Write the new character
                *pptr() = ch;
                pbump(1);

                return traits_type::to_int_type(ch);
            }

            return traits_type::eof();
        }

        void printBuffer()
        {
            std::ptrdiff_t r = pptr()-pbase();
            for(char_type* i=pbase(); i<pptr(); i++)
            {
                std::cout << *i << "\n";
            }
        }

        //TODO: Define for insertion operators.
    };
}

/*
 By default, class LogBuffer : std::basic_streambuf<CharT> uses private inheritance. When you put LogBuffer inside an anonymous namespace, the compiler treats it as a type with internal linkage. That means it’s only valid inside that translation unit. If you then make it a member of a public class (wglog::LogStreamProxy), you’re exposing an internal type in a public interface. The compiler warns you because other translation units cannot see {anonymous}::LogBuffer<char> — so your LogStreamProxy type becomes unusable outside that file.

By default, class uses private inheritance. That makes std::basic_streambuf<CharT> inaccessible to outside code. When you try:

std::ostream _internal_stream{&_logbuf};
the constructor expects a std::streambuf*, but _logbuf is a LogBuffer*. Because LogBuffer inherits privately, the compiler cannot convert LogBuffer* to std::streambuf*. Hence the error.
*/

class wglog::LogStreamProxy
{
  private:
    Severity _severity;
    const char* _file;
    int _line;
    //Assuming char based logging for now
    wglog::internal::LogBuffer<char> _logbuf;
    std::ostream _internal_stream{&_logbuf}; //to init we use {}

  public:
    explicit LogStreamProxy(Severity severity, 
                   const char* file, int line);
    ~LogStreamProxy();

    LogStreamProxy(const LogStreamProxy&) = delete;
    LogStreamProxy& operator=(const LogStreamProxy&) = delete;

    LogStreamProxy(LogStreamProxy&&) noexcept;
    LogStreamProxy&& operator=(LogStreamProxy&&) noexcept;

    template<typename T>
    LogStreamProxy& operator<<(T&& value);

    void flush();
};

