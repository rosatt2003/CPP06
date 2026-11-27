
#include "ScalarConverter.hpp"
#include <string>
#include <iostream>
#include <cstdlib>
#include <climits>
#include <cctype> //isprint per i caratteri stampabili 
#include <cfloat>
#include <iomanip>
#include <cmath>

ScalarConverter::ScalarConverter(){}
ScalarConverter::~ScalarConverter(){}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
    (void)other;
}

ScalarConverter & ScalarConverter::operator=(const ScalarConverter &other)
{
    (void)other;
    return(*this);
}

void ScalarConverter::convert(const std::string &literal)
{
    // 1. Controllo dei caratteri singoli
    if (literal.length() == 1 && !(literal[0] >= '0' && literal[0] <= '9'))
    {
        char c = literal[0];

        if (isprint(static_cast<unsigned char>(c)))
            std::cout << "char: '" << c << "'" << std::endl;
        else
            std::cout << "char: Non displayable" << std::endl;

        std::cout << "int: " << static_cast<int>(c) << std::endl;
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "float: " << static_cast<float>(c) << "f" << std::endl;
        std::cout << "double: " << static_cast<double>(c) << std::endl;
        return;
    }

    // 2. Controllo dei valori speciali
    if (literal == "nan" || literal == "nanf" ||
        literal == "+inf" || literal == "-inf" || //valori speciali in virgola mobile
        literal == "+inff" || literal == "-inff")
    {
        std::string value = literal;

        if (value == "nanf")
            value = "nan";
        else if (value == "+inff")
            value = "+inf";
        else if (value == "-inff")
            value = "-inf";

        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: " << value << "f" << std::endl;
        std::cout << "double: " << value << std::endl;
        return;
    }

    // 3. Controllo della sintassi numerica
    size_t i = 0;
    bool hasDigit = false;
    bool hasDot = false;
    bool hasExp = false;

    if (literal[i] == '+' || literal[i] == '-')
        i++;

    while (i < literal.length() && literal[i] >= '0' && literal[i] <= '9')
    {
        hasDigit = true;
        i++;
    }

    if (i < literal.length() && literal[i] == '.')
    {
        hasDot = true;
        i++;

        while (i < literal.length() && literal[i] >= '0' && literal[i] <= '9')
        {
            hasDigit = true;
            i++;
        }
    }

    if (!hasDigit)
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: impossible" << std::endl;
        std::cout << "double: impossible" << std::endl;
        return;
    }

    if (i < literal.length() && (literal[i] == 'e' || literal[i] == 'E'))
    {
        hasExp = true;
        i++;

        if (i < literal.length() && (literal[i] == '+' || literal[i] == '-'))
            i++;

        size_t expStart = i;

        while (i < literal.length() && literal[i] >= '0' && literal[i] <= '9')
            i++;

        if (i == expStart)
        {
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
            std::cout << "float: impossible" << std::endl;
            std::cout << "double: impossible" << std::endl;
            return;
        }
    }

    bool isFloat = false;

    if (i < literal.length() && literal[i] == 'f')
    {
        if (!hasDot && !hasExp)
        {
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
            std::cout << "float: impossible" << std::endl;
            std::cout << "double: impossible" << std::endl;
            return;
        }

        isFloat = true;
        i++;
    }

    if (i != literal.length())
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: impossible" << std::endl;
        std::cout << "double: impossible" << std::endl;
        return;
    }

    // 4. Conversione della stringa in double
    std::string number = literal;

    if (isFloat)
        number.erase(number.length() - 1);

    char *end;
    double x = strtod(number.c_str(), &end);

    if (end == number.c_str() || *end != '\0' || x > DBL_MAX || x < -DBL_MAX)
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: impossible" << std::endl;
        std::cout << "double: impossible" << std::endl;
        return;
    }

    // 5. Conversione in char
    if (x >= 0 && x < 128)
    {
        char c = static_cast<char>(x);

        if (isprint(static_cast<unsigned char>(c)))
            std::cout << "char: '" << c << "'" << std::endl;
        else
            std::cout << "char: Non displayable" << std::endl;
    }
    else
        std::cout << "char: impossible" << std::endl;

    // 6. Conversione in int
    if (x > static_cast<double>(INT_MIN) - 1.0 &&
        x < static_cast<double>(INT_MAX) + 1.0)
        std::cout << "int: " << static_cast<int>(x) << std::endl;
    else
        std::cout << "int: impossible" << std::endl;

    // 7. Conversione in float
    if (x == std::floor(x) && x < 1e6 && x > -1e6)
        std::cout << std::fixed << std::setprecision(1);

    if (x <= FLT_MAX && x >= -FLT_MAX)
        std::cout << "float: " << static_cast<float>(x) << "f" << std::endl;
    else
        std::cout << "float: impossible" << std::endl;

    // 8. Conversione in double
    std::cout << "double: " << x << std::endl;
}
