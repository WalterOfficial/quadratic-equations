#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <vector>
#include <algorithm>
#include "Header.h"

using namespace std;

// Метод Ньютона для одного корня
double newton_method( double x0, double a, double b, double c,
                      double tol = 1e-10, int max_iter = 100,
                      bool verbose = true ) {
    double x = x0;
    if ( verbose ) {
        cout << fixed << setprecision( 10 );
        cout << "Старт: x0 = " << x0 << "\n";
    }

    for ( int i = 0; i < max_iter; ++i ) {
        double fx = f( x, a, b, c );
        double dfx = f_prime( x, a, b );

        if ( abs( dfx ) < 1e-12 ) {
            if ( verbose ) cout << "Производная ? 0 ? пропускаем (вершина параболы)\n";
            return NAN;
        }

        double x_new = x - fx / dfx;

        if ( verbose ) {
            cout << "  Итерация " << setw( 2 ) << i + 1
                << ": x = " << setw( 15 ) << x_new
                << ", f(x) = " << setw( 15 ) << fx << "\n";
        }

        if ( abs( x_new - x ) < tol ) {
            if ( verbose ) cout << "Сошлось за " << i + 1 << " итераций\n";
            return x_new;
        }

        x = x_new;
    }

    if ( verbose ) cout << "Не сошлось за " << max_iter << " итераций\n";
    return x;
}

int main( ) {
    setlocale( LC_ALL, "rus" );

    /* Расчёт корней квадратного уравнения по методу Ньютона */
    /*double a, b, c;
    std::cout << "ax? + bx + c = 0\nВведите a, b, c: ";
    std::cin >> a >> b >> c;

    // Проверка, действительно ли уравнение квадратное
    if ( std::fabs( a ) < 1e-9 )
    {
        std::cout << "Коэффициент a ? 0 ? это не квадратное уравнение\n";
        return 0;
    }

    double x = 0.0;                 // начальное приближение
    const int MAX_ITER = 10;
    const double EPS = 1e-9;

    std::cout << std::fixed << std::setprecision( 10 );

    bool converged = false;

    for ( int i = 0; i < MAX_ITER; ++i )
    {
        double f = a * x * x + b * x + c;
        double df = 2 * a * x + b;

        // защита от деления на очень маленькое число
        if ( std::fabs( df ) < 1e-12 )
        {
            std::cout << "Производная близка к нулю ? дальнейшие итерации невозможны\n";
            break;
        }

        double delta = f / df;
        x = x - delta;

        if ( std::fabs( delta ) < EPS )
        {
            converged = true;
            break;
        }
    }

    if ( converged )
    {
        std::cout << "\nКорень: x ? " << x << "\n";
        std::cout << "f(x) = " << ( a * x * x + b * x + c ) << "\n";

        // второй корень по теореме Виета (если он сильно отличается)
        double x2 = -b / a - x;
        if ( std::fabs( x - x2 ) > 1e-5 )
        {
            std::cout << "Второй корень (примерно): " << x2 << "\n";
        }
    }
    else
    {
        std::cout << "\nНе удалось сойтись за " << MAX_ITER << " итераций\n";
        std::cout << "Последнее значение: " << x << "\n";
        std::cout << "Попробуйте другое начальное приближение\n";
    }*/

    return 0;
}