#pragma once
#include "Man.h"

// 2. Виняток-нащадок від стандартного
class BadCourse : public std::out_of_range {
public:
    // Ініціалізація літерним рядком
    BadCourse(const char* msg) : std::out_of_range(msg) {}
};

class Student : public Man { // Успадкування
private:
    int course;

public:
    int getCourse() const { return course; }

    void setCourse(int course) throw(BadCourse);

    Student();
    Student(const string name, const int age, const char gender, const double weight, const int course) throw(BadAge*, std::invalid_argument, BadCourse);

    // Конструктор ініціалізації літерним рядком
    Student(const char* init_str) throw(BadAge*, std::invalid_argument, BadCourse);

    Student(const Student& s);

    Student& operator=(const Student& s);
    friend ostream& operator<<(ostream& out, const Student& s);
    friend istream& operator>>(istream& in, Student& s);
    operator string() const;

    Student& operator++() throw(BadCourse);
    Student& operator--() throw(BadCourse);
    Student operator++(int) throw(BadCourse);
    Student operator--(int) throw(BadCourse);

    ~Student() override;
};