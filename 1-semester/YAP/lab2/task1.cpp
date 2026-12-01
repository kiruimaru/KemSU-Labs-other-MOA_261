#include <iostream>

using namespace std;

int main()
{
    int firstNumber;
    int secondNumber;

    cout << "Введите первое число: ";
    cin >> firstNumber;
    cout << "Введите второе число: ";
    cin >> secondNumber;

    if (firstNumber > 0 && secondNumber % 2 == 0)
    {
        cout << "да\n";
    }
    else
    {
        cout << "нет\n";
    }

    return 0;
}
