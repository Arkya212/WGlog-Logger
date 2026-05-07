#pragma once

#include <glog/logging.h>
#include <ostream>
#include <streambuf>
#include <iostream>
#include "config/ConfigLogger.h"
#include <array>
#include <string>

//Buffer internal to the istream logger
namespace
{
    constexpr std::size_t BUFFER_SIZE = 1024; //1KB buffer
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
/*
Issue of mem corruption, vec reallocates so setp
call sets the internal pts pptr etc, which happen
to point to garbage if vector grows. So, using a vector
is not beneficial. Rather having a fixed size buffer is.
*/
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
    std::array<char_type, BUFFER_SIZE> _buffer;

protected:
    explicit LogBufferOut()
    {
        //setting put area
        setp(_buffer.data(), _buffer.data() + BUFFER_SIZE);
    }

    // s is the source data to be written to buff
    virtual std::streamsize xsputn( const char_type* s, std::streamsize count ) override
    {
        std::streamsize written = 0;
        while(written < count)
        {
            std::streamsize left_space = epptr()-pptr();

            if(left_space == 0)
            {
                int ret = sync();
                if(ret == -1)
                {
                    fmt::println(stderr, "Google Sink is failing !!!\n");
                    break;
                }
                left_space = epptr()-pptr();
            }

            std::streamsize to_copy = std::min(count - written, left_space);
            std::copy(s + written, s + written + to_copy, pptr());
            pbump(static_cast<int>(to_copy));
            written += to_copy;
        }

        return written;
    }

    virtual int_type overflow( int_type ch) override
    {
        int ret = sync();
        if(ret ==-1) //will never happen in our case
        {
            return traits_type::eof();
        }
        //Req1
        if((ch != traits_type::eof()) && (pbase() != nullptr))
        {
            // After sync(), pptr() is reset to pbase(), so we have space
            *pptr() = traits_type::to_char_type(ch);
            pbump(1);
            return ch;
        }

        return traits_type::not_eof(ch);
    }

    /*
    sync() For output streams, this typically results in writing the
    contents of the put area into the associated sequence, i.e. flushing of
    the output buffer. For input streams, this typically empties the get
    area and forces a re-read from the associated sequence to pick up recent
    changes. The default behavior (found, for example, in
    std::basic_stringbuf), is to do nothing.

    It is also triggered on std::endl
    */
   virtual int sync() override 
   {
        std::ptrdiff_t bytes_in_buff = pptr() - pbase();

        if (bytes_in_buff > 0) {
            // Need to null terminate the buff so converting to string
            // string_view doesn't do allocation, just reads without ownership
            LOG(INFO) << std::string_view(pbase(), bytes_in_buff);

            // This effectively clears the buffer by allowing overwriting.
            setp(_buffer.data(), _buffer.data() + _buffer.size());
        }

        return 0; // Return 0 for success, -1 for failure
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
// not needed bcz there are no read req on int_buff, it just collects user data and flushes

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

