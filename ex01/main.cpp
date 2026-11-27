#include "Serializer.hpp"
#include <iostream>

int main()
{
    Data d;
    d.name = "lorenzo";
    d.x = 23;

    uintptr_t raw = Serializer::serialize(&d);
    Data *ptr = Serializer::deserialize(raw);

    std::cout << "Indirizzo originale:   " << &d << std::endl;
    std::cout << "Valore raw:            " << raw << std::endl;
    std::cout << "Indirizzo ricostruito: " << ptr << std::endl;

    if (&d == ptr)
    {
        std::cout << "OK: gli indirizzi coincidono" << std::endl;
        std::cout << "name: " << ptr->name << ", x: " << ptr->x << std::endl;
    }
    else
        std::cout << "ERROR" << std::endl;

    return 0;
}