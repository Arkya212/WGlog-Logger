#include <wglog/logger.h>

#include <iostream>
#include <fstream> 
#include <random>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <utility>

void write_gibberish_to_file(const std::string& filename, size_t length) {
    const std::string characters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!@#$%^&*()";
    
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Use size_t in the distribution to fix the "long unsigned int" warnings
    std::uniform_int_distribution<size_t> dist(0, characters.size() - 1);

    std::ofstream outFile(filename);

    if (outFile) {
        for (size_t i = 0; i < length; ++i) {
            outFile << characters[dist(gen)];
        }
        outFile.close();
        std::cout << "Wrote " << length << " chars to " << filename << std::endl;
    }
}

int main(int, char *argv[])
{
    configLogger::Config config(argv[0]);
    config.log_dir = "/home/arkyalinuxd/projects/Wglog/build";
    wglog::init(config);

    std::vector<int> check {1,12,32};
    const std::vector<std::string> str {"Hi", "What", "A", "Check"};
    std::vector<std::vector<int>> nested {{1, 2}, {3, 4, 5}, {6}};
    std::vector<std::vector<std::string>> nested_str {{"Hello", "World"}, {"Foo", "Bar", "Baz"}, {"Test"}};
    std::map<int, std::string> map_test = {{1, "Geeks"},
              {2, "For"}, {3, "Geeks"}};

    std::unordered_map<int, std::string> umap_test = {{1, "Geeks"},
              {2, "For"}, {3, "Geeks"}}; //triggers FMT

    std::pair<int, int> p{1,2};


    WLOG("Hello from WLog {}", check);
    WLOG("Hello World");                        // Only string
    WERR("System failed with error code: {}", 404);
    WERR("System failed with error code: {}", check); 
    WERR("System failed with error code: {}", str);
    WERR("System failed with error code: {}", nested);
    WERR("System failed with error code: {}", map_test);
    WERR("System failed with error code: {}", umap_test);
    WERR("System failed with error code: {}", p);
    WWARN("User {} uploaded {} files", "Bob", 5); 
    WWARN("User {} uploaded {} files", "Bob", check); 
    // write_gibberish_to_file("test_log.txt", 30000);

    // WLOG(str);

    // fmt::println("THREAD ID: {}, TIME: {}", wglog::getThreadId(), wglog::time_now());

    return EXIT_SUCCESS;
}
