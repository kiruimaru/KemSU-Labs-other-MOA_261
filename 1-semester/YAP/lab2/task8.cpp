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

    cout << "\nИсходный список:\n";

    for (size_t i = 0; i < cities.size(); ++i)
    {
        cout << i << ": " << cities[i] << "\n";
    }

    int index;
    cout << "\nВведите индекс для удаления (0-" << cities.size() - 1 << "): ";
    cin >> index;

    if (index < 0 || index >= static_cast<int>(cities.size()))
    {
        cout << "Неверный индекс!\n";
        return 0;
    }

    cities.erase(cities.begin() + index);

    cout << "\nОбновленный список:\n";

    for (size_t i = 0; i < cities.size(); ++i)
    {
        cout << i << ": " << cities[i] << "\n";
    }

    return 0;
}
