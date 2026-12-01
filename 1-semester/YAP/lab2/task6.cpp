#include <iostream>

using namespace std;

int main()
{
    int n;

    cout << "Введите натуральное число n: ";
    cin >> n;

    if (n < 1)
    {
        cout << "Число должно быть больше 0!\n";
        return 1;
    }

    int sum = 0;

    cout << "Делители: ";

    for (int i = 1; i <= n; ++i)
    {
        if (n % i == 0)
        {
            cout << i << " ";
            sum += i;
        }
    }

    cout << "\nСумма делителей: " << sum << "\n";

    return 0;
}
