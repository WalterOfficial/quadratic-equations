#pragma once

constexpr double m_pi_rad = 3.1415926535;
constexpr double m_pi = 180.0;

double get_pow( double num, double powr ) {
    double num2 = num;

    if ( powr == 0 )
        return 1;

    for ( int i = 1; i < powr; i++ )
        num2 = num2 * num;

    auto lognum = log( num );
    auto exp1 = exp( powr * lognum );

    return powr < 1.0 ? exp1 : num2;
}

double get_sqrt( double x, double sqrts ) {
    return get_pow( x, 1.0 / sqrts );
}

double sqrt_heron( double s, int n ) {
    if ( s == 0 ) return 0;
    double x = s / n; // Грубое начальное приближение

    for ( int i = 0; i < 20; ++i ) {
        // Формула: x = (1/n) * ((n-1)*x + s/x^(n-1))
        x = ( 1.0 / n ) * ( ( n - 1 ) * x + s / std::pow( x, n - 1 ) );
    }
    return x;
}

int factorial( int n ) {
    if ( n > 1 )
        return n * factorial( n - 1 );
    else
        return 1;
}

double deg_to_rad( double n ) {
    return n * ( m_pi_rad / m_pi );
}

double rad_to_deg( double n ) {
    return n * ( m_pi / m_pi_rad );
}

double normalize( double x ) {
    x = fmod( x, 360.0 );

    if ( x > 180.0 ) x -= 360.0;
    if ( x < -180.0 ) x += 360.0;

    return x;
}

double my_log( double x ) {
    if ( x <= 0 ) return NAN;

    double y = 1.0; // начальное приближение

    for ( int i = 0; i < 20; i++ ) {
        y = y - ( exp( y ) - x ) / exp( y );
    }

    return y;
}

double my_log_base( double x, double base ) { return my_log( x ) / my_log( base ); }

double get_sin( double x ) {
    double sum = 0.0;
    for ( int i = 1; i <= 5; i++ )
        sum += get_pow( -1, i - 1 ) * ( get_pow( x, 2 * i - 1 ) / factorial( 2 * i - 1 ) );

    const double eps = 1e-3;
    if ( fabs( sum ) < eps )
        return 0.0;

    return sum;
}

double get_cos( double x ) {
    double sum = 0.0;
    for ( int i = 0; i <= 5; i++ )
        sum += get_pow( -1, i ) * ( get_pow( x, 2 * i ) / factorial( 2 * i ) );

    const double eps = 1e-3;
    if ( fabs( sum ) < eps )
        return 0.0;

    return sum;
}

#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

// Функция и её производная для квадратного уравнения ax? + bx + c = 0
double f( double x, double a, double b, double c ) {
    return a * x * x + b * x + c;
}

double f_prime( double x, double a, double b ) {
    return 2 * a * x + b;
}

// Метод Ньютона для поиска одного корня
double newton_method( double x0, double a, double b, double c,
                      double tol = 1e-10, int max_iter = 100 ) {
    double x = x0;
    cout << fixed << setprecision( 10 );

    for ( int i = 0; i < max_iter; ++i ) {
        double fx = f( x, a, b, c );
        double dfx = f_prime( x, a, b );

        // Проверяем деление на ноль (вершина параболы)
        if ( abs( dfx ) < 1e-12 ) {
            cout << "Производная ? 0 ? возможна вершина параболы или ошибка\n";
            return NAN;
        }

        double x_new = x - fx / dfx;

        cout << "Итерация " << setw( 2 ) << i + 1
            << ": x = " << setw( 15 ) << x_new
            << ", f(x) = " << setw( 15 ) << fx << "\n";

        if ( abs( x_new - x ) < tol ) {
            return x_new;
        }

        x = x_new;
    }

    cout << "Не сошлось за " << max_iter << " итераций\n";
    return x;
}

void calculate_discriminant( double a, double b, double c ) {
    double D = 0.0;

    double x1 = 0.0;
    double x2 = 0.0;

    D = ( b * b ) - 4 * a * c;

    if ( D > 0 ) {
        x1 = ( -b + get_sqrt( D, 2 ) ) / ( 2 * a );
        x2 = ( -b - get_sqrt( D, 2 ) ) / ( 2 * a );

        cout << "x1: " << x1 << '\n';
        cout << "x2: " << x2 << '\n';
    }
    else if ( D == 0 ) {
        x1 = -( b / 2 * a );
    }
    else if ( D < 0 ) {
        cout << "Нет корней!";
    }
}