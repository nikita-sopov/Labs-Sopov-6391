#include <iostream>   // cin, cout — консольный ввод/вывод
#include <fstream>    // ifstream, ofstream — файловый ввод/вывод
#include <sstream>    // stringstream — чтение чисел из строки
#include <string>     // std::string
#include <new>        // bad_alloc — исключение при нехватке памяти
#include <climits>    // INT_MAX, INT_MIN — границы int

using namespace std;

namespace {

    struct Matrix {
        int** data = nullptr;
        int size = 0;
        char name = '?';
    };

    constexpr int MAX_MATRIX_SIZE = 1000;

    void allocateMatrix(Matrix& m, int size);
    void freeMatrix(Matrix& m);
    bool loadMatrixFromFile(Matrix& m, const string& filename);
    void multiplyMatrices(const Matrix& m1, const Matrix& m2, Matrix& result);
    bool areMatricesEqual(const Matrix& m1, const Matrix& m2);
    void checkTaskVariant17(const Matrix& A, const Matrix& B, const Matrix& C);

    // ===================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ МЕНЮ =====================

    void clearInput() {
        cin.clear();
        cin.ignore(10000, '\n');
    }

    int readMenuChoice(int minVal, int maxVal) {
        int choice;
        while (true) {
            cout << "Ваш выбор: ";
            if (!(cin >> choice)) {
                cout << "Ошибка: ожидалось целое число. Повторите ввод.\n";
                clearInput();
                continue;
            }
            if (choice < minVal || choice > maxVal) {
                cout << "Ошибка: выберите пункт от " << minVal << " до " << maxVal << ".\n";
                clearInput();
                continue;
            }
            clearInput();
            return choice;
        }
    }

    // ===================== ВВОД МАТРИЦЫ С КЛАВИАТУРЫ В ФАЙЛ =====================

