/*
-----------------------------------------------------------
This shows that proxy is good pattern, but we need to
work with proxy pattern itself, and at some point
we may create or wrap around A and then we won't see any
prints, or compiler may generate something and we are
again cooked.

- Possible Mitigations
    - Make CTOR of A private or dependednt on proxy object
    then we can easily use that dependency to prevent
    creating objects.
    - This dependency also helpful when creating structs.
-----------------------------------------------------------
std::is_class checks for non-union class types.
std::is_class<T>::value is true if T is non-union.
so for class and struct the concept is true

Possible cases, that the concept fails:
    - FAILS IsClass<A> Copy constructor is deleted 
    because of unique_ptr member

    - FAILS bcz of custom dtor and No move ctor defined.
    - FATAL: Will pass for raw ptrs, bcz its both copyable
    and movable
    - Classes with Move-Only Members FAILS
    - Classes with Non-Copyable / Non-Moveable Members - FAILS
    like mutex cannot be copied or moved
    - Custom Dtor The code will still compile, but it will 
    fall back to copying, meaning std::is_move_constructible_v returns false.

We define separate concept for each of them
*/

#include <iostream>
#include <concepts>
#include <typeinfo>
#include <memory>
#include <type_traits>
#include <vector>

// Struct or Class
// template <typename T>
// concept IsClass = std::is_class_v<T>;

// Move only class
template <typename T>
concept IsMoveOnly = std::is_class_v<T> &&
                     !std::copyable<T> &&
                     std::movable<T>;

// Copy only class
template <typename T>
concept IsCopyOnly = std::is_class_v<T> &&
                     std::copyable<T>;

template<typename T>
concept IsClass = std::movable<T> && std::copyable<T>;

// Removing const. volatile and ref from type.
/*
Some imp conversions:
std::decay_t 
    - converts array& function to pointer
    - removes &, && and cv

remove_cvref_t doesnot convert to pointer.
    - it removes const, volative and ref from T
    - int*& -> int*, int* const -> int*
    - const int* -> const int*
        - const belong to data and NOT the ptr.
*/

template<typename Derived>
class BaseCrtp
{
  protected:
    struct TrackerToken {};

    // Standard fallback constructors
    BaseCrtp() {}
    ~BaseCrtp() { dtor_cnt++; }
    
    // Notifications for untracked actions
    BaseCrtp(const BaseCrtp&) { std::cout << "   [System] Untracked BaseCrtp Copy Ctor!\n"; }
    BaseCrtp(BaseCrtp&&) noexcept { std::cout << "   [System] Untracked BaseCrtp Move Ctor!\n"; }

    // Explicitly tracked actions routed through macros
    BaseCrtp(TrackerToken) { ctor_cnt++; total_created_cnt++; }
    BaseCrtp(TrackerToken, const BaseCrtp&) { cpy_cnt++; total_created_cnt++; }
    BaseCrtp(TrackerToken, const BaseCrtp&&) noexcept { move_cnt++; total_created_cnt++; }
    
    BaseCrtp& operator=(const BaseCrtp&) { assign_cpy_cnt++; return *this; }
    BaseCrtp& operator=(BaseCrtp&&) noexcept { assign_move_cnt++; return *this; }
    
  public:
    static void printStats(const char* label) {
        std::cout << "\n=== STATS: " << label << " ===\n"
                  << "  Constructors (TRACK_CTOR): " << ctor_cnt << "\n"
                  << "  Copies       (TRACK_COPY): " << cpy_cnt << "\n"
                  << "  Moves        (TRACK_MOVE): " << move_cnt << "\n"
                  << "  Copy Assigns (operator=) : " << assign_cpy_cnt << "\n"
                  << "  Move Assigns (operator=) : " << assign_move_cnt << "\n"
                  << "  Destructors  (~BaseCrtp) : " << dtor_cnt << "\n"
                  << "  Active Tracked Objects   : " << (total_created_cnt - dtor_cnt) << "\n"
                  << "====================================\n";
    }

    static void reset() {
        total_created_cnt = ctor_cnt = dtor_cnt = cpy_cnt = 
        move_cnt = assign_cpy_cnt = assign_move_cnt = 0;
    }
    
  private:
    static inline uint64_t total_created_cnt = 0;
    static inline uint64_t ctor_cnt = 0;
    static inline uint64_t dtor_cnt = 0;
    static inline uint64_t cpy_cnt = 0;
    static inline uint64_t move_cnt = 0;
    static inline uint64_t assign_cpy_cnt = 0;
    static inline uint64_t assign_move_cnt = 0;
};

// CORE FIXED MACROS
#define REGISTER_TRACKING(ClassName) \
    class ClassName : public BaseCrtp<ClassName> { \
    protected: \
        using TrackerBase = BaseCrtp<ClassName>; \
    public:

// Standard Tracked Constructor Definition
#define TRACK_CTOR(ClassName, ...) \
    ClassName(__VA_ARGS__) : TrackerBase(typename TrackerBase::TrackerToken{})
    
// --- Variant A: Custom Implementation (Leaves the method body open for { ... }) ---
#define TRACK_COPY(ClassName) \
    ClassName(const ClassName& cpy) : TrackerBase(typename TrackerBase::TrackerToken{}, cpy)
    
#define TRACK_MOVE(ClassName) \
    ClassName(ClassName&& other) noexcept : TrackerBase(typename TrackerBase::TrackerToken{}, std::move(other))

#define TRACK_ASSIGN_COPY(ClassName) \
    ClassName& operator=(const ClassName& rhs) { BaseCrtp<ClassName>::operator=(rhs);

#define TRACK_ASSIGN_MOVE(ClassName) \
    ClassName& operator=(ClassName&& rhs) noexcept { BaseCrtp<ClassName>::operator=(std::move(rhs));

// --- Variant B: Tracked Default Implementations (Self-closing blocks for simple member-wise fallback) ---
#define TRACK_COPY_DEFAULT(ClassName) \
    ClassName(const ClassName& cpy) : TrackerBase(typename TrackerBase::TrackerToken{}, cpy) {}

#define TRACK_MOVE_DEFAULT(ClassName) \
    ClassName(ClassName&& other) noexcept : TrackerBase(typename TrackerBase::TrackerToken{}, std::move(other)) {}

#define TRACK_ASSIGN_COPY_DEFAULT(ClassName) \
    ClassName& operator=(const ClassName& rhs) { BaseCrtp<ClassName>::operator=(rhs); return *this; }

#define TRACK_ASSIGN_MOVE_DEFAULT(ClassName) \
    ClassName& operator=(ClassName&& rhs) noexcept { BaseCrtp<ClassName>::operator=(std::move(rhs)); return *this; }

#define SCOPE_STATS_PRINTER(Label) \
    struct ScopePrinter { \
        const char* lbl; \
        ~ScopePrinter() { BaseCrtp<TrackedItem>::printStats(lbl); } \
    } __printerInstance{Label}

template <typename T>
concept CleanClass = std::is_class_v<std::remove_cvref_t<T>>;

template <IsClass T, typename... Args>
struct ProxyClass
{
	//member
	// using decay_T_v = std::decay_t<T>;
	// decay_T_v instance;
	T instance;
	static inline int global_id = 0;
	int object_id;

	//ctor,dstor...
ProxyClass() :
		object_id(++global_id), instance()
	{
		std::cout << "Ctor for Proxy #" << object_id << " at address " << this << "\n";;
	}

	~ProxyClass()
	{
		std::cout << "Dtor for Instance called " << typeid(instance).name() <<"\n";
	}

	ProxyClass(ProxyClass& other)
	{
		std::cout << "Copy Ctor for Instance called " << typeid(instance).name() <<"\n";
	}
};

class A
{
public:
	int value;
};

void func(ProxyClass<A> p)
{
	std::cout << p.instance.value << "Yo !\n";
	std::cout << "Inside Funct \n";
}

void Normalfunc(A a)
{
	std::cout << a.value << "Yo !\n";
	std::cout << "Inside Funct \n";
}


/*
std::move does not physically move data by itself. 
It is only a cast that converts an lvalue (like p.instance) 
into an rvalue reference (A&&).

Class A lacks a move constructor: class A is a simple 
aggregate structure. It does not have a custom move constructor 
defined.Fallback to Copying: When a type lacks a move constructor, 
the compiler automatically falls back to using its copy constructor.

No Console Output: Class A uses the compiler-generated default copy 
constructor. Because it is generated implicitly by the compiler, 
it does not print anything to the console. Therefore, both a1 
and a2 are quietly copied without logging anything.

std::move(T) vs std::forward<T>()
Use std::move vs std::forward intentionally: If your concept guarantees
the type is move-only, you must explicitly use std::move(obj) to transfer
the resource inside the function body. Use std::forward<T>(obj) if you 
want to preserve whether the caller passed a temporary or an lvalue.
*/
