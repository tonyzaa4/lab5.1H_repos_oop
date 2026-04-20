#pragma once
#include <iostream>
#include <string>

using namespace std;

class LongLong {
private:
    long high;
    unsigned long low;

public:
    LongLong();
    LongLong(long h, unsigned long l);
    LongLong(const LongLong& r);

    long getHigh() const { return high; }
    unsigned long getLow() const { return low; }
    void setHigh(long h) { high = h; }
    void setLow(unsigned long l) { low = l; }

    LongLong& operator=(const LongLong& r);
    operator string() const;

    LongLong& operator++();
    LongLong operator++(int);
    LongLong& operator--();
    LongLong operator--(int);

    friend LongLong operator+(const LongLong& l, const LongLong& r);
    friend LongLong operator-(const LongLong& l, const LongLong& r);
    friend LongLong operator*(const LongLong& l, const LongLong& r);
    friend LongLong operator/(const LongLong& l, const LongLong& r);

    friend bool operator==(const LongLong& l, const LongLong& r);
    friend bool operator!=(const LongLong& l, const LongLong& r);
    friend bool operator>(const LongLong& l, const LongLong& r);
    friend bool operator<(const LongLong& l, const LongLong& r);
    friend bool operator>=(const LongLong& l, const LongLong& r);
    friend bool operator<=(const LongLong& l, const LongLong& r);

    friend ostream& operator<<(ostream& out, const LongLong& obj);
    friend istream& operator>>(istream& in, LongLong& obj);
};