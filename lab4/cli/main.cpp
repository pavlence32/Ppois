#include "model/Student.hpp"
#include "sorting/GnomeSort.hpp"
#include "sorting/PigeonholeSort.hpp"

#include <array>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
template<typename Range>
void print(const Range& values)
{
    for (const auto& value : values)
        std::cout << value << "  ";
    std::cout << '\n';
}

template<typename Range, typename Compare, typename Key>
void demonstrate(Range values, int algorithm, Compare compare, Key key)
{
    std::cout << "До: ";
    print(values);
    if (algorithm == 1)
        sorting::gnome_sort(std::begin(values), std::end(values), compare);
    else
        sorting::pigeonhole_sort(std::begin(values), std::end(values), key);
    std::cout << "После: ";
    print(values);
}
}

int main()
{
    std::string line;
    while (true)
    {
        std::cout << "\n1. Gnome sort: ввод чисел (vector)\n"
                     "2. Pigeonhole sort: ввод чисел (vector)\n"
                     "3. Gnome sort: студенты (array)\n"
                     "4. Pigeonhole sort: студенты (array)\n"
                     "0. Выход\n> ";
        if (!std::getline(std::cin, line) || line == "0")
            break;
        try
        {
            if (line == "1" || line == "2")
            {
                const int algorithm = line == "1" ? 1 : 2;
                std::cout << "Введите целые числа через пробел (пустая строка — пустой vector):\n> ";
                if (!std::getline(std::cin, line))
                    break;
                std::istringstream input(line);
                std::vector<int> values;
                while (input >> std::ws && !input.eof())
                {
                    int value;
                    if (!(input >> value))
                        throw std::invalid_argument("Ожидалось целое число в диапазоне int");
                    values.push_back(value);
                }
                demonstrate(values, algorithm, std::less<>{}, sorting::IdentityKey{});
            }
            else if (line == "3" || line == "4")
            {
                const std::array<Student, 4> students = {
                    Student("Анна", 21), Student("Иван", 18),
                    Student("Мария", 20), Student("Павел", 18)
                };
                demonstrate(students, line == "3" ? 1 : 2,
                            [](const Student& a, const Student& b) { return a.age() < b.age(); },
                            [](const Student& student) { return student.age(); });
            }
            else
                std::cout << "Выберите пункт от 0 до 4.\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}