    bool inputMatrixToFile(const string& filename, char matrixName) {
        int n;
        cout << "\nВведите размерность квадратной матрицы " << matrixName
             << " (N x N, 1.." << MAX_MATRIX_SIZE << "): ";
        if (!(cin >> n)) {
            cout << "Ошибка: ожидалось целое число\n";
            clearInput();
            return false;
        }
        clearInput();
        if (n <= 0 || n > MAX_MATRIX_SIZE) {
            cout << "Ошибка: размерность должна быть в диапазоне 1.."
                 << MAX_MATRIX_SIZE << "\n";
            return false;
        }

        ofstream fout(filename);
        if (!fout.is_open()) {
            cout << "Ошибка: не удалось создать файл '" << filename << "'\n";
            return false;
        }

        cout << "Введите элементы матрицы " << matrixName << " построчно ("
             << n << " строк по " << n << " чисел):\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                int val;
                if (!(cin >> val)) {
                    cout << "Ошибка: ожидалось целое число в элементе ["
                         << i + 1 << "][" << j + 1 << "]\n";
                    clearInput();
                    fout.close();
                    return false;
                }
                fout << val;
                if (j + 1 < n) fout << ' ';
            }
            fout << '\n';
        }
        clearInput();
        fout.close();
        cout << "Матрица " << matrixName << " сохранена в файл '" << filename << "'.\n";
        return true;
    }

    // ===================== ЗАГРУЗКА МАТРИЦЫ ИЗ ФАЙЛА =====================

    bool loadMatrixFromFile(Matrix& m, const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) {
            cout << "Ошибка: не удалось открыть файл '" << filename << "'\n";
            return false;
        }

        int** tempRows = nullptr;
        int* rowSizes = nullptr;
        int rowsCapacity = 0;
        int rowsCount = 0;
        string line;
        int lineNumber = 0;

        while (getline(fin, line)) {
            ++lineNumber;
            stringstream ss(line);

            int rowCapacity = 8;
            int* row = new int[rowCapacity];
            int rowLen = 0;
            int val;
            while (ss >> val) {
                if (rowLen == rowCapacity) {
                    int newCapacity = rowCapacity * 2;
                    int* newRow = new int[newCapacity];
                    for (int i = 0; i < rowLen; ++i) newRow[i] = row[i];
                    delete[] row;
                    row = newRow;
                    rowCapacity = newCapacity;
                }
                row[rowLen++] = val;
            }

            string rest;
            if (ss >> rest) {
                cout << "Ошибка формата: в строке " << lineNumber
                     << " обнаружено нечисловое значение '" << rest << "'\n";
                delete[] row;
                for (int i = 0; i < rowsCount; ++i) delete[] tempRows[i];
                delete[] tempRows;
                delete[] rowSizes;
                fin.close();
                return false;
            }

            if (rowLen == 0) {
                delete[] row;
                continue;
            }

            if (rowsCount == rowsCapacity) {
                int newCapacity = (rowsCapacity == 0) ? 8 : rowsCapacity * 2;
                int** newTempRows = new int*[newCapacity];
                int* newRowSizes = new int[newCapacity];
                for (int i = 0; i < rowsCount; ++i) {
                    newTempRows[i] = tempRows[i];
                    newRowSizes[i] = rowSizes[i];
                }
                delete[] tempRows;
                delete[] rowSizes;
                tempRows = newTempRows;
                rowSizes = newRowSizes;
                rowsCapacity = newCapacity;
            }
            tempRows[rowsCount] = row;
            rowSizes[rowsCount] = rowLen;
            ++rowsCount;
        }
        fin.close();

        if (rowsCount == 0) {
            cout << "Ошибка: файл '" << filename << "' пуст или не содержит числовых данных\n";
            delete[] tempRows;
            delete[] rowSizes;
            return false;
        }

        if (rowsCount > MAX_MATRIX_SIZE) {
            cout << "Ошибка: размерность матрицы в файле (" << rowsCount
                 << ") превышает допустимый предел " << MAX_MATRIX_SIZE << "\n";
            for (int i = 0; i < rowsCount; ++i) delete[] tempRows[i];
            delete[] tempRows;
            delete[] rowSizes;
            return false;
        }

        for (int i = 0; i < rowsCount; ++i) {
            if (rowSizes[i] != rowsCount) {
                cout << "Ошибка формата: количество столбцов (" << rowSizes[i]
                     << " в строке " << i + 1 << ") не равно количеству строк ("
                     << rowsCount << ")\n";
                for (int k = 0; k < rowsCount; ++k) delete[] tempRows[k];
                delete[] tempRows;
                delete[] rowSizes;
                return false;
            }
        }

        allocateMatrix(m, rowsCount);
        if (m.data == nullptr) {
            cout << "Не удалось выделить память под матрицу из файла.\n";
            for (int i = 0; i < rowsCount; ++i) delete[] tempRows[i];
            delete[] tempRows;
            delete[] rowSizes;
            return false;
        }

        for (int i = 0; i < rowsCount; ++i) {
            for (int j = 0; j < rowsCount; ++j) {
                m.data[i][j] = tempRows[i][j];
            }
        }

        for (int i = 0; i < rowsCount; ++i) delete[] tempRows[i];
        delete[] tempRows;
        delete[] rowSizes;

        return true;
    }

    // ===================== ВЫДЕЛЕНИЕ / ОСВОБОЖДЕНИЕ ПАМЯТИ =====================

    void allocateMatrix(Matrix& m, int size) {
        freeMatrix(m);
        if (size <= 0) {
            cout << "Ошибка: размерность матрицы должна быть положительной\n";
            return;
        }
        if (size > MAX_MATRIX_SIZE) {
            cout << "Ошибка: размерность " << size << " превышает допустимый предел "
                 << MAX_MATRIX_SIZE << "\n";
            return;
        }

        m.size = size;
        try {
            m.data = new int*[size];
            for (int i = 0; i < size; ++i) {
                m.data[i] = new int[size];
                for (int j = 0; j < size; ++j) {
                    m.data[i][j] = 0;
                }
            }
        }
        catch (const bad_alloc&) {
            cout << "Ошибка: недостаточно памяти для матрицы размером "
                 << size << "x" << size << "\n";
            if (m.data != nullptr) {
                for (int i = 0; i < size; ++i) {
                    delete[] m.data[i];
                }
                delete[] m.data;
                m.data = nullptr;
            }
            m.size = 0;
        }
    }

    void freeMatrix(Matrix& m) {
        if (m.data != nullptr) {
            for (int i = 0; i < m.size; ++i) {
                delete[] m.data[i];
            }
            delete[] m.data;
            m.data = nullptr;
        }
        m.size = 0;
    }

    // ===================== УМНОЖЕНИЕ И СРАВНЕНИЕ =====================

    void multiplyMatrices(const Matrix& m1, const Matrix& m2, Matrix& result) {
        if (m1.data == nullptr || m2.data == nullptr || m1.size <= 0 || m2.size <= 0) {
            cout << "Ошибка: невозможно перемножить пустые матрицы\n";
            return;
        }
        if (m1.size != m2.size) {
            cout << "Ошибка: размерности матриц не совпадают ("
                 << m1.size << "x" << m1.size << " и "
                 << m2.size << "x" << m2.size << ")\n";
            return;
        }

        int n = m1.size;
        allocateMatrix(result, n);
        if (result.data == nullptr) {
            cout << "Ошибка: не удалось выделить память под результат умножения\n";
            return;
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                long long sum = 0;
                for (int k = 0; k < n; ++k) {
                    sum += 1LL * m1.data[i][k] * m2.data[k][j];
                }
                if (sum > INT_MAX || sum < INT_MIN) {
                    cout << "Предупреждение: переполнение int в элементе [" << i + 1
                         << "][" << j + 1 << "] результата умножения (значение " << sum
                         << "). Результат будет искажён\n";
                }
                result.data[i][j] = static_cast<int>(sum);
            }
        }
    }

    bool areMatricesEqual(const Matrix& m1, const Matrix& m2) {
        if (m1.size != m2.size || m1.data == nullptr || m2.data == nullptr) {
            return false;
        }
        for (int i = 0; i < m1.size; ++i) {
            for (int j = 0; j < m1.size; ++j) {
                if (m1.data[i][j] != m2.data[i][j]) {
                    return false;
                }
            }
        }
        return true;
    }

    // ===================== ПРОВЕРКА ЗАДАНИЯ (ВАРИАНТ 17) =====================

    void checkTaskVariant17(const Matrix& A, const Matrix& B, const Matrix& C) {
        cout << "\nПроверка условия:\n";

        if (C.data == nullptr || C.size == 0) {
            cout << "Ошибка: матрица C не задана\n";
            return;
        }

        if ((A.data == nullptr || A.size == 0) && (B.data == nullptr || B.size == 0)) {
            cout << "Матрица A и матрица B не заданы\n";
            return;
        }

        bool isASquared = false;
        bool isBSquared = false;

        if (A.data != nullptr && A.size == C.size) {
            Matrix A2{ nullptr, 0, 'T' };
            multiplyMatrices(A, A, A2);
            if (areMatricesEqual(A2, C)) {
                isASquared = true;
            }
            freeMatrix(A2);
        }

        if (B.data != nullptr && B.size == C.size) {
            Matrix B2{ nullptr, 0, 'T' };
            multiplyMatrices(B, B, B2);
            if (areMatricesEqual(B2, C)) {
                isBSquared = true;
            }
            freeMatrix(B2);
        }

        if (isASquared && isBSquared) {
            cout << "Результат: ДА, матрица C является результатом возведения в квадрат "
                 << "матрицы A (C = A^2) и матрицы B (C = B^2).\n";
        }
        else if (isASquared) {
            cout << "Результат: ДА, матрица C является результатом возведения матрицы A "
                 << "в квадрат (C = A^2).\n";
        }
        else if (isBSquared) {
            cout << "Результат: ДА, матрица C является результатом возведения матрицы B "
                 << "в квадрат (C = B^2).\n";
        }
        else {
            cout << "Результат: НЕТ, матрица C не является результатом возведения "
                 << "в квадрат матрицы A или B.\n";
        }
    }

    // ===================== ПЕЧАТЬ МАТРИЦЫ НА ЭКРАН =====================

    void printMatrix(const Matrix& m) {
        if (m.data == nullptr || m.size <= 0) {
            cout << "Матрица " << m.name << " не задана.\n";
            return;
        }
        cout << "Матрица " << m.name << " (" << m.size << "x" << m.size << "):\n";
        for (int i = 0; i < m.size; ++i) {
            for (int j = 0; j < m.size; ++j) {
                cout << m.data[i][j] << (j + 1 < m.size ? " " : "");
            }
            cout << '\n';
        }
    }

    // ===================== ПУНКТЫ МЕНЮ =====================

    void menuInputMatrix(const string& filename, char name) {
        cout << "\n--- Ввод матрицы " << name << " с клавиатуры и сохранение в '"
             << filename << "' ---\n";
        inputMatrixToFile(filename, name);
    }

    void menuLoadMatrix(Matrix& m, const string& filename, char name) {
        cout << "\n--- Загрузка матрицы " << name << " из файла '" << filename << "' ---\n";
        if (loadMatrixFromFile(m, filename)) {
            m.name = name;
            cout << "Матрица " << name << " успешно загружена (размер "
                 << m.size << "x" << m.size << ").\n";
        }
    }

    void menuPrintMatrix(const Matrix& m, char name) {
        cout << "\n--- Вывод матрицы " << name << " ---\n";
        printMatrix(m);
    }

    void menuMultiply(const Matrix& m1, const Matrix& m2) {
        cout << "\n--- Умножение матриц " << m1.name << " и " << m2.name << " ---\n";
        Matrix result{ nullptr, 0, 'R' };
        multiplyMatrices(m1, m2, result);
        if (result.data != nullptr) {
            printMatrix(result);
        }
        freeMatrix(result);
    }

    void menuCheckTask(const Matrix& A, const Matrix& B, const Matrix& C) {
        cout << "\n--- Проверка условия C = A^2 или C = B^2 ---\n";
        checkTaskVariant17(A, B, C);
    }

    // ===================== ПОДМЕНЮ РАБОТЫ С МАТРИЦЕЙ =====================

    void submenuMatrix(Matrix& m, const string& filename, char name) {
        while (true) {
            cout << "\n===== Подменю матрицы " << name << " =====\n";
            cout << "1. Ввести матрицу " << name << " с клавиатуры и сохранить в файл\n";
            cout << "2. Загрузить матрицу " << name << " из файла\n";
            cout << "3. Вывести матрицу " << name << " на экран\n";
            cout << "0. Назад в главное меню\n";

            int choice = readMenuChoice(0, 3);
            switch (choice) {
                case 1:
                    menuInputMatrix(filename, name);
                    break;
                case 2:
                    menuLoadMatrix(m, filename, name);
                    break;
                case 3:
                    menuPrintMatrix(m, name);
                    break;
                case 0:
                    return;
            }
        }
    }

    // ===================== ГЛАВНОЕ МЕНЮ =====================

    void mainMenu() {
        Matrix A{ nullptr, 0, 'A' };
        Matrix B{ nullptr, 0, 'B' };
        Matrix C{ nullptr, 0, 'C' };

        string filenameA = "A.txt";
        string filenameB = "B.txt";
        string filenameC = "C.txt";

        while (true) {
            cout << "\n================ ГЛАВНОЕ МЕНЮ ================\n";
            cout << "1. Работа с матрицей A (файл " << filenameA << ")\n";
            cout << "2. Работа с матрицей B (файл " << filenameB << ")\n";
            cout << "3. Работа с матрицей C (файл " << filenameC << ")\n";
            cout << "4. Умножить матрицы (A*A, B*B, A*B)\n";
            cout << "5. Проверить условие C = A^2 или C = B^2 \n";
            cout << "6. Вывести все матрицы на экран\n";
            cout << "0. Выход\n";

            int choice = readMenuChoice(0, 6);
            switch (choice) {
                case 1:
                    submenuMatrix(A, filenameA, 'A');
                    break;
                case 2:
                    submenuMatrix(B, filenameB, 'B');
                    break;
                case 3:
                    submenuMatrix(C, filenameC, 'C');
                    break;
                case 4: {
                    cout << "\n===== Подменю умножения =====\n";
                    cout << "1. A * A\n";
                    cout << "2. B * B\n";
                    cout << "3. A * B\n";
                    cout << "0. Назад\n";
                    int mc = readMenuChoice(0, 3);
                    if (mc == 1) menuMultiply(A, A);
                    else if (mc == 2) menuMultiply(B, B);
                    else if (mc == 3) menuMultiply(A, B);
                    break;
                }
                case 5:
                    menuCheckTask(A, B, C);
                    break;
                case 6:
                    cout << "\n===== Все матрицы =====\n";
                    printMatrix(A);
                    printMatrix(B);
                    printMatrix(C);
                    break;
                case 0:
                    cout << "Выход из программы.\n";
                    freeMatrix(A);
                    freeMatrix(B);
                    freeMatrix(C);
                    return;
            }
        }
    }

} // namespace

int main() {
    setlocale(LC_ALL, "Russian");
    mainMenu();
    return 0;
}
