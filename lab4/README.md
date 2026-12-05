# Lab 4 — Обобщённые сортировки, вариант 4

Первая часть лабораторной работы на C++17: **Gnome sort** и **Pigeonhole sort**.
Сортировки принимают диапазон итераторов `[first, last)` и работают с обычными
массивами, `std::array` и `std::vector`, включая пользовательские объекты `Student`.

## Структура

```text
include/
  sorting/GnomeSort.hpp       — шаблон Gnome sort
  sorting/PigeonholeSort.hpp  — шаблон Pigeonhole sort
  model/Student.hpp           — пользовательский класс
src/model/Student.cpp        — реализация класса
cli/main.cpp                 — консольное меню
tests/                       — unit-тесты Catch2
CMakeLists.txt
```

Шаблоны определены в заголовках: их реализация должна быть видна при
инстанцировании для нового типа. Обычные методы класса вынесены в `src/`.

## Сборка и запуск

Нужны компилятор C++17, CMake 3.20+ и Catch2 версии 3.
На macOS зависимости можно установить командой `brew install cmake catch2 gcovr`.

```bash
cmake -S . -B build
cmake --build build
./build/lab4_cli
ctest --test-dir build --output-on-failure
```

Для сборки только приложения, без Catch2: `cmake -S . -B build -DBUILD_TESTING=OFF`.

Меню позволяет ввести числа для сортировки `vector` и отсортировать массив
студентов по возрасту. Пустой ввод чисел
создаёт пустую коллекцию, некорректный ввод выводит сообщение об ошибке.

## Использование

```cpp
#include "sorting/GnomeSort.hpp"
#include "sorting/PigeonholeSort.hpp"
#include "model/Student.hpp"
#include <iterator>
#include <vector>

int numbers[] = {4, -1, 2, -1};
sorting::gnome_sort(std::begin(numbers), std::end(numbers));
sorting::pigeonhole_sort(std::begin(numbers), std::end(numbers));

std::vector<Student> students = {Student("Anna", 21), Student("Ivan", 18)};
sorting::gnome_sort(students.begin(), students.end(),
    [](const Student& a, const Student& b) { return a.age() < b.age(); });
sorting::pigeonhole_sort(students.begin(), students.end(), &Student::age);
```

## Алгоритмы и ограничения

| Алгоритм | Время | Дополнительная память | Устойчивость |
|---|---|---|---|
| Gnome sort | O(n²), O(n) на отсортированных данных | O(1) | Да |
| Pigeonhole sort | O(n + k) | O(n + k) | Да |

Здесь `k = max_key - min_key + 1`; вычисление ключа и операции с элементами
считаются O(1).

- **Gnome sort:** сравнивает соседние элементы и при перестановке делает шаг
  назад. Требует изменяемых двунаправленных итераторов и переставляемых
  элементов. Компаратор должен задавать строгий слабый порядок; по умолчанию
  используется `std::less<>`. Поддерживает также строки, вещественные числа
  и move-only объекты с подходящим компаратором.
- **Pigeonhole sort:** находит диапазон ключей, раскладывает элементы по
  ячейкам и собирает в порядке возрастания ключей. Требует изменяемых прямых
  итераторов, копируемых и присваиваемых элементов, детерминированного
  целочисленного ключа. По умолчанию ключ — сам элемент. Для объектов нужно
  передать функцию ключа. Порядок одинаковых ключей сохраняется.
- Отрицательные и беззнаковые ключи поддерживаются. Четвёртый аргумент
  `max_buckets` ограничивает число ячеек (по умолчанию 1 000 000).
  Нулевой лимит вызывает `std::invalid_argument`, превышение диапазона —
  `std::length_error`; в обоих случаях входные данные не меняются.
- Обе функции работают с корректным диапазоном итераторов одной коллекции.
  Pigeonhole sort неприменима к произвольным объектам без целочисленного
  ключа; для больших разреженных диапазонов она требует слишком много памяти.

Для сравнения: `std::sort` — неустойчивая сортировка сравнениями с O(n log n)
сравнений. `std::stable_sort` сохраняет порядок эквивалентных элементов,
поэтому используется в тестах как эталон для обеих устойчивых реализаций.

## Покрытие тестов

```bash
cmake -S . -B build -DBUILD_TESTING=ON -DENABLE_COVERAGE=ON
cmake --build build
ctest --test-dir build --output-on-failure
gcovr --root . --object-directory build \
  --gcov-executable "$(xcrun --find llvm-cov) gcov" \
  --filter 'include/.*' --filter 'src/.*' \
  --print-summary --fail-under-line 91
```

В Linux с GCC опцию `--gcov-executable` можно опустить. Покрытие измеряется
для алгоритмов в `include/` и класса в `src/`; код меню и тестов не входит
в эту метрику. Тесты проверяют пустые и одноэлементные диапазоны, дубликаты,
разные порядки входа, случайные данные, устойчивость, пользовательские ключи,
поддиапазоны, предельные целые значения и исключения.
