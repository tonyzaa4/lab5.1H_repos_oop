#include "Money.h"
#include <sstream>
#include <stdexcept>

void Money::setKopeck(unsigned char k) {
    if (k >= 100) {
        throw invalid_argument("Кількість копійок не може бути 100 або більше.");
    }
    kopeck = k;
}

Money::Money() {
    setHryvnia(LongLong());
    setKopeck(0);
}

Money::Money(LongLong h, unsigned char k) {
    setHryvnia(h);
    setKopeck(k);
}

Money::Money(const Money& r) {
    setHryvnia(r.hryvnia);
    setKopeck(r.kopeck);
}

Money& Money::operator=(const Money& r) {
    if (this != &r) {
        hryvnia = r.hryvnia;
        kopeck = r.kopeck;
    }
    return *this;
}

Money::operator string() const {
    stringstream sout;
    long long h_val = ((long long)hryvnia.getHigh() << 32) | hryvnia.getLow();
    sout << h_val << "," << (kopeck < 10 ? "0" : "") << (int)kopeck;
    return sout.str();
}

Money& Money::operator++() {
    long long h1 = ((long long)hryvnia.getHigh() << 32) | hryvnia.getLow();
    long long totalKopecks = h1 * 100 + kopeck;
    totalKopecks++;

    LongLong resH((long)((totalKopecks / 100) >> 32), (unsigned long)((totalKopecks / 100) & 0xFFFFFFFF));
    hryvnia = resH;
    kopeck = (unsigned char)(totalKopecks % 100);
    return *this;
}

Money Money::operator++(int) {
    Money temp(*this);
    operator++();
    return temp;
}

Money& Money::operator--() {
    long long h1 = ((long long)hryvnia.getHigh() << 32) | hryvnia.getLow();
    long long totalKopecks = h1 * 100 + kopeck;
    totalKopecks--;
    if (totalKopecks < 0) totalKopecks = 0;

    LongLong resH((long)((totalKopecks / 100) >> 32), (unsigned long)((totalKopecks / 100) & 0xFFFFFFFF));
    hryvnia = resH;
    kopeck = (unsigned char)(totalKopecks % 100);
    return *this;
}

Money Money::operator--(int) {
    Money temp(*this);
    operator--();
    return temp;
}

Money operator+(const Money& l, const Money& r) {
    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long h2 = ((long long)r.hryvnia.getHigh() << 32) | r.hryvnia.getLow();
    long long resKopecks = (h1 * 100 + l.kopeck) + (h2 * 100 + r.kopeck);

    LongLong resH((long)((resKopecks / 100) >> 32), (unsigned long)((resKopecks / 100) & 0xFFFFFFFF));
    return Money(resH, (unsigned char)(resKopecks % 100));
}

Money operator-(const Money& l, const Money& r) {
    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long h2 = ((long long)r.hryvnia.getHigh() << 32) | r.hryvnia.getLow();
    long long resKopecks = (h1 * 100 + l.kopeck) - (h2 * 100 + r.kopeck);
    if (resKopecks < 0) resKopecks = 0;

    LongLong resH((long)((resKopecks / 100) >> 32), (unsigned long)((resKopecks / 100) & 0xFFFFFFFF));
    return Money(resH, (unsigned char)(resKopecks % 100));
}

double operator/(const Money& l, const Money& r) {
    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long h2 = ((long long)r.hryvnia.getHigh() << 32) | r.hryvnia.getLow();
    long long totalKopecks1 = h1 * 100 + l.kopeck;
    long long totalKopecks2 = h2 * 100 + r.kopeck;

    if (totalKopecks2 == 0) throw runtime_error("Ділення на нульову суму!");
    return (double)totalKopecks1 / totalKopecks2;
}

Money operator/(const Money& l, double n) {
    if (n == 0) throw runtime_error("Ділення суми на нуль!");

    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long resKopecks = (h1 * 100 + l.kopeck) / n;

    LongLong resH((long)((resKopecks / 100) >> 32), (unsigned long)((resKopecks / 100) & 0xFFFFFFFF));
    return Money(resH, (unsigned char)(resKopecks % 100));
}

Money operator*(const Money& l, double n) {
    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long resKopecks = (h1 * 100 + l.kopeck) * n;

    LongLong resH((long)((resKopecks / 100) >> 32), (unsigned long)((resKopecks / 100) & 0xFFFFFFFF));
    return Money(resH, (unsigned char)(resKopecks % 100));
}

bool operator==(const Money& l, const Money& r) { return (l.hryvnia == r.hryvnia) && (l.kopeck == r.kopeck); }
bool operator!=(const Money& l, const Money& r) { return !(l == r); }

bool operator>(const Money& l, const Money& r) {
    if (l.hryvnia == r.hryvnia) return l.kopeck > r.kopeck;
    return l.hryvnia > r.hryvnia;
}
bool operator<(const Money& l, const Money& r) {
    if (l.hryvnia == r.hryvnia) return l.kopeck < r.kopeck;
    return l.hryvnia < r.hryvnia;
}
bool operator>=(const Money& l, const Money& r) {
    if (l.hryvnia == r.hryvnia) return l.kopeck >= r.kopeck;
    return l.hryvnia > r.hryvnia;
}
bool operator<=(const Money& l, const Money& r) {
    if (l.hryvnia == r.hryvnia) return l.kopeck <= r.kopeck;
    return l.hryvnia < r.hryvnia;
}

ostream& operator<<(ostream& out, const Money& obj) {
    out << string(obj);
    return out;
}

istream& operator>>(istream& in, Money& obj) {
    LongLong h; unsigned int k;
    cout << "Enter hryvnias:\n"; in >> h;
    cout << "Enter kopecks (0-99): "; in >> k;

    obj.setHryvnia(h);
    obj.setKopeck((unsigned char)k);
    return in;
}