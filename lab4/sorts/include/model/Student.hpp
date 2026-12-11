#pragma once

#include <iosfwd>
#include <string>

class Student
{
    std::string name_;
    int age_;

public:
    Student(std::string name, int age);

    const std::string& name() const;
    int age() const;

    bool operator==(const Student& other) const;
    friend std::ostream& operator<<(std::ostream& output, const Student& student);
};
