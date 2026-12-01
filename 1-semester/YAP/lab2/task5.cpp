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

    for (int i = 1; i <= n; ++i)
    {
        if (n % i == 0)
        {
            cout << i;

            if (i < n)
            {
                cout << " ";
            }
        }
    }

    cout << "\n";
    return 0;
}
