#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>

using namespace std;

void matrixCreate();
void processMatrix(vector<vector<int>>& matrix);
void matrixFormula();
vector<vector<double>> matrixTransposed(const vector<vector<double>>& matrix);
void printMatrix(const vector<vector<double>>& matrix);

int main()
{
    matrixCreate();
    matrixFormula();
}

void matrixCreate()
{
    int n;
    cout << "Введите размер матрицы: ";
    cin >> n;

    if (n <= 0) {
        cout << "Размер должен быть положительным.\n";
        return;
    }

    vector<vector<int>> matrix;

    srand(static_cast<unsigned>(time(nullptr)));

    for (int i = 0; i < n; ++i) {
        vector<int> row(n); // Создаём строку из n элементов.

        for (int j = 0; j < n; ++j) {
            row[j] = rand() % 21 - 10;
        }

        matrix.push_back(row); // Добавляем заполненную строку.
    }

    cout << "Матрица:\n";

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << matrix[i][j] << '\t';
        }
        cout << '\n';
    }
    
    processMatrix(matrix);
}

void processMatrix(vector<vector<int>>& matrix)
{
    int n = static_cast<int>(matrix.size());

    int greenRow = -1;
    int greenCol = -1;
    int redRow = -1;
    int redCol = -1;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i >= j && i + j <= n - 1) {
                if (matrix[i][j] < 0) {
                    if (greenRow == -1 ||
                        matrix[i][j] > matrix[greenRow][greenCol]) {
                        greenRow = i;
                        greenCol = j;
                    }
                }
            }

            if (i <= j && i + j <= n - 1) {
                if (matrix[i][j] > 0) {
                    if (redRow == -1 ||
                        matrix[i][j] < matrix[redRow][redCol]) {
                        redRow = i;
                        redCol = j;
                    }
                }
            }
        }
    }

    if (greenRow != -1) {
        cout << "Максимальный отрицательный(green): "
             << matrix[greenRow][greenCol] << '\n';
    } else {
        cout << "Отрицательных элементов нет(green).\n";
    }

    if (redRow != -1) {
        cout << "Минимальный положительный(red): "
             << matrix[redRow][redCol] << '\n';
    } else {
        cout << "Положительных элементов нет в красной области.\n";
    }
}

vector<vector<double>> matrixTransposed(const vector<vector<double>>& matrix)
{
    if (matrix.empty()) {
        return {};
    }

    int n = static_cast<int>(matrix.size());    // Количество строк.
    int m = static_cast<int>(matrix[0].size()); // Количество столбцов.

    vector<vector<double>> result(m, vector<double>(n));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            result[j][i] = matrix[i][j];
        }
    }

    return result;
}

void printMatrix(const vector<vector<double>>& matrix)
{
    for (int i = 0; i < static_cast<int>(matrix.size()); ++i) {
        for (int j = 0; j < static_cast<int>(matrix[i].size()); ++j) {
            cout << matrix[i][j] << '\t';
        }
        cout << '\n';
    }
}

void matrixFormula()
{
    ifstream file("data.txt");

    if (!file) {
        cout << "Не удалось открыть файл.\n";
        return;
    }

    int n, m;

    if (!(file >> n >> m) || n <= 0 || m <= 0) {
        cout << "Некорректные размеры матрицы.\n";
        return;
    }

    vector<vector<double>> a(n, vector<double>(m));
    vector<vector<double>> c(n, vector<double>(m));
    vector<double> b(m);
    vector<double> d(m);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (!(file >> a[i][j])) {
                cout << "Не удалось прочитать элемент матрицы A.\n";
                return;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (!(file >> c[i][j])) {
                cout << "Не удалось прочитать элемент матрицы C.\n";
                return;
            }
        }
    }

    for (int i = 0; i < m; ++i) {
        if (!(file >> b[i])) {
            cout << "Не удалось прочитать элемент вектора B.\n";
            return;
        }
    }

    for (int i = 0; i < m; ++i) {
        if (!(file >> d[i])) {
            cout << "Не удалось прочитать элемент вектора D.\n";
            return;
        }
    }

    vector<vector<double>> transposed = matrixTransposed(a);
    vector<vector<double>> product(m, vector<double>(m, 0));
    vector<vector<double>> vectorProduct(m, vector<double>(m));
    vector<vector<double>> result(m, vector<double>(m));

    // Строку i матрицы A^T умножаем на столбец j матрицы C.
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < m; ++j) {
            for (int k = 0; k < n; ++k) {
                product[i][j] += transposed[i][k] * c[k][j];
            }
        }
    }

    // B хранится как столбец, D^T как строка; произведение имеет размер m x m.
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < m; ++j) {
            vectorProduct[i][j] = 4 * b[i] * d[j];
            result[i][j] = product[i][j] + vectorProduct[i][j];
        }
    }

    cout << "\nЗадание 2: A^T * C + 4 * B * D^T\n";
    cout << "Матрица A:\n";
    printMatrix(a);
    cout << "Матрица C:\n";
    printMatrix(c);

    cout << "Вектор B:\n";
    for (int i = 0; i < m; ++i) {
        cout << b[i] << '\t';
    }
    cout << "\nВектор D:\n";
    for (int i = 0; i < m; ++i) {
        cout << d[i] << '\t';
    }
    cout << '\n';

    cout << "Транспонированная матрица A:\n";
    printMatrix(transposed);
    cout << "A^T * C:\n";
    printMatrix(product);
    cout << "4 * B * D^T:\n";
    printMatrix(vectorProduct);
    cout << "Результат A^T * C + 4 * B * D^T:\n";
    printMatrix(result);
}
