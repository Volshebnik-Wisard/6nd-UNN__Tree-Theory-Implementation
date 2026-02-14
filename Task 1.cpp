#include <iostream>

class Base {
public:
	Base() { std::cout << "Base constructor\n"; }
	virtual ~Base() { std::cout << "Base destructor\n"; }
	virtual void foo() { std::cout << "Base::foo()\n"; }
};

class Derived : public Base {
public:
	Derived() { std::cout << "Derived constructor\n"; }
	~Derived() { std::cout << "Derived destructor\n"; }
};

int main() {
	Base* ptr = new Derived();
	delete ptr;
	return 0;
}

