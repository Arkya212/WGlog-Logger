#include "classLogger/classLogger.h"

// ============================================================================
// CASE 1: Full Custom Control (Custom Ctor, Custom Copy, Custom Move)
// ============================================================================
REGISTER_TRACKING(CustomClass)
    int val;
    TRACK_CTOR(CustomClass, int v), val(v) {}
    
    TRACK_COPY(CustomClass) {
        val = cpy.val;
    }
    TRACK_MOVE(CustomClass) {
        val = other.val;
        other.val = 0;
    }

    // Explicit tracking hooks for assignment operators
    TRACK_ASSIGN_COPY(CustomClass)
        val = rhs.val;
        return *this;
    }

    TRACK_ASSIGN_MOVE(CustomClass)
        val = rhs.val;
        rhs.val = 0;
        return *this;
    }
};

// ============================================================================
// CASE 2: Multi-parameter Constructor with Defaulted Copy/Move Behavior
// ============================================================================
REGISTER_TRACKING(MultiParamClass)
    double x;
    std::string y;

    TRACK_CTOR(MultiParamClass, double a, std::string b), x(a), y(std::move(b)) {}

    // Using the dedicated default-behavior tracking macros
    TRACK_COPY_DEFAULT(MultiParamClass)
    TRACK_MOVE_DEFAULT(MultiParamClass)
    TRACK_ASSIGN_COPY_DEFAULT(MultiParamClass)
    TRACK_ASSIGN_MOVE_DEFAULT(MultiParamClass)
};

// ============================================================================
// CASE 3: Only Tracking Custom Constructors (Rule of Zero - Implicits fire untracked warnings)
// ============================================================================
REGISTER_TRACKING(PartialTrackedClass)
    int data;
    TRACK_CTOR(PartialTrackedClass, int d), data(d) {}
    TRACK_CTOR(PartialTrackedClass){}
    // Zero custom move/copy constructors are declared here, so the compiler's 
    // default implicit copy structures are completely preserved and safe to invoke!
};

// ============================================================================
// TEST COMPONENT TYPE
// ============================================================================
REGISTER_TRACKING(TrackedItem)
    std::string name;
    
    TRACK_CTOR(TrackedItem, std::string n), name(std::move(n)) {
        // If simulated criteria is met, throw an exception to test basic exception safety
        if (name == "EX_THROW") {
            throw std::runtime_error("Simulated Constructor Exception!");
        }
        // this->commit_tracking(); // Commit tracking at the very end of custom ctor
    }
    
    TRACK_COPY_DEFAULT(TrackedItem)
    TRACK_MOVE_DEFAULT(TrackedItem)
    TRACK_ASSIGN_COPY_DEFAULT(TrackedItem)
    TRACK_ASSIGN_MOVE_DEFAULT(TrackedItem)
};


