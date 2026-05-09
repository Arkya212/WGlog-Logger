#include <wglog/logger.h>

#include <iostream>
#include <fstream> // Fixes the "incomplete type" error
#include <random>
#include <string>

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

    WLOG("Hello from WLog");
    WLOG("Hello World");                        // Only string
    WERR("System failed with error code: {}", 404); // String + 1 argument
    WWARN("User {} uploaded {} files", "Bob", 5);  // String + 2 arguments
    write_gibberish_to_file("test_log.txt", 30000);

    // WLOG(str);

    fmt::println("THREAD ID: {}, TIME: {}", wglog::getThreadId(), wglog::time_now());

    return EXIT_SUCCESS;
}
