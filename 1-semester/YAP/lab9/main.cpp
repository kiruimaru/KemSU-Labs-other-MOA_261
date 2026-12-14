#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

enum Subject { Mathematics = 1, Informatics, History, Literature };
enum StudyStatus { Excellent = 1, Good, Satisfactory, Failing };

struct Student
{
    string fullName;
    string schoolClass;
    Subject subject;
    StudyStatus status;
    double averageGrade;
};

const string subjectNames[] = {"Математика", "Информатика", "История", "Литература"};
const string statusNames[] = {"Отличник", "Хорошист", "Троечник", "Двоечник"};

void school();
bool readStudents(vector<Student>& students);
void printStudent(const Student& student);
void printStudents(const vector<Student>& students);
void findByClass(const vector<Student>& students);
void findByAverage(const vector<Student>& students);
void showMenu(const vector<Student>& students);

int main()
{
    school();
}

void school()
{
    vector<Student> students;

    if (!readStudents(students)) {
        return;
    }

    printStudents(students);
    showMenu(students);
}

bool readStudents(vector<Student>& students)
{
    ifstream file("data.txt");

    if (!file) {
        cout << "Не удалось открыть файл data.txt.\n";
        return false;
    }

    string line;
    int lineNumber = 0;

    // На каждой строке хранится одна запись. ФИО отделяется точкой с запятой.
    while (getline(file, line)) {
        ++lineNumber;
        istringstream row(line);
        row >> ws;
        if (row.eof()) {
            continue;
        }

        Student student;
        int subject;
        int status;
        string extra;

        if (!getline(row, student.fullName, ';') || student.fullName.empty() ||
            !(row >> student.schoolClass >> subject >> status >> student.averageGrade) ||
            subject < Mathematics || subject > Literature ||
            status < Excellent || status > Failing ||
            student.averageGrade < 2 || student.averageGrade > 5 || row >> extra) {
            cout << "Ошибка в записи на строке " << lineNumber << ".\n";
            return false;
        }

        student.subject = static_cast<Subject>(subject);
        student.status = static_cast<StudyStatus>(status);
        students.push_back(student);
    }

    if (file.bad()) {
        cout << "Ошибка чтения файла data.txt.\n";
        return false;
    }

    if (students.size() <= 10) {
        cout << "В файле должно быть больше десяти записей.\n";
        return false;
    }

    return true;
}

void printStudent(const Student& student)
{
    cout << student.fullName << " | " << student.schoolClass << " | "
         << subjectNames[student.subject - 1] << " | "
         << statusNames[student.status - 1] << " | " << student.averageGrade << '\n';
}

void printStudents(const vector<Student>& students)
{
    cout << "Все ученики (" << students.size() << "):\n";
    cout << "ФИО | Класс | Любимый предмет | Статус | Средний балл\n";
    for (const Student& student : students) {
        printStudent(student);
    }
}

void findByClass(const vector<Student>& students)
{
    cout << "Введите класс (например, 9А): ";
    string line;
    if (!getline(cin, line)) {
        return;
    }

    istringstream input(line);
    string schoolClass;
    string extra;
    if (!(input >> schoolClass) || input >> extra) {
        cout << "Введите класс одним словом.\n";
        return;
    }

    bool found = false;
    for (const Student& student : students) {
        if (student.schoolClass == schoolClass) {
            printStudent(student);
            found = true;
        }
    }

    if (!found) {
        cout << "Ученики этого класса не найдены.\n";
    }
}

void findByAverage(const vector<Student>& students)
{
    cout << "Введите средний балл от 2 до 5 (например, 4.5): ";
    string line;
    if (!getline(cin, line)) {
        return;
    }

    istringstream input(line);
    double averageGrade;
    string extra;
    if (!(input >> averageGrade) || averageGrade < 2 || averageGrade > 5 || input >> extra) {
        cout << "Введите число от 2 до 5. Используйте точку для дробной части.\n";
        return;
    }

    bool found = false;
    for (const Student& student : students) {
        if (student.averageGrade == averageGrade) {
            printStudent(student);
            found = true;
        }
    }

    if (!found) {
        cout << "Ученики с таким средним баллом не найдены.\n";
    }
}

void showMenu(const vector<Student>& students)
{
    while (true) {
        cout << "\n1. Выбор по классу\n"
             << "2. Выбор по среднему баллу\n"
             << "0. Выход\n"
             << "Введите номер пункта: ";

        string line;
        if (!getline(cin, line)) {
            return;
        }

        istringstream input(line);
        int choice;
        string extra;
        if (!(input >> choice) || input >> extra) {
            cout << "Такого пункта меню нет.\n";
            continue;
        }

        switch (choice) {
            case 1:
                findByClass(students);
                break;
            case 2:
                findByAverage(students);
                break;
            case 0:
                return;
            default:
                cout << "Такого пункта меню нет.\n";
        }
    }
}