// ============================================================================
// MAIN TEST SUITE
// ============================================================================
int main() {
    // ---- Test Case 1: Custom Hooks ----
    {
        std::cout << "\n>>> TESTING CASE 1: Full Custom Hooks <<<\n";
        CustomClass::reset();

        CustomClass obj1(42); 
        CustomClass obj2 = obj1;            // Explicit Copy Hook
        CustomClass obj3 = std::move(obj2); // Explicit Move Hook
        
        // Testing assignment operation tracking manually
        obj1 = obj3;                        
        obj3 = std::move(obj1);             

        CustomClass::printStats("CustomClass Lifecycle");
    }

    // ---- Test Case 2: Multi-Param & Defaulted Hooks ----
    {
        std::cout << "\n>>> TESTING CASE 2: Multi-Param & Defaulted Hooks <<<\n";
        MultiParamClass::reset();

        MultiParamClass item1(3.14, "Hello Macros");
        MultiParamClass item2 = item1;            // Synthesized Tracked Copy
        MultiParamClass item3 = std::move(item2); // Synthesized Tracked Move

        MultiParamClass::printStats("MultiParamClass Lifecycle");
    }

    // ---- Test Case 3: Demonstration of Missing Macros (Implicit Fallback) ----
    {
        std::cout << "\n>>> TESTING CASE 3: Partial Tracking (Missing Copy/Move Macros) <<<\n";
        PartialTrackedClass::reset();

        PartialTrackedClass source(100);
        PartialTrackedClass dest;
        std::cout << "Copying without a TRACK_COPY macro:\n";
        PartialTrackedClass copyInstance = source; // Now safely compiles and hits untracked fallback block
        
        PartialTrackedClass::printStats("PartialTrackedClass Lifecycle");
    }
    
        // ------------------------------------------------------------------------
    // SCENARIO 1: Pointers and References (Polymorphism vs Memory Layout)
    // ------------------------------------------------------------------------
    {
        std::cout << "\n>>> SCENARIO 1: Pointers and References <<<\n";
        TrackedItem::reset();

        TrackedItem* heapPtr = new TrackedItem("HeapObject"); // Ctor fires
        TrackedItem& ref = *heapPtr;                        // Reference: No ctor fires!
        TrackedItem* alias = heapPtr;                       // Pointer Alias: No ctor fires!

        std::cout << "  (Alias name access: " << alias->name << ", Ref name: " << ref.name << ")\n";
        
        TrackedItem::printStats("Pointer & Reference Lifetime");
        
        delete heapPtr; // Dtor fires cleanly
        TrackedItem::printStats("After Deleting Heap Pointer");
    }

    // ------------------------------------------------------------------------
    // SCENARIO 2: Placement New (Custom Memory Allocators / Arenas)
    // ------------------------------------------------------------------------
    {
        std::cout << "\n>>> SCENARIO 2: Placement New in Raw Memory Arena <<<\n";
        TrackedItem::reset();

        // Allocate a raw bytes stack buffer large enough to host our object frame
        alignas(TrackedItem) char memoryBuffer[sizeof(TrackedItem)];
        
        std::cout << "Constructing object via placement new...\n";
        // Construct the object directly inside our custom memory zone
        TrackedItem* placementObj = ::new (memoryBuffer) TrackedItem("PlacementNewObject");
        
        TrackedItem::printStats("Object Alive inside Buffer");

        std::cout << "Manually destroying placement new object...\n";
        // CRITICAL: Standard 'delete' cannot be used here because memory belongs to the stack frame.
        // We explicitly call the destructor.
        placementObj->~TrackedItem();
        
        TrackedItem::printStats("After Explicit Destructor Call");
    }

    // ------------------------------------------------------------------------
    // SCENARIO 3: Standard Containers (Tracking std::vector resizing & reallocations)
    // ------------------------------------------------------------------------
    {
        std::cout << "\n>>> SCENARIO 3: Vector Reallocations and Storage Shift <<<\n";
        TrackedItem::reset();

        std::vector<TrackedItem> itemVector;
        std::cout << "Vector Capacity currently: " << itemVector.capacity() << "\n";

        std::cout << "\n--- Pushing Item 1 ---\n";
        itemVector.push_back(TrackedItem("Item1")); // 1 Ctor, 1 Move (into vector)

        std::cout << "\n--- Pushing Item 2 (Forces Vector Resize/Reallocation) ---\n";
        // Vector capacity grows. It allocates a larger block, moves Item1 to the new block, and inserts Item2.
        itemVector.push_back(TrackedItem("Item2")); // 1 Ctor, 1 Move (into vector), 1 Move (realloc Item1)

        TrackedItem::printStats("Vector Storage Post-Reallocation");
        
        std::cout << "\nClearing vector content explicitly...\n";
        itemVector.clear();
        TrackedItem::printStats("After Vector Clear");
    }

    // ------------------------------------------------------------------------
    // SCENARIO 4: Exception Safety Testing (Commit-on-Success Verification)
    // ------------------------------------------------------------------------
    {
        std::cout << "\n>>> SCENARIO 4: Exception Rollback (Metrics Pollution Check) <<<\n";
        TrackedItem::reset();

        try {
            std::cout << "Attempting to build an object that throws inside its constructor body...\n";
            TrackedItem badObject("EX_THROW");
        } 
        catch (const std::exception& e) {
            std::cout << "  Caught expected exception: " << e.what() << "\n";
        }

        // Thanks to our tracking commit engine, Active Objects drops safely to 0 
        // AND aggregate constructor counts do not get polluted by failed attempts!
        TrackedItem::printStats("Post-Exception Tracking State");
    }
    
    //Direct Lifetime Tracking
    // 1. MUST BE FIRST: This schedules the stats to print at the absolute end of main()
    SCOPE_STATS_PRINTER("End of main() Vector Lifecycle");

    // 2. Perform your work normally without adding any manual nested braces
    std::vector<TrackedItem> itemVector;
    
    std::cout << "Pushing items into vector...\n";
    itemVector.push_back(TrackedItem("Item 1"));
    itemVector.push_back(TrackedItem("Item 2"));

    std::cout << "Reaching the end of main body. Automatic cleanup starting...\n";

    return 0;
}

