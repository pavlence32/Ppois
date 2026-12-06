#include "model/Student.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

Student::Student(std::string name, int age)
    : name_(std::move(name)), age_(age)
{
    if (name_.empty())
        throw std::invalid_argument("Student name must not be empty");
    if (age_ < 0)
        throw std::invalid_argument("Student age must not be negative");
}

const std::string& Student::name() const
{
    return name_;
}

int Student::age() const
{
    return age_;
}

bool Student::operator==(const Student& other) const
{
    return name_ == other.name_ && age_ == other.age_;
}

std::ostream& operator<<(std::ostream& output, const Student& student)
{
    return output << student.name_ << " (" << student.age_ << ")";
}
