#pragma once
#include <string>
#include <iostream>
#include <stdexcept>
#include "Object.h"

using namespace std;

// 3. Власний виняток (не успадкований від стандартних)
class BadAge {
private:
    string message;
public:
    // Ініціалізація літерним рядком
    BadAge(const char* msg) : message(msg) {}
    string getMessage() const { return message; }
};

class Man : public Object {
private:
    string name;
    int age;
    char gender;
    double weight;

public:
    string getName() const { return name; }
    int getAge() const { return age; }
    char getGender() const { return gender; }
    double getWeight() const { return weight; }

    void setName(string name) { this->name = name; }

    // Оголошення зі специфікацією винятків
    void setAge(int age) throw(BadAge*);
    void setGender(char gender) throw(std::invalid_argument);
    void setWeight(double weight) throw(std::invalid_argument);

    Man();
    Man(const string name, const int age, const char gender, const double weight) throw(BadAge*, std::invalid_argument);

    // Конструктор ініціалізації літерним рядком
    Man(const char* init_str) throw(BadAge*, std::invalid_argument);

    Man(const Man& m);

    Man& operator=(const Man& m);
    friend ostream& operator<<(ostream& out, const Man& m);
    friend istream& operator>>(istream& in, Man& m);
    operator string() const;

    Man& operator++() throw(BadAge*);
    Man& operator--() throw(BadAge*);
    Man operator++(int) throw(BadAge*);
    Man operator--(int) throw(BadAge*);

    virtual ~Man();
};