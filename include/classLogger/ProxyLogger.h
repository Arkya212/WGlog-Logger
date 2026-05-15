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

// Struct or Class
template <typename T>
concept IsClass = std::is_class_v<T>;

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

int main()
{
	ProxyClass<A> p;
	std::unique_ptr<ProxyClass<A>> ptr = 
	                std::make_unique<ProxyClass<A>>();
	 
	std::cout << "Printing through Pointer: "
	          << (ptr->instance).value <<"\n";
	A a1 = std::move(p.instance);
    A a2 = p.instance;
	a2.value = 32;
	std::cout << "a value: "<<a2.value << "\n";
	Normalfunc(a2); // Not Instance of Proxy, so won't Log.
	std::cout << "Normalfunc Call Over \n";
	
	func(p);
    std::cout << "***func() Call Over \n";

	// This triggers ProxyClass(ProxyClass& other)
	ProxyClass<A> p2 = p;
	std::cout << "";

	return 0;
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
