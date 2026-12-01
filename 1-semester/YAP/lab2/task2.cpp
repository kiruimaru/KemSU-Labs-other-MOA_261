#include <iostream>
#include <string>

using namespace std;

int main()
{
    int number;

    cout << "Введите число от 0 до 9999: ";
    cin >> number;

    if (number < 0 || number > 9999)
    {
        cout << "Число должно быть от 0 до 9999!\n";
        return 1;
    }

    string numberString = to_string(number);

    while (numberString.length() < 4)
    {
        numberString = "0" + numberString;
    }

    bool isPalindrome = true;

    for (size_t i = 0; i < numberString.length() / 2; ++i)
    {
        if (numberString[i] != numberString[numberString.length() - 1 - i])
        {
            isPalindrome = false;
            break;
        }
    }

    if (isPalindrome)
    {
        cout << "Число " << numberString << " является палиндромом.\n";
    }
    else
    {
        cout << "Число " << numberString << " не является палиндромом.\n";
    }

    return 0;
}
