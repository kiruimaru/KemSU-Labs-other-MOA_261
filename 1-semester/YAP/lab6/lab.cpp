#include <fstream>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

void writeEvenNumbersToTextFile();
void readNumbersFromTextFile();
void findMinimumPositiveInTextFile();
void sumEvenNumbersInBinaryFile();
void findMinimumPositiveInBinaryFile();

int main()
{
    writeEvenNumbersToTextFile();
    readNumbersFromTextFile();
    findMinimumPositiveInTextFile();
    sumEvenNumbersInBinaryFile();
    findMinimumPositiveInBinaryFile();

    return 0;
}

void writeEvenNumbersToTextFile()
{
    int n;
    int m;
    string fileName;

    cout << "Задание 1. Четные числа в текстовом файле\n";
    cout << "Имя файла: ";
    cin >> fileName;
    cout << "Сколько чисел записать: ";
    if (!(cin >> n) || n < 0)
    {
        cout << "Количество должно быть неотрицательным числом.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cout << "Сколько чисел прочитать: ";
    if (!(cin >> m) || m < 0)
    {
        cout << "Количество должно быть неотрицательным числом.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    ofstream file(fileName);
    if (!file)
    {
        cout << "Не удалось открыть файл.\n";
        return;
    }

    for (long long i = 1; i <= n; ++i)
    {
        file << i * 2 << "\n";
    }
    file.close();
    if (!file)
    {
        cout << "Не удалось записать данные в файл.\n";
        return;
    }

    ifstream input(fileName);
    if (!input)
    {
        cout << "Не удалось открыть файл для чтения.\n";
        return;
    }

    int number;
    int readCount = 0;
    while (readCount < m && input >> number)
    {
        cout << number << " ";
        ++readCount;
    }
    cout << "\n\n";
}

void readNumbersFromTextFile()
{
    string fileName;
    cout << "Задание 2. Сумма четных чисел в текстовом файле\n";
    cout << "Имя текстового файла: ";
    cin >> fileName;

    ifstream file(fileName);
    if (!file)
    {
        cout << "Не удалось открыть файл.\n";
        return;
    }

    int number;
    long long sum = 0;
    while (file >> number)
    {
        if (number % 2 == 0)
        {
            sum += number;
        }
    }

    cout << "Сумма четных чисел: " << sum << "\n";
    cout << "\n";
}

void findMinimumPositiveInTextFile()
{
    string fileName;
    cout << "Задание 3. Минимальное положительное число в текстовом файле\n";
    cout << "Имя текстового файла: ";
    cin >> fileName;

    ifstream file(fileName);
    if (!file)
    {
        cout << "Не удалось открыть файл.\n";
        return;
    }

    int number;
    int minimum = 0;
    bool found = false;

    while (file >> number)
    {
        if (number > 0 && (!found || number < minimum))
        {
            minimum = number;
            found = true;
        }
    }

    if (found)
    {
        cout << "Минимальное положительное число: " << minimum << "\n";
    }
    else
    {
        cout << "Положительных чисел нет.\n";
    }
    cout << "\n";
}

void sumEvenNumbersInBinaryFile()
{
    string fileName;
    cout << "Задание 4. Сумма четных чисел в бинарном файле\n";
    cout << "Имя бинарного файла: ";
    cin >> fileName;

    ifstream file(fileName, ios::binary);
    if (!file)
    {
        cout << "Не удалось открыть файл.\n";
        return;
    }

    int number;
    long long sum = 0;
    while (file.read(reinterpret_cast<char*>(&number), sizeof(number)))
    {
        if (number % 2 == 0)
        {
            sum += number;
        }
    }

    cout << "Сумма четных чисел: " << sum << "\n";
    cout << "\n";
}

void findMinimumPositiveInBinaryFile()
{
    string fileName;
    cout << "Задание 5. Минимальное положительное число в бинарном файле\n";
    cout << "Имя бинарного файла: ";
    cin >> fileName;

    ifstream file(fileName, ios::binary);
    if (!file)
    {
        cout << "Не удалось открыть файл.\n";
        return;
    }

    int number;
    int minimum = 0;
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&number), sizeof(number)))
    {
        if (number > 0 && (!found || number < minimum))
        {
            minimum = number;
            found = true;
        }
    }

    if (found)
    {
        cout << "Минимальное положительное число: " << minimum << "\n";
    }
    else
    {
        cout << "Положительных чисел нет.\n";
    }
    cout << "\n";
}
