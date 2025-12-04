#include <iostream>
using namespace std;

class Date {
private:
    int year, month, day;

    int daysInMonth(int m, int y) {
        int d[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
        if (m == 2) {
            bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
            return leap ? 29 : 28;
        }
        return d[m - 1];
    }

    void normalize() {
        while (day > daysInMonth(month, year)) {
            day -= daysInMonth(month, year);
            month++;
            if (month > 12) {
                month = 1;
                year++;
            }
        }
        while (day < 1) {
            month--;
            if (month < 1) {
                month = 12;
                year--;
            }
            day += daysInMonth(month, year);
        }
        while (month > 12) {
            month -= 12;
            year++;
        }
        while (month < 1) {
            month += 12;
            year--;
        }
    }

public:
    Date() {
        year = 0;
        month = 1;
        day = 1;
        cout << "Створено об'єкт дати (дефолт)\n";
    }

    Date(int y, int m, int d) {
        year = y;
        month = m;
        day = d;
        normalize();
        cout << "Створено об'єкт дати (з параметрами)\n";
    }

    ~Date() {
        cout << "Об'єкт дати знищено\n";
    }

    void input() {
        cin >> year >> month >> day;
        normalize();
    }

    void output() {
        cout << year << "." << month << "." << day << endl;
    }

    string season() {
        if (month == 12 || month == 1 || month == 2) return "Зима";
        if (month >= 3 && month <= 5) return "Весна";
        if (month >= 6 && month <= 8) return "Літо";
        return "Осінь";
    }

    Date operator+(const Date &other) {
        Date t(year + other.year, month + other.month, day + other.day);
        t.normalize();
        return t;
    }

    Date operator-(const Date &other) {
        Date t(year - other.year, month - other.month, day - other.day);
        t.normalize();
        return t;
    }
};

int main() {
    Date d1;
    cout << "Введіть дату (рік місяць день): ";
    d1.input();

    cout << "Введена дата: ";
    d1.output();
    cout << "Пора року: " << d1.season() << endl;

    Date d2(1, 2, 15);
    cout << "Дата d2: ";
    d2.output();

    Date sum = d1 + d2;
    cout << "Результат d1 + d2: ";
    sum.output();

    Date diff = d1 - d2;
    cout << "Результат d1 - d2: ";
    diff.output();

    return 0;
}
