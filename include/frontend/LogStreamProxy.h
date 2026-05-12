#pragma once

#include <glog/logging.h>
#include <ostream>
#include <streambuf>
#include <iostream>
#include "config/ConfigLogger.h"
#include <array>
#include <string>
#include <memory>
#include <string_view>
#include "formatter/StrategyList.h"

//Buffer internal to the istream logger
namespace
{
    constexpr std::size_t BUFFER_SIZE = 1024*4; //4KB buffer as std cpp
    constexpr std::size_t GLOG_MAX_SIZE = 28000;
} // namespace

namespace wglog::internal
{
    template<typename T, class CharT> class LogBufferOut;
    template<typename T, class CharT> class LogBufferIn;
}

namespace wglog
{
    class LogStreamProxy;
    class StrategyList;
    class FormatStrategy;
}

//Default is char, T is a char ensured by traits class
// basic_stream buf template has 2 classes that need to be overloaded.
// Every basic_streambuf specialization has a traits_type typedef that points to the character traits in use (by default std::char_traits<CharT>). That class provides the static function eof()

/*
 By default, class LogBuffer : std::basic_streambuf<CharT> uses private inheritance. When you put LogBuffer inside an anonymous namespace, the compiler treats it as a type with internal linkage. That means it’s only valid inside that translation unit. If you then make it a member of a public class (wglog::LogStreamProxy), you’re exposing an internal type in a public interface. The compiler warns you because other translation units cannot see {anonymous}::LogBuffer<char> — so your LogStreamProxy type becomes unusable outside that file.

By default, class uses private inheritance. That makes std::basic_streambuf<CharT> inaccessible to outside code. When you try:

std::ostream _internal_stream{&_logbuf};
the constructor expects a std::streambuf*, but _logbuf is a LogBuffer*. Because LogBuffer inherits privately, the compiler cannot convert LogBuffer* to std::streambuf*. Hence the error.
*/

/*
Calling the google Log function in sync will lead to fragmented logs
generated, so we keep the custom buffer just as data accumulator and
LogStreamProxy will call the glog library as final sink
*/

// Ostream Custom Buffer
/*
Issue of mem corruption, vec reallocates so setp
call sets the internal pts pptr etc, which happen
to point to garbage if vector grows. So, using a vector
is not beneficial. Rather having a fixed size buffer is.

OR we use vector but don't reallocate it, rather keep it
steady and copy by overriding. May lead to mem fragmentation
will deal with it later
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
    // std::array<char_type, BUFFER_SIZE> _buffer;
    std::vector<char_type> _buffer;
    // std::string _accumulated;      // The growing final message
    std::vector<char_type> _ready_buffer;

public:
    explicit LogBufferOut()
    {
        //setting put area
        _buffer.resize(BUFFER_SIZE);
        _ready_buffer.reserve(GLOG_MAX_SIZE);
        setp(_buffer.data(), _buffer.data() + _buffer.size());
    }

    // Shouldn't be const bcz formatter needs to work now.
    std::vector<char_type>& get_final_message() 
    {
        sync();
        // std::cout << "\n READY BUFFER SIZE " << _ready_buffer.size() << "\n";
        // std::cout << "\n INPUT BUFFER SIZE " << _buffer.size() << "\n";
        // std::string t0;
        // for(auto ele: _buffer)
        // {
        //     t0+=ele;
        // }
        // std::cout << "Prininting the _buffer"<< t0 << "\n";
        return _ready_buffer;
    }

    void printBuffer()
    {
        std::ptrdiff_t r = pptr()-pbase();
        for(char_type* i=pbase(); i<pptr(); i++)
        {
            std::cout << *i << "\n";
        }
    }

protected:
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
        std::ptrdiff_t n = pptr() - pbase();
        if (n > 0) 
        {

            _ready_buffer.insert(
                _ready_buffer.end(),
                std::make_move_iterator(pbase()),
                std::make_move_iterator(pptr())
            );
            //Creating lot of ^@ bcz of mov at the end.
            // _ready_buffer.insert(_ready_buffer.end(),
                                //  std::make_move_iterator(_buffer.begin()),
                                //  std::make_move_iterator(_buffer.end()));
            
            // _buffer is empty after the move. No copies made.
            // Reset vec ptrs to the beginning to overwrite
            setp(_buffer.data(), _buffer.data() + _buffer.size());
        }
        return 0;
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
    
    //Assuming char based logging for now TODO: Make it templated.
    std::unique_ptr<wglog::internal::LogBufferOut<char>> _logbuf;
    std::unique_ptr<std::ostream> _internal_stream; //to init we use {}
    std::unique_ptr<wglog::StrategyList> _byte_array_formatter;

  public:
    explicit LogStreamProxy(Severity severity, 
                   const char* file, int line);
    virtual ~LogStreamProxy();

    LogStreamProxy(const LogStreamProxy&) = delete;
    LogStreamProxy& operator=(const LogStreamProxy&) = delete;

    LogStreamProxy(LogStreamProxy&&) noexcept =default;
    LogStreamProxy& operator=(LogStreamProxy&&) noexcept =default;


    /*
    Overloading the insertion operator for any type:
    https://medium.com/@technologic/securely-overloading-friend-operator-for-template-class-t-32988bc228f5

    Here, we want to support operator<<() for a class. So, we take diff approach called
    Perfect Forwarding
    */

    template<typename T>
    LogStreamProxy& operator<<(T&& value)
    {
        if(_internal_stream)
        {
            (*_internal_stream) << std::forward<T>(value);
        }
        // _internal_stream.printBuffer();
        return *this;
    }
};

