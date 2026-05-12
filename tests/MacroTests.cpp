#include <wglog/logger.h>

#include <vector>
#include <string>
#include <map>
#include <unordered_map>
#include <utility>
#include <tuple>

void test_logs()
{
    // -----------------------------------------------------
    // Basic vectors
    // -----------------------------------------------------

    std::vector<int> v1 {1, 2, 3};
    const std::vector<std::string> v2 {"alpha", "beta", "gamma"};

    // Nested vectors
    std::vector<std::vector<int>> nested1 {
        {1, 2},
        {3, 4, 5},
        {6}
    };

    std::vector<std::vector<std::string>> nested2 {
        {"hello", "world"},
        {"foo", "bar"},
        {"baz"}
    };

    // Vector of pairs
    std::vector<std::pair<int, int>> vp1 {
        {1, 10},
        {2, 20},
        {3, 30}
    };

    // -----------------------------------------------------
    // Maps
    // -----------------------------------------------------

    std::map<int, std::string> ordered_map {
        {1, "one"},
        {2, "two"},
        {3, "three"}
    };

    std::unordered_map<int, std::string> unordered1 {
        {10, "ten"},
        {20, "twenty"},
        {30, "thirty"}
    };

    // Nested map
    std::map<int, std::vector<int>> map_vec {
        {1, {1, 2, 3}},
        {2, {4, 5}},
        {3, {6}}
    };

    // Map of pairs
    std::unordered_map<std::string, std::pair<int, int>> pair_map {
        {"A", {1, 2}},
        {"B", {3, 4}}
    };

    // -----------------------------------------------------
    // Pairs
    // -----------------------------------------------------

    std::pair<int, int> p1 {1, 2};

    auto p2 = std::make_pair(std::string("Age"), 24);

    auto p3 = std::pair<std::vector<int>, std::string> {
        {1, 2, 3},
        "Numbers"
    };

    // Nested pair
    auto p4 = std::make_pair(
        std::make_pair(1, 2),
        std::make_pair(3, 4)
    );

    // -----------------------------------------------------
    // Strings
    // -----------------------------------------------------

    std::string s1 = "Normal std::string";

    const char* cstr = "C style string";

    const std::string const_str = "Const std::string";

    // -----------------------------------------------------
    // LVALUE TESTS
    // -----------------------------------------------------

    WINFO("Vector lvalue: {}", v1);
    WINFO("Nested vector lvalue: {}", nested1);
    WINFO("Map lvalue: {}", ordered_map);
    WINFO("Pair lvalue: {}", p1);
    WINFO("String lvalue: {}", s1);

    //ERR coming as Warning and vice versa
    WERR("Vector<string>: {}", v2);
    WERR("unordered_map: {}", unordered1);
    WERR("map<vector>: {}", map_vec);
    WERR("pair<string,int>: {}", p2);
    WERR("const string: {}", const_str);

    WWARN("vector<pair>: {}", vp1);
    WWARN("nested string vectors: {}", nested2);
    WWARN("pair map: {}", pair_map);
    WWARN("complex pair: {}", p3);
    WWARN("nested pair: {}", p4);

    // ALL PASSED

    // -----------------------------------------------------
    // RVALUE TESTS
    // -----------------------------------------------------

    /*
    This caused a seg fault bcz WglogVector is storing a ref
    to data which is rvalue, so, T& data is detroyed and later
    format tries to access it leading to crash.
    */
    WERR("Temporary vector: {}", std::vector<int>{7, 8, 9});
    std::cout << "Everything is NORMAL" << "\n";

    WERR(
        "Temporary nested vector: {}",
        std::vector<std::vector<int>>{
            {1, 2},
            {3, 4}
        }
    );
    std::cout << "Everything is NORMAL" << "\n";

    //Fail 2 : Solved
    WERR(
        "Temporary map: {}",
        std::map<int, std::string>{
            {100, "hundred"},
            {200, "two hundred"}
        }
    );

    WERR(
        "Temporary unordered_map: {}",
        std::unordered_map<int, std::string>{
            {11, "eleven"},
            {22, "twenty two"}
        }
    );

    std::cout << "************MAP is NORMAL***************" << "\n";
    //Fail 3 : Solved
    WERR(
        "Temporary pair: {}",
        std::make_pair(999, "temporary")
    );

    std::cout << "************MAP is NORMAL***************" << "\n";
    WERR(
        "Temporary nested pair: {}",
        std::make_pair(
            std::make_pair(1, 2),
            std::make_pair(3, 4)
        )
    );

    WERR(
        "Temporary vector<pair>: {}",
        std::vector<std::pair<int, int>>{
            {5, 6},
            {7, 8}
        }
    );

    WERR(
        "Temporary string: {}",
        std::string("rvalue string")
    );

    // -----------------------------------------------------
    // MIXED FORMAT TESTS
    // -----------------------------------------------------

    WERR(
        "User {} uploaded files {} with metadata {}",
        "Alice",
        v1,
        ordered_map
    );

    WERR(
        "Pair {} and vector {} failed",
        p1,
        nested1
    );

    WWARN(
        "Map {} with nested {}",
        pair_map,
        nested2
    );

    
    WERR(
        "Everything together: {} {} {} {}",
        p2,
        v1,
        ordered_map,
        s1
    );

    // -----------------------------------------------------
    // EMPTY CONTAINER TESTS
    // -----------------------------------------------------

    std::vector<int> empty_vec;
    std::map<int, int> empty_map;
    std::unordered_map<int, int> empty_umap;

    WINFO("Empty vector: {}", empty_vec);
    WERR("Empty map: {}", empty_map);
    WWARN("Empty unordered_map: {}", empty_umap);

    // -----------------------------------------------------
    // MOVE TESTS
    // -----------------------------------------------------

    std::vector<int> move_vec {100, 200, 300};

    WERR("Moved vector: {}", std::move(move_vec));

    std::string move_str = "Move me";

    WERR("Moved string: {}", std::move(move_str));

    // -----------------------------------------------------
    // LARGE NESTING TEST
    // -----------------------------------------------------

    std::map<int,
        std::vector<std::pair<std::string, int>>> deep {
        {
            1,
            {
                {"A", 10},
                {"B", 20}
            }
        },
        {
            2,
            {
                {"C", 30}
            }
        }
    };

    WINFO("Deep nested structure: {}", deep);
}

int main(int, char* argv[])
{
    configLogger::Config config(argv[0]);
    config.log_dir = "/home/arkyalinuxd/projects/Wglog/build";
    wglog::init(config);
    
    test_logs();
}


// fmt::println("THREAD ID: {}, TIME: {}", wglog::getThreadId(), wglog::time_now());
