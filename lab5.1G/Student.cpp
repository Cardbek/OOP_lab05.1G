#include "Student.h"
#include <sstream>

void Student::setCourse(int course) throw(BadCourse) {
    if (course >= 1 && course <= 6) this->course = course;
    else throw BadCourse("Курс повинен бути в діапазоні від 1 до 6!"); // Генеруємо об'єкт по значенню
}

Student::Student() : Man(), course(1) {}

Student::Student(const string name, const int age, const char gender, const double weight, const int course) throw(BadAge*, std::invalid_argument, BadCourse)
    : Man(name, age, gender, weight) {
    setCourse(course);
}

// Ініціалізація з літерного рядка (наприклад: "Ivan 19 M 75.5 2")
Student::Student(const char* init_str) throw(BadAge*, std::invalid_argument, BadCourse) : Man() {
    stringstream ss(init_str);
    string n; int a; char g; double w; int c;
    ss >> n >> a >> g >> w >> c;

    setName(n);
    setAge(a);
    setGender(g);
    setWeight(w);
    setCourse(c);
}

Student::Student(const Student& s) : Man(s), course(s.course) {}

Student& Student::operator=(const Student& s) {
    if (this != &s) {
        Man::operator=(s);
        this->course = s.course;
    }
    return *this;
}

ostream& operator<<(ostream& out, const Student& s) {
    out << string(s);
    return out;
}

istream& operator>>(istream& in, Student& s) {
    cout << "Enter student data:" << endl;
    in >> (Man&)s;

    int c;
    cout << "Course: "; in >> c;
    try {
        s.setCourse(c);
    }
    catch (...) {
        cout << "Некоректний курс, встановлено 1." << endl;
        s.setCourse(1);
    }

    return in;
}

Student::operator string() const {
    stringstream ss;
    ss << Man::operator string() << ", Course: " << course;
    return ss.str();
}

Student& Student::operator++() throw(BadCourse) { setCourse(course + 1); return *this; }
Student& Student::operator--() throw(BadCourse) { setCourse(course - 1); return *this; }
Student Student::operator++(int) throw(BadCourse) { Student temp(*this); setCourse(course + 1); return temp; }
Student Student::operator--(int) throw(BadCourse) { Student temp(*this); setCourse(course - 1); return temp; }

Student::~Student() {}