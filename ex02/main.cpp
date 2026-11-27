#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

Base* generate(void)
{
    int x = rand() % 3;
    if(x == 0)
        return(new A);
    else if(x == 1)
        return(new B);
    else
        return(new C);

}

void identify(Base* p)
{
    if(dynamic_cast<A*>(p) != NULL)
        std::cout<< "A" << std::endl;
    else if(dynamic_cast<B*>(p) != NULL)
        std::cout<< "B" << std::endl;
    else if(dynamic_cast<C*>(p) != NULL)
        std::cout<< "C" << std::endl;
}

void identify(Base& p)
{
    try
    {
        (void)dynamic_cast<A&>(p);
        std::cout << "A" << std::endl;
        return;
    }
    catch(...)
    {
    }
    try
    {
        (void)dynamic_cast<B&>(p);
        std::cout<< "B" <<std::endl;
        return;
    }
    catch(...)
    {
    }
    try
    {
        (void)dynamic_cast<C&>(p);
        std::cout<< "C" <<std::endl;
        return;
    }
    catch(...)
    {
        
    }
}
int main(void)
{
    srand(time(NULL));

    for(int i = 0; i < 10 ; i++)
    {
        Base *ptr = generate();
        std::cout << "Giro: " << i + 1 << std::endl;
        std::cout << "Pointer: " << std::endl;
        identify(ptr);
        std::cout << "Reference: " << std::endl;
        identify(*ptr);
        delete ptr;
    }
    return 0;
}