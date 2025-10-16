/*Задача 9
Створити інтерфейс Figure з методами обчислення площі та периметра, а також методом, що виводить інформацію про фігуру на екран.
Створити похідні класи: Rectangle (прямокутник), Circle (коло), Triangle (трикутник) зі своїми методами обчислення площі і періметра.
Створити масив n фігур і вивести повну інформацію про фігури на екран.
*/

#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
#include <limits>

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

using namespace std;

constexpr double PI = 3.14159265358979323846;

struct Figure {
    virtual ~Figure() = default;
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual wstring name() const = 0;
    virtual void print() const = 0;
};

struct RectangleF : Figure {
    double w, h;
    RectangleF(double W, double H) : w(W), h(H) {}
    double area() const override { return w * h; }
    double perimeter() const override { return 2 * (w + h); }
    wstring name() const override { return L"Прямокутник"; }
    void print() const override {
        wcout << name() << L": w=" << w << L", h=" << h
            << L", S=" << area() << L", P=" << perimeter() << L"\n";
    }
};

struct CircleF : Figure {
    double r;
    CircleF(double R) : r(R) {}
    double area() const override { return PI * r * r; }
    double perimeter() const override { return 2 * PI * r; }
    wstring name() const override { return L"Коло"; }
    void print() const override {
        wcout << name() << L": r=" << r
            << L", S=" << area() << L", P=" << perimeter() << L"\n";
    }
};

struct TriangleF : Figure {
    double a, b, c;
    TriangleF(double A, double B, double C) : a(A), b(B), c(C) {}
    double perimeter() const override { return a + b + c; }
    double area() const override {
        double p = perimeter() / 2.0;
        return sqrt(max(0.0, p * (p - a) * (p - b) * (p - c)));
    }
    wstring name() const override { return L"Трикутник"; }
    void print() const override {
        wcout << name() << L": a=" << a << L", b=" << b << L", c=" << c
            << L", S=" << area() << L", P=" << perimeter() << L"\n";
    }
};

int main() {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
#endif
    ios::sync_with_stdio(false);
    wcin.tie(nullptr);
    wcout.setf(std::ios::fixed);
    wcout << setprecision(2);

    int n;
    wcout << L"Кількість фігур: ";
    if (!(wcin >> n) || n <= 0) return 0;

    Figure** arr = new Figure * [n] {};

    for (int i = 0; i < n; ++i) {
        int t;
        wcout << L"\nФігура " << i + 1 << L": 1-прямокутник, 2-коло, 3-трикутник. Вибір: ";
        wcin >> t;
        if (t == 1) {
            double w, h;
            wcout << L"Введіть w h: ";
            wcin >> w >> h;
            if (w <= 0 || h <= 0) { wcout << L"Параметри мають бути > 0.\n"; --i; continue; }
            arr[i] = new RectangleF(w, h);
        }
        else if (t == 2) {
            double r;
            wcout << L"Введіть r: ";
            wcin >> r;
            if (r <= 0) { wcout << L"Радіус має бути > 0.\n"; --i; continue; }
            arr[i] = new CircleF(r);
        }
        else if (t == 3) {
            double a, b, c;
            wcout << L"Введіть a b c: ";
            wcin >> a >> b >> c;
            if (!(a > 0 && b > 0 && c > 0 && a + b > c && a + c > b && b + c > a)) {
                wcout << L"Невірні сторони трикутника.\n"; --i; continue;
            }
            arr[i] = new TriangleF(a, b, c);
        }
        else {
            wcout << L"Невірний вибір.\n"; --i;
        }
    }

    wcout << L"\nПовна інформація про фігури:\n";
    for (int i = 0; i < n; ++i) arr[i]->print();

    for (int i = 0; i < n; ++i) delete arr[i];
    delete[] arr;

    wcout << L"\nНатисніть Enter, щоб вийти...";
    wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
    wcin.get();
    return 0;
}