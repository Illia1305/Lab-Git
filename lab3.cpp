#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

void checkValidInput() {
    if (cin.fail()) {
        throw "Incorrect input";
    }
}

void checkValidParams(int n, double a, double b, double h) {
    if (n <= 1 || h <= 0 || a > b) {
        throw "Input correct data";// cool
    }
}

double calculate(int n, double x) {
    double y = 0;

    if (x <= 0) {
        y = 1;
        for (int i = 0; i <= n - 1; i++) {
            y *= (i * i + i);
        }
    }
    else {
        for (int i = 0; i <= n - 1; i++) {
            for (int j = 0; j <= n - 1; j++) {
                if (i + j != 0) {
                    y += x / (i + j);
                }
            }
        }
    }

    return y;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    double a, b, h;
    int n, saveToFile;

    try {
        cout << "Введіть початок інтервалу a: ";
        cin >> a;
        checkValidInput();

        cout << "Введіть кінець інтервалу b: ";
        cin >> b;
        checkValidInput();

        cout << "Введіть крок h: ";
        cin >> h;
        checkValidInput();

        cout << "Введіть значення n (n > 1): ";
        cin >> n;
        checkValidInput();

        checkValidParams(n, a, b, h);

        cout << "Записати результати у файл test.txt? (1 - Так, 0 - Ні): ";
        cin >> saveToFile;
        checkValidInput();

        ofstream fout;
        if (saveToFile == 1) {
            fout.open("test.txt");
        }

        for (double x = a; x <= b; x += h) {
            double y = calculate(n, x);
            cout << "x = " << x << "; y = " << y << endl;

            if (saveToFile == 1) {
                fout << "x: " << x << endl;
                fout << "y: " << y << endl;
                fout << "n: " << n << endl;
            }
        }

        if (saveToFile == 1) {
            cout << "Дані записано у файл test.txt" << endl;
        }
    }
    catch (const char* ex) {
        cout << ex << endl;
        return -1;
    }
    catch (...) {
        cout << "Unknown error" << endl;
        return -2;
    }

    return 0;
}
