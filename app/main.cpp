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

    //Fail 3 : Solved
    WERR(
        "Temporary pair: {}",
        std::make_pair(999, "temporary")
    );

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

class Animal;
class Dog;
class DatabaseConnection;
class Scanner;
class Printer;
class PoweredDevice;
class SmartCamera;
class NetworkNode;
class Camera;
// --- Animal Definition ---
REGISTER_CLASS_TRACKER(Animal, public)
{
    REGISTER_INIT(Animal);
public:
    CLASS_TRACKER_CTOR(Animal) {}
    
    virtual ~Animal() {
        fmt::print("This is a custom dtor of Animal called!\n");
    }

    CLASS_TRACKER_COPY(Animal) {
        fmt::print("Copy Ctor for Animal Called\n");
    }

    CLASS_TRACKER_MOVE(Animal) {
        fmt::print("Move Ctor for Animal Called\n");
    }

    // Macro body acts as the function signature; {} becomes the body of assign_from / assign_move
    CLASS_TRACKER_ASSIGN(Animal) {
        fmt::print("Copy Assignment Logic for Animal\n");
    }
    
    CLASS_TRACKER_ASSIGN_MOVE(Animal) {
        fmt::print("Move Assignment Logic for Animal\n");
    }

    virtual void voice() {
        fmt::print("Generic Animal Voice\n");
    }
};

// --- Dog Definition ---
// Inherits publicly from its own tracking base, but privately implements Animal
REGISTER_CLASS_TRACKER(Dog, public), protected Animal
{
    REGISTER_INIT(Dog);
public:
    // Explicitly chain to private Animal constructor 
    CLASS_TRACKER_CTOR(Dog), Animal() {}

    void bark() {
        // Can access private Animal methods internally
        this->voice(); 
        fmt::print("Woof Woof!\n");
    }
};

// Deleting Move Ctors
REGISTER_CLASS_TRACKER(DatabaseConnection, public)
{
    REGISTER_INIT(DatabaseConnection);
public:
    CLASS_TRACKER_CTOR(DatabaseConnection){}
    CLASS_TRACKER_CTOR(DatabaseConnection, const char* url) {
        fmt::print("Connected to DB: {}\n", url);
    }

    CLASS_TRACKER_COPY(DatabaseConnection) {
        fmt::print("Cloning database connection channel.\n");
    }

    CLASS_TRACKER_ASSIGN(DatabaseConnection) {
        fmt::print("Copying state across database connections.\n");
    }

    CLASS_TRACKER_MOVE(DatabaseConnection){}
    CLASS_TRACKER_ASSIGN_MOVE(DatabaseConnection){}

    // // Explicitly deleting move operations to lock down ownership
    // DatabaseConnection(DatabaseConnection&&) = delete;
    // DatabaseConnection& operator=(DatabaseConnection&&) = delete;
};

// Multiple Inheritance
// Interface 1
REGISTER_CLASS_TRACKER(Camera, public) {
    REGISTER_INIT(Camera);
public:
    CLASS_TRACKER_CTOR(Camera) {}
    virtual void capture() { fmt::print("Capturing frame...\n"); }
};

// Interface 2
REGISTER_CLASS_TRACKER(NetworkNode, public) {
    REGISTER_INIT(NetworkNode);
public:
    CLASS_TRACKER_CTOR(NetworkNode) {}
    virtual void connect() { fmt::print("Connecting to network...\n"); }
};

// Hybrid Derived Class utilizing Multiple Inheritance
REGISTER_CLASS_TRACKER(SmartCamera, public)
    , public Camera, public NetworkNode 
{
    REGISTER_INIT(SmartCamera);
public:
    // Forward chain to all base class constructors
    CLASS_TRACKER_CTOR(SmartCamera), Camera(), NetworkNode() {}

    void stream() {
        connect();
        capture();
        fmt::print("Streaming data live.\n");
    }
};

//Diamond Problem
// Common Root
class PoweredDevice {
public:
    virtual void power_on() { fmt::print("Powering up hardware...\n"); }
};

// Left branch with tracking
REGISTER_CLASS_TRACKER(Printer, public), public virtual PoweredDevice {
    REGISTER_INIT(Printer);
public:
    CLASS_TRACKER_CTOR(Printer) {}
};

// Right branch with tracking
REGISTER_CLASS_TRACKER(Scanner, public), public virtual PoweredDevice {
    REGISTER_INIT(Scanner);
public:
    CLASS_TRACKER_CTOR(Scanner) {}
};

// Combined bottom of the diamond
REGISTER_CLASS_TRACKER(AllInOneMachine, public)
    , public Printer, public Scanner 
{
    REGISTER_INIT(AllInOneMachine);
public:
    // PoweredDevice is initialized directly by the most derived class
    CLASS_TRACKER_CTOR(AllInOneMachine), PoweredDevice(), Printer(), Scanner() {}
    
    void run_diagnostic() {
        power_on(); // Resolves unambiguously via virtual inheritance
        fmt::print("All-in-One system check clear!\n");
    }
};

void test_class_tracker()
{
    
    {
        fmt::print("=== Scenario 0: Animal Properties ===\n");
        Animal a1;
        Dog d1; // Increments Dog tracker publicly, calls Animal ctor privately
        
        d1.bark(); // Works perfectly
    }
    Animal::saveStats("=== Scenario 0: Animal Properties ===");
    // TRACK_CLASS_INFO(Animal); // destroys to Animal class

    {
        fmt::print("=== Scenario 1: Deleted Move Properties ===\n");
        DatabaseConnection db1("localhost:5432");
        DatabaseConnection db2 = db1; // Copy allowed
    }
    // DatabaseConnection db3 = std::move(db1); // Compiling error! Move is deleted.
    DatabaseConnection::saveStats("=== Scenario 1: Deleted Move Properties ===");
    // TRACK_CLASS_INFO(DatabaseConnection);

    {
        fmt::print("=== Scenario 6: Bulk Arrays and Init Lists ===");

        // 1. Uniform initializer list copying
        fmt::print("--- Initializer List ---\n");
        std::initializer_list<DatabaseConnection> list = { 
            DatabaseConnection("init_1"), 
            DatabaseConnection("init_2") 
        };

        // 2. Fixed-size raw arrays (Calls default constructor X times)
        fmt::print("--- Fixed Array Allocation ---\n");
        DatabaseConnection raw_array[3]; // Fails because no default Ctor
    }
    DatabaseConnection::saveStats("=== Scenario 1: Deleted Move Properties ===");

    {
        fmt::println("=== Scenario 5: Container Swaps and Clears ===");

        DatabaseConnection alpha("alpha_cluster:5432");
        DatabaseConnection beta("beta_cluster:5432");

        // 1. Triggers a sequence of move operations internally
        fmt::print("--- Swapping items ---\n");
        std::swap(alpha, beta); 

        // 2. Test bulk destruction metrics
        fmt::print("--- Vector Clearing ---\n");
        std::vector<DatabaseConnection> temp_pool;
        temp_pool.emplace_back("pool_1");
        temp_pool.emplace_back("pool_2");
        
        // Destructors (~BaseCrtp) should fire immediately for all items in the vector
        temp_pool.clear(); 
    }
    DatabaseConnection::saveStats("=== Scenario 1: Deleted Move Properties ===");

    {
        fmt::print("\n=== Scenario 2: Multiple Base Tracking ===\n");
        SmartCamera sc;
        sc.stream();
    }
    // Verifying that every level of the inheritance tree tracks separately
    wglog::ClassTracker<SmartCamera>::saveStats("=== Scenario 2: Multiple Base Tracking ===");
    // TRACK_CLASS_INFO(SmartCamera);

    {
        fmt::print("\n=== Scenario 3: Diamond Inheritance ===\n");
        AllInOneMachine machine;
        machine.run_diagnostic();
    }

    wglog::ClassTracker<Camera>::saveStats("=== Scenario 3: Diamond Inheritance ===");
    // TRACK_CLASS_INFO(SmartCamera);
}

void test_file_logging()
{
    // WGLOGFILE(wglog::WglogFile("open.txt")); //Fails because string_view conversion not possible
    wglog::WglogFile file("open.txt");
    // WGLOGFILE(file); //Fails because we need fmt string before passing file
    WGLOGFILE("Logging file object: {}", file); // Works
}


int main(int, char* argv[])
{
    configLogger::Config config(argv[0]);
    config.log_dir = "/home/arkyalinuxd/projects/Wglog/build";
    wglog::init(config);
    test_logs(); // PASSED
    test_class_tracker(); //PASSED
    test_file_logging();
}


// fmt::println("THREAD ID: {}, TIME: {}", wglog::getThreadId(), wglog::time_now());
