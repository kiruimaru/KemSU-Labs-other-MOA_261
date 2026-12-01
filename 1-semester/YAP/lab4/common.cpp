#include <iostream>
#include <vector>

using namespace std;

void findMinMax(const vector<int>& arr);
void swapMinMax(vector<int>& arr);
void printFrequencies(const vector<int>& arr);

int main()
{
    int n;

    cout << "Введите размер массива: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Размер массива должен быть положительным.\n";
        return 0;
    }

    vector<int> arr(n);

    cout << "Введите элементы массива:\n";
    for (int i = 0; i < n; ++i)
    {
        cin >> arr[i];
    }

    findMinMax(arr);
    swapMinMax(arr);
    printFrequencies(arr);

    return 0;
}

void findMinMax(const vector<int>& arr)
{
    int minimum = arr[0];
    int maximum = arr[0];

    for (size_t i = 1; i < arr.size(); ++i)
    {
        if (arr[i] < minimum)
        {
            minimum = arr[i];
        }

        if (arr[i] > maximum)
        {
            maximum = arr[i];
        }
    }

    cout << "\nМинимальный элемент: " << minimum << "\n";
    cout << "Максимальный элемент: " << maximum << "\n";
}

void swapMinMax(vector<int>& arr)
{
    int minIndex = 0;
    int maxIndex = 0;

    for (size_t i = 1; i < arr.size(); ++i)
    {
        if (arr[i] < arr[minIndex])
        {
            minIndex = i;
        }

        if (arr[i] > arr[maxIndex])
        {
            maxIndex = i;
        }
    }

    int temporary = arr[minIndex];
    arr[minIndex] = arr[maxIndex];
    arr[maxIndex] = temporary;

    cout << "\nМассив после обмена минимума и максимума: ";
    for (int number : arr)
    {
        cout << number << " ";
    }
    cout << "\n";
}

void printFrequencies(const vector<int>& arr)
{
    vector<bool> visited(arr.size(), false);
    int differentCount = 0;

    cout << "\nКоличество различных элементов:\n";

    for (size_t i = 0; i < arr.size(); ++i)
    {
        if (visited[i])
        {
            continue;
        }

        ++differentCount;
        int count = 0;

        for (size_t j = 0; j < arr.size(); ++j)
        {
            if (arr[i] == arr[j])
            {
                ++count;
                visited[j] = true;
            }
        }

        cout << arr[i] << " встречается " << count << " раз.\n";
    }

    cout << "Всего различных элементов: " << differentCount << "\n";
}
