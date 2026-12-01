#include <cctype>
#include <clocale>
#include <codecvt>
#include <cwctype>
#include <iostream>
#include <limits>
#include <locale>
#include <random>
#include <string>
#include <vector>

using namespace std;

bool isPalindrome(const string& text);
void palindromeTask();
void checkPassword();
void lengthTask();
size_t stringLength(const char* text);
void encryptionTask();
void encryptText(char* text, int shift);
void generatePeople();
void simpleSearch();
void clearInputLine();

int main()
{
    setlocale(LC_ALL, "");

    palindromeTask();
    checkPassword();
    lengthTask();
    encryptionTask();
    generatePeople();
    simpleSearch();

    return 0;
}

void palindromeTask()
{
    cout << "Задание 1. Палиндром\n";
    cout << "Введите текст: ";
    string text;
    getline(cin, text);

    if (isPalindrome(text))
    {
        cout << "Это палиндром.\n\n";
    }
    else
    {
        cout << "Это не палиндром.\n\n";
    }
}

bool isPalindrome(const string& text)
{
    wstring_convert<codecvt_utf8<wchar_t>> converter;
    wstring wideText = converter.from_bytes(text);
    wstring letters;

    for (wchar_t symbol : wideText)
    {
        if (iswalpha(symbol))
        {
            letters += towlower(symbol);
        }
    }

    for (size_t left = 0; left < letters.size() / 2; ++left)
    {
        size_t right = letters.size() - 1 - left;
        if (letters[left] != letters[right])
        {
            return false;
        }
    }

    return true;
}

void checkPassword()
{
    cout << "Задание 2. Проверка пароля\n";
    string password;
    cout << "Введите пароль: ";
    getline(cin, password);

    bool lengthIsCorrect = password.size() >= 8 && password.size() <= 14;
    bool symbolsAreCorrect = true;
    bool hasUpper = false;
    bool hasLower = false;
    bool hasDigit = false;
    bool hasOther = false;

    for (unsigned char symbol : password)
    {
        if (symbol < 33 || symbol > 126)
        {
            symbolsAreCorrect = false;
        }
        else if (isupper(symbol))
        {
            hasUpper = true;
        }
        else if (islower(symbol))
        {
            hasLower = true;
        }
        else if (isdigit(symbol))
        {
            hasDigit = true;
        }
        else
        {
            hasOther = true;
        }
    }

    int classes = hasUpper + hasLower + hasDigit + hasOther;
    bool passwordIsCorrect = lengthIsCorrect && symbolsAreCorrect && classes >= 3;

    if (passwordIsCorrect)
    {
        cout << "Пароль подходит.\n";
    }
    else
    {
        cout << "Пароль не подходит.\n";
    }
    cout << "\n";
}

void lengthTask()
{
    char text[256];

    cout << "Задание 3. Длина строки\n";
    cout << "Введите текст: ";
    if (!cin.getline(text, sizeof(text)))
    {
        cout << "Не удалось прочитать строку (максимум 255 байт).\n\n";
        cin.clear();
        clearInputLine();
        return;
    }

    cout << "Длина строки в байтах: " << stringLength(text) << "\n\n";
}

size_t stringLength(const char* text)
{
    size_t length = 0;

    while (text[length] != '\0')
    {
        ++length;
    }

    return length;
}

void encryptionTask()
{
    char text[256];
    int shift;

    cout << "Задание 4. Шифрование текста\n";
    cout << "Введите текст на латинице: ";
    if (!cin.getline(text, sizeof(text)))
    {
        cout << "Не удалось прочитать строку (максимум 255 байт).\n\n";
        cin.clear();
        clearInputLine();
        return;
    }
    cout << "Введите сдвиг: ";
    if (!(cin >> shift))
    {
        cout << "Сдвиг должен быть целым числом.\n\n";
        cin.clear();
        clearInputLine();
        return;
    }
    clearInputLine();

    encryptText(text, shift);
    cout << "Результат: " << text << "\n\n";
}

void encryptText(char* text, int shift)
{
    shift %= 26;

    for (int i = 0; text[i] != '\0'; ++i)
    {
        if (text[i] >= 'A' && text[i] <= 'Z')
        {
            text[i] = 'A' + (text[i] - 'A' + shift + 26) % 26;
        }
        else if (text[i] >= 'a' && text[i] <= 'z')
        {
            text[i] = 'a' + (text[i] - 'a' + shift + 26) % 26;
        }
    }
}

void generatePeople()
{
    vector<string> names = {"Иван", "Анна", "Петр", "Мария", "Олег"};
    vector<string> surnames = {"Иванов", "Петрова", "Сидоров", "Кузнецова"};

    int count;
    cout << "Задание 5. Случайные люди\n";
    cout << "Сколько людей вывести: ";
    if (!(cin >> count) || count < 0)
    {
        cout << "Количество должно быть неотрицательным числом.\n\n";
        cin.clear();
        clearInputLine();
        return;
    }
    clearInputLine();

    random_device device;
    mt19937 generator(device());
    uniform_int_distribution<size_t> nameIndex(0, names.size() - 1);
    uniform_int_distribution<size_t> surnameIndex(0, surnames.size() - 1);

    for (int i = 0; i < count; ++i)
    {
        cout << names[nameIndex(generator)] << " " << surnames[surnameIndex(generator)] << "\n";
    }
    cout << "\n";
}

void simpleSearch()
{
    int count;
    cout << "Задание 6. Поиск строк\n";
    cout << "Количество строк: ";
    if (!(cin >> count) || count < 0)
    {
        cout << "Количество должно быть неотрицательным числом.\n\n";
        cin.clear();
        clearInputLine();
        return;
    }
    clearInputLine();

    vector<string> data(count);
    for (int i = 0; i < count; ++i)
    {
        cout << "Строка " << i + 1 << ": ";
        getline(cin, data[i]);
    }

    string query;
    cout << "Поисковая строка: ";
    getline(cin, query);

    cout << "Найденные строки:\n";
    for (const string& line : data)
    {
        if (line.find(query) != string::npos)
        {
            cout << line << "\n";
        }
    }
}

void clearInputLine()
{
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
