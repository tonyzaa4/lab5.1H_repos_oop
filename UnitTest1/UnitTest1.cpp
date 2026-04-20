#include "pch.h"
#include "CppUnitTest.h"
#include <stdexcept>
#include "../Lab_5.1H/LongLong.h"
#include "../Lab_5.1H/Money.h"
#include "../Lab_5.1H/LongLong.cpp"
#include "../Lab_5.1H/Money.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace Lab51NUnitTests
{
    TEST_CLASS(LongLongTests)
    {
    public:
        TEST_METHOD(TestLongLongMath)
        {
            LongLong n1(0, 100);
            LongLong n2(0, 50);

            LongLong sum = n1 + n2;
            Assert::IsTrue(sum.getLow() == 150 && sum.getHigh() == 0);

            LongLong diff = n1 - n2;
            Assert::IsTrue(diff.getLow() == 50 && diff.getHigh() == 0);
        }

        TEST_METHOD(TestLongLongDivisionByZero)
        {
            LongLong n1(0, 100);
            LongLong n2(0, 0);

            auto func = [&] { LongLong res = n1 / n2; };
            Assert::ExpectException<runtime_error>(func);
        }
    };

    TEST_CLASS(MoneyExceptionTests)
    {
    public:
        TEST_METHOD(TestInvalidKopeckThrowsException)
        {
            Money m;
            auto func = [&m] { m.setKopeck(105); };
            Assert::ExpectException<invalid_argument>(func);
        }

        TEST_METHOD(TestMoneyDivisionByZero)
        {
            Money m1(LongLong(0, 100), 50);
            Money m2(LongLong(0, 0), 0);

            auto func1 = [&] { double coef = m1 / m2; };
            Assert::ExpectException<runtime_error>(func1);

            auto func2 = [&] { Money res = m1 / 0.0; };
            Assert::ExpectException<runtime_error>(func2);
        }
    };

    TEST_CLASS(MoneyLogicTests)
    {
    public:
        TEST_METHOD(TestAdditionWithKopeckOverflow)
        {
            Money m1(LongLong(0, 10), 60);
            Money m2(LongLong(0, 5), 50);

            Money res = m1 + m2;

            Assert::IsTrue(res.getHryvnia().getLow() == 16);
            Assert::IsTrue(res.getKopeck() == 10);
        }

        TEST_METHOD(TestSubtractionNoNegative)
        {
            Money m1(LongLong(0, 5), 0);
            Money m2(LongLong(0, 10), 0);

            Money res = m1 - m2;

            Assert::IsTrue(res.getHryvnia().getLow() == 0);
            Assert::IsTrue(res.getKopeck() == 0);
        }

        TEST_METHOD(TestDivisionSumBySum)
        {
            Money m1(LongLong(0, 100), 0);
            Money m2(LongLong(0, 25), 0);

            double coef = m1 / m2;
            Assert::AreEqual(4.0, coef, 0.001);
        }

        TEST_METHOD(TestDivisionSumByNumber)
        {
            Money m1(LongLong(0, 10), 50);
            Money res = m1 / 2.0;

            Assert::IsTrue(res.getHryvnia().getLow() == 5);
            Assert::IsTrue(res.getKopeck() == 25);
        }
    };

    TEST_CLASS(MoneyOperatorTests)
    {
    public:
        TEST_METHOD(TestComparisons)
        {
            Money m1(LongLong(0, 100), 50);
            Money m2(LongLong(0, 100), 50);
            Money m3(LongLong(0, 100), 60);

            Assert::IsTrue(m1 == m2);
            Assert::IsTrue(m3 > m1);
            Assert::IsTrue(m1 < m3);
            Assert::IsTrue(m1 != m3);
        }

        TEST_METHOD(TestIncrement)
        {
            Money m(LongLong(0, 0), 99);
            ++m;

            Assert::IsTrue(m.getHryvnia().getLow() == 1);
            Assert::IsTrue(m.getKopeck() == 0);
        }
    };
}