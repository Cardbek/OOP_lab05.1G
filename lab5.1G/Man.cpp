#include "Man.h"
#include <sstream>

void Man::setAge(int age) throw(BadAge*) {
    if (age > 0) this->age = age;
    else throw new BadAge("Вік повинен бути більшим за 0!"); // Генеруємо виняток як вказівник
}

void Man::setGender(char gender) throw(std::invalid_argument) {
    if (gender == 'M' || gender == 'F') this->gender = gender;
    // 1. Використання стандартного винятку
    else throw std::invalid_argument("Стать повинна бути 'M' або 'F'!");
}

void Man::setWeight(double weight) throw(std::invalid_argument) {
    if (weight > 0) this->weight = weight;
    else throw std::invalid_argument("Вага повинна бути більшою за 0!");
}

Man::Man() : name(""), age(1), gender('M'), weight(1.0) {}

Man::Man(const string name, const int age, const char gender, const double weight) throw(BadAge*, std::invalid_argument) {
    setName(name);
    setAge(age);
    setGender(gender);
    setWeight(weight);
}

// Реалізація конструктора ініціалізації літерним рядком
Man::Man(const char* init_str) throw(BadAge*, std::invalid_argument) {
    stringstream ss(init_str);
    string n; int a; char g; double w;
    ss >> n >> a >> g >> w;
    setName(n);
    setAge(a);
    setGender(g);
    setWeight(w);
}

Man::Man(const Man& m) : Object(m), name(m.name), age(m.age), gender(m.gender), weight(m.weight) {}

Man& Man::operator=(const Man& m) {
    if (this != &m) {
        this->name = m.name;
        this->age = m.age;
        this->gender = m.gender;
        this->weight = m.weight;
    }
    return *this;
}

ostream& operator<<(ostream& out, const Man& m) {
    out << string(m);
    return out;
}

istream& operator>>(istream& in, Man& m) {
    string n; int a; char g; double w;
    cout << "Name: "; in >> n;
    cout << "Age: "; in >> a;
    cout << "Gender (M/F): "; in >> g;
    cout << "Weight: "; in >> w;

    m.setName(n);
    // Захист від введення некоректних даних з консолі
    try {
        m.setAge(a); m.setGender(g); m.setWeight(w);
    }
    catch (...) {
        cout << "Помилка введення даних!" << endl;
    }
    return in;
}

Man::operator string() const {
    stringstream ss;
    ss << "Name: " << name << ", Age: " << age
        << ", Gender: " << gender << ", Weight: " << weight;
    return ss.str();
}

Man& Man::operator++() throw(BadAge*) { setAge(age + 1); return *this; }
Man& Man::operator--() throw(BadAge*) { setAge(age - 1); return *this; }
Man Man::operator++(int) throw(BadAge*) { Man temp(*this); setAge(age + 1); return temp; }
Man Man::operator--(int) throw(BadAge*) { Man temp(*this); setAge(age - 1); return temp; }

Man::~Man() {}