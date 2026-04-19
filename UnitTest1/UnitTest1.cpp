#include "pch.h"
#include "CppUnitTest.h"
#include "../lab5.1G/Student.h"
#include "../lab5.1G/Man.h" 
#include "../lab5.1G/Object.h" 
#include "../lab5.1G/Student.cpp"
#include "../lab5.1G/Man.cpp" 
#include "../lab5.1G/Object.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest
{
    TEST_CLASS(StudentTestClass)
    {
    public:

        TEST_METHOD(TestValidInitialization)
        {
            Student s("Ivan", 19, 'M', 80.0, 2);

            Assert::AreEqual(string("Ivan"), s.getName());
            Assert::AreEqual(19, s.getAge());
            Assert::AreEqual('M', s.getGender());
            Assert::AreEqual(80.0, s.getWeight());
            Assert::AreEqual(2, s.getCourse());
        }

        TEST_METHOD(TestStringInitialization)
        {
            // Тестування нового конструктора (ініціалізація літерним рядком)
            Student s("Yulia 18 F 55.0 3");

            Assert::AreEqual(string("Yulia"), s.getName());
            Assert::AreEqual(18, s.getAge());
            Assert::AreEqual('F', s.getGender());
            Assert::AreEqual(55.0, s.getWeight());
            Assert::AreEqual(3, s.getCourse());
        }

        TEST_METHOD(TestExceptionPointer_BadAge)
        {
            // Тестуємо генерацію винятку за вказівником (BadAge*)
            // Використовуємо лямбда-вираз для Assert::ExpectException
            auto func = [] {
                Student s("Oleksandr", -5, 'M', 72.5, 1);
                };
            Assert::ExpectException<BadAge*>(func);
        }

        TEST_METHOD(TestExceptionReference_InvalidArgument)
        {
            // Тестуємо генерацію стандартного винятку за посиланням
            auto func = [] {
                Student s("Oleksandr", 18, 'X', 72.5, 1); // 'X' - неправильна стать
                };
            Assert::ExpectException<std::invalid_argument>(func);
        }

        TEST_METHOD(TestExceptionValue_BadCourse)
        {
            // Тестуємо генерацію винятку-нащадка за значенням
            auto func = [] {
                Student s("Oleksandr", 18, 'M', 72.5, 10); // 10 курс не існує
                };
            Assert::ExpectException<BadCourse>(func);
        }

        TEST_METHOD(TestOperators)
        {
            // Тестуємо перевантажені операції ++
            Student s("Ivan", 19, 'M', 80.0, 2);

            s++; // Постфіксний інкремент для Student збільшує курс
            Assert::AreEqual(3, s.getCourse());

            // Явний виклик оператора базового класу для збільшення віку
            s.Man::operator++();
            Assert::AreEqual(20, s.getAge());
        }

        TEST_METHOD(TestStaticCounter)
        {
            // Тестуємо статичний лічильник об'єктів
            int initialCount = Object::getCount();

            {
                Student s1;
                Student s2;
                Assert::AreEqual(initialCount + 2, Object::getCount());
            } // Тут s1 і s2 видаляються деструктором

            Assert::AreEqual(initialCount, Object::getCount());
        }
    };
}