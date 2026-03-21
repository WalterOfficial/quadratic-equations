#include <iostream>
#include <iomanip>
#include <cmath>
#include <clocale>
#include <windows.h>
#include <io.h>
#include <fcntl.h>

using namespace std;

double f(double a, double b, double c, double x) {
    return a * x * x + b * x + c;
}

double dfdx_exact(double a, double b, double /*c*/, double x) {
    return 2.0 * a * x + b;
}

bool newton_root_symbolic(double a, double b, double c, double x0, double eps, int max_iter, double &root, int &iters) {
    double x = x0;
    for (int i = 0; i < max_iter; ++i) {
        double fx = f(a, b, c, x);
        double dfx = dfdx_exact(a, b, c, x);
        if (fabs(dfx) < 1e-12) {
            iters = i + 1;
            return false;
        }
        double x1 = x - fx / dfx;
        if (fabs(x1 - x) < eps || fabs(fx) < eps) {
            root = x1;
            iters = i + 1;
            return true;
        }
        x = x1;
    }
    root = x;
    iters = max_iter;
    return true;
}

bool newton_root_exact(double a, double b, double c, double x0, double eps, int max_iter, double &root, int &iters) {
    double x = x0;
    for (int i = 0; i < max_iter; ++i) {
        double fx = f(a, b, c, x);
        double dfx = dfdx_exact(a, b, c, x);
        if (fabs(dfx) < 1e-12) {
            iters = i + 1;
            return false;
        }
        double x1 = x - fx / dfx;
        if (fabs(x1 - x) < eps || fabs(fx) < eps) {
            root = x1;
            iters = i + 1;
            return true;
        }
        x = x1;
    }
    root = x;
    iters = max_iter;
    return true;
}

int main() {
    // Переключаем консоль в UTF-16 для корректного вывода кириллицы
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
    setlocale(LC_ALL, "Russian");
    double a = 0.0, b = 0.0, c = 0.0;
    wcout << L"Введите коэффициенты a, b, c через пробел: ";
    if (!(wcin >> a >> b >> c)) {
        wcout << L"Ошибка ввода.\n";
        return 1;
    }

    if (fabs(a) < 1e-12) {
        wcout << L"Это не квадратное уравнение (a = 0).\n";
        return 1;
    }

    double D = b * b - 4.0 * a * c;
    if (D < 0) {
        wcout << L"Дискриминант < 0. Действительных корней нет.\n";
        return 0;
    }

    // Экстремум параболы
    double x_v = -b / (2.0 * a);
    double delta = max(1.0, fabs(x_v));
    double x0_left = x_v - delta;
    double x0_right = x_v + delta;

    double eps = 1e-10;
    int max_iter = 100;

    double root1 = 0.0, root2 = 0.0;
    int it1 = 0, it2 = 0;
    bool ok1 = newton_root_symbolic(a, b, c, x0_left, eps, max_iter, root1, it1);
    bool ok2 = newton_root_symbolic(a, b, c, x0_right, eps, max_iter, root2, it2);

    double x0_pure1 = 0.0, x0_pure2 = 0.0;
    wcout << L"\nВведите две стартовые точки x0 для чистого метода Ньютона: ";
    if (!(wcin >> x0_pure1 >> x0_pure2)) {
        wcout << L"Ошибка ввода.\n";
        return 1;
    }
    double root_pure1 = 0.0, root_pure2 = 0.0;
    int it_pure1 = 0, it_pure2 = 0;
    bool ok_pure1 = newton_root_exact(a, b, c, x0_pure1, eps, max_iter, root_pure1, it_pure1);
    bool ok_pure2 = newton_root_exact(a, b, c, x0_pure2, eps, max_iter, root_pure2, it_pure2);

    wcout << fixed << setprecision(10);
    wcout << L"Метод Ньютона (символьная производная), старт от экстремума в обе стороны:\n";
    if (ok1) {
        wcout << L"Корень 1: " << root1 << L" (итераций: " << it1 << L")\n";
    } else {
        wcout << L"Корень 1: не удалось (производная близка к нулю).\n";
    }
    if (ok2) {
        wcout << L"Корень 2: " << root2 << L" (итераций: " << it2 << L")\n";
    } else {
        wcout << L"Корень 2: не удалось (производная близка к нулю).\n";
    }

    wcout << L"\nЧистый метод Ньютона (точная производная), заданные стартовые точки:\n";
    if (ok_pure1) {
        wcout << L"Корень 1: " << root_pure1 << L" (итераций: " << it_pure1 << L")\n";
    } else {
        wcout << L"Корень 1: не удалось (производная близка к нулю).\n";
    }
    if (ok_pure2) {
        wcout << L"Корень 2: " << root_pure2 << L" (итераций: " << it_pure2 << L")\n";
    } else {
        wcout << L"Корень 2: не удалось (производная близка к нулю).\n";
    }

    system("pause");
    return 0;
}
