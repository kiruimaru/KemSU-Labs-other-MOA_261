#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    vector<string> cities;
    string city;

    cout << "Введите 5 названий городов:\n";

    for (int i = 0; i < 5; ++i)
    {
        cout << "Город " << i + 1 << ": ";
        cin >> city;
        cities.push_back(city);
    }

    cout << "\nСписок городов:\n";

    for (size_t i = 0; i < cities.size(); ++i)
    {
        cout << i << ": " << cities[i] << "\n";
    }

    cout << "\nКоличество элементов: " << cities.size() << "\n";

    return 0;
}
