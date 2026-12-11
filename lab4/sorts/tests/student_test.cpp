#include "model/Student.hpp"

#include <catch2/catch_test_macros.hpp>

#include <sstream>
#include <stdexcept>

TEST_CASE("Student stores data and compares both fields")
{
    const Student student("Anna", 20);
    REQUIRE(student.name() == "Anna");
    REQUIRE(student.age() == 20);
    REQUIRE(student == Student("Anna", 20));
    REQUIRE_FALSE(student == Student("Anna", 21));
    REQUIRE_FALSE(student == Student("Ivan", 20));
    REQUIRE(Student("Newborn", 0).age() == 0);
}

TEST_CASE("Student rejects invalid data")
{
    REQUIRE_THROWS_AS(Student("", 20), std::invalid_argument);
    REQUIRE_THROWS_AS(Student("Anna", -1), std::invalid_argument);
}

TEST_CASE("Student has a readable representation")
{
    std::ostringstream output;
    output << Student("Anna", 20);
    REQUIRE(output.str() == "Anna (20)");
}
