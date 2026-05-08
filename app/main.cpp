#include <wglog/logger.h>

int main(int, char *argv[])
{
    configLogger::Config config(argv[0]);
    config.log_dir = "/home/arkyalinuxd/projects/Wglog/build";
    wglog::init(config);

    WLOG("Hello from WLog");
    WLOG("Hello World");                        // Only string
    WERR("System failed with error code: {}", 404); // String + 1 argument
    WWARN("User {} uploaded {} files", "Bob", 5);  // String + 2 arguments

    fmt::println("THREAD ID: {}, TIME: {}", wglog::getThreadId(), wglog::time_now());

    return EXIT_SUCCESS;
}
