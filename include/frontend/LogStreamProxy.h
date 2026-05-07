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

namespace wglog::internal
{
    template<typename T, class CharT> class LogBufferOut;
    template<typename T, class CharT> class LogBufferIn;
}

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

//Default is char, T is a char ensured by traits class
// basic_stream buf template has 2 classes that need to be overloaded.
// Every basic_streambuf specialization has a traits_type typedef that points to the character traits in use (by default std::char_traits<CharT>). That class provides the static function eof()

/*
 By default, class LogBuffer : std::basic_streambuf<CharT> uses private inheritance. When you put LogBuffer inside an anonymous namespace, the compiler treats it as a type with internal linkage. That means it’s only valid inside that translation unit. If you then make it a member of a public class (wglog::LogStreamProxy), you’re exposing an internal type in a public interface. The compiler warns you because other translation units cannot see {anonymous}::LogBuffer<char> — so your LogStreamProxy type becomes unusable outside that file.

By default, class uses private inheritance. That makes std::basic_streambuf<CharT> inaccessible to outside code. When you try:

std::ostream _internal_stream{&_logbuf};
the constructor expects a std::streambuf*, but _logbuf is a LogBuffer*. Because LogBuffer inherits privately, the compiler cannot convert LogBuffer* to std::streambuf*. Hence the error.
*/

// Ostream Custom Buffer
template<typename T, class CharT= char>
class wglog::internal::LogBufferOut : public std::basic_streambuf<CharT>
{
using Base = std::basic_streambuf<CharT>;
//member function defn
using traits_type = typename Base::traits_type;
using char_type = typename Base::char_type;
using int_type = typename Base::int_type;

//To call pptr() directly without Base::pptr()
//Put area
using Base::pptr;
using Base::epptr;
using Base::setp;
using Base::pbase;
using Base::pbump;

private:
    std::vector<char_type> _buffer;

protected:
    explicit LogBufferOut()
    {
        _buffer.resize(BUFFER_SIZE);
        int_type buffer_size = _buffer.size();
        //setting put area
        setp(_buffer.data(), _buffer.data() + buffer_size);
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
};

//Istream Custom Buffer
template<typename T, class CharT= char>
class wglog::internal::LogBufferIn : public std::basic_streambuf<CharT>
{
using Base = std::basic_streambuf<CharT>;
//member function defn
using traits_type = typename Base::traits_type;
using char_type = typename Base::char_type;
using int_type = typename Base::int_type;

//Get Area
using Base::setg;
using Base::in_avail;
using Base::showmanyc;
using Base::eback;
using Base::gptr;
using Base::egptr;
using Base::sbumpc;


private:
    std::vector<char_type> _buffer;

protected:
    explicit LogBufferIn()
    {
        _buffer.resize(BUFFER_SIZE);
        int_type buffer_size = _buffer.size();
        //making buf full initially with all 0s
        setg(_buffer.data(), _buffer.data(), _buffer.data()+buffer_size);
    }

    // For get area buffer APIs - Tries to absorb input text into buf until Eof()
    virtual std::streamsize xsgetn( char_type* s, std::streamsize count ) override
    {
        return Base::xsgetn(s, count);
    }

    virtual int_type underflow() override
    {
        // comes here bcz ((gptr()>=egptr()) || (gptr()==nullptr))
        
        setg(_buffer.data(), _buffer.data()+buffer_size, _buffer.data()+buffer_size);
    }
};


class wglog::LogStreamProxy
{
  private:
    Severity _severity;
    const char* _file;
    int _line;
    //Assuming char based logging for now
    wglog::internal::LogBufferOut<char> _logbuf;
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

