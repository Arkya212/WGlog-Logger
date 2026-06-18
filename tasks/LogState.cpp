#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <tuple>
#include <chrono>
#include <sstream>
#include <tuple>
#include <utility>
#include <iomanip>
#include <typeinfo>

#define WAL_PATH WAL_PATH
#define WAL_PATH "WAL.log"

template<typename... Types>
struct LogState
{
    std::fstream fs_;
    // std::tuple<Types...>& data_;

    //We can use the ScopedFile
    explicit LogState(std::fstream& f)
            : fs_(std::move(f))
    {
        if (f.is_open()) f.close();

        fs_.open(WAL_PATH, std::ios::app|
                        std::ios::in|std::ios::out);
        if(!fs_.is_open())
        {
            throw std::runtime_error("Can't construct file...\n");
        }
    }
   
    ~LogState()
    {
        if(fs_.is_open())
            fs_.close();
    }
   
    explicit LogState(int fd)
    {
        //todo: Inject ofstream to fd and move it to ofs_
    }
   
    //string should NOT be passed
    //only primitive types support
    void writeToFile(std::tuple<Types...>&& data)
    {
        std::apply([this](const auto&... args){
            fs_ << getCurrTime() << " - ";
            ((fs_ << std::to_string(args) << ","), ...);
            fs_ << "\n";
            fs_.flush();
        }, data); //apply on data.
    }
   
    void writeToFile(std::tuple<Types...>& data)
    {
        std::apply([this](const auto&... args){
            fs_ << getCurrTime() << " - ";
            ((fs_ << std::to_string(args) << ","), ...);
            fs_ << "\n";
            fs_.flush();
        }, data); //apply on data.
    }
   
    std::tuple<Types...> reconstructState()
    {
        //safely close the file
        if(fs_.is_open())
        {
            fs_.close();
        }
       
        fs_.open(WAL_PATH, std::ios::in);
        if(!fs_.is_open())
        {
            std::cerr<<"File Not opening...\n";
            return {};
        }
       
        // fs_.seekg(0,std::ios::end);
        std::string line, lastLine;
        while(std::getline(fs_,line))
        {
            if(!line.empty()) lastLine=line;
        }
        fs_.close();
       
        if(lastLine.empty()) return {};
       
        //stripping the sections
        size_t delimiter_pos= lastLine.find("-");
        if(delimiter_pos==std::string::npos)
        {
            return {};//malformed line.
        }
       
        std::string valuesPart =
                lastLine.substr(delimiter_pos + 3);

        for (char& ch : valuesPart) {
            if (ch == ',') ch = ' ';
        }
       
        std::cout << "This is what: "
                << valuesPart << "\n";
        std::stringstream ss(valuesPart);
        std::tuple<Types...> result;
       
        std::apply([&ss](auto&... args){
            ((ss>>args),...);
        }, result);

        // std::string lastLine = fs_.getline();
        // //count the number of types passed,
        // // and line word by word separaeted by,
        // //convert to that type.
        // std::apply([this](const auto&... args){
           
        // }, data);

        return result;
    }
   
    auto getCurrTime()
    {
        auto now_sec = std::chrono::floor<std::chrono::seconds>(
                std::chrono::system_clock::now()
            );
           
        return now_sec;
    }
};

/*
- There should be string support, and use fd for parallel
writes and IO Uring to right.

- Use glog as a mechanism to log or use time. Check
if glog can actually fsync the file.

- Make fsync run in background to make the
state.writeToFile(...) function non-blocking

- Write a parser for Log reconstruction and have the pattern
common, and do not allow user to change that pattern

- Support only primitive types and give the user this
info about types supported at compile time when 
he is not using the correct type.

- Add string, and in examples, simulate a transaction
and get the results.

- string should be default type if tuple type is not specified
during reconstruction

- Try to abstract tuple for some class which creates object
and which LogState can accept to avoid writing std::tuple
always and hide data structures. LogRecord, and LogState
are good names

- Remember the types passed by user earlier, and warn him during
type reconstruction about type mismatches.

- Data can be strored in Binary form directly and type checking
can happen at compile time itself. Use google protobuf
for binary serialization and have a format [id,hash,data]
to check that read/writes are done correctly.
*/

int main()
{
    std::cout<<"Hello World";
    std::fstream fs;
    LogState<int, double> state(fs);
    state.writeToFile({52,12.2});
    state.writeToFile({5,10.2});
    std::tuple<int, double> tup {10,655};
    state.writeToFile(tup);
   
    //implicit casting not possible
    std::tuple<int, double> re_state= state.reconstructState();
    auto [a, b] = re_state;
    std::cout << "re_state = (" << a << ", " << b << ")\n";

    // Print the raw primitive types
    std::cout << "Type of a: " << typeid(a).name() << "\n";
    std::cout << "Type of b: " << typeid(b).name() << "\n";
   

    return 0;
}
