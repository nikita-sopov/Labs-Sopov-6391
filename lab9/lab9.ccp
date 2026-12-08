#include <iostream>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// Структура STUDENT
struct STUDENT {
    string fio;           // ФИО
    int group;            // номер группы
    int marks[5];         // успеваемость (5 оценок)
};

// Средний балл студента
double averageMark(const STUDENT& s) {
    int sum = 0;
    for (int i = 0; i < 5; ++i) sum += s.marks[i];
    return sum / 5.0;
}

// Проверка, является ли студент двоечником (есть хотя бы одна двойка)
bool isFailing(const STUDENT& s) {
    for (int i = 0; i < 5; ++i)
        if (s.marks[i] == 2) return true;
    return false;
}

// Статистика по группе
struct GroupStat {
    int group;
    int studentsCount;
    int failingCount;
};

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of students.\n";
        return 1;
    }

    // Динамический массив студентов
    STUDENT* students = new STUDENT[n];

    // а) Ввод данных
    for (int i = 0; i < n; ++i) {
        cout << "\nStudent #" << i + 1 << ":\n";
        cout << "  Full name: ";
        getline(cin >> ws, students[i].fio); // ws очищает пробелы и переносы строк перед вводом
        cout << "  Group number: ";
        cin >> students[i].group;
        cout << "  Enter 5 marks: ";
        for (int j = 0; j < 5; ++j) cin >> students[i].marks[j];
    }

    // б) Сортировка по возрастанию номера группы
    sort(students, students + n,
         [](const STUDENT& a, const STUDENT& b) {
             return a.group < b.group;
         });

    cout << "\n=== Students with average mark > 4.0 ===\n";
    // в) Вывод ФИО и номеров групп студентов со средним баллом больше 4,0
    bool found = false;
    for (int i = 0; i < n; ++i) {
        double avg = averageMark(students[i]);
        if (avg > 4.0) {
            cout << "Name: " << students[i].fio
                 << ", group: " << students[i].group
                 << " (average: " << fixed << setprecision(2)
                 << avg << ")\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No students with average mark greater than 4.0.\n";
    }

    // г) Таблица: группа, количество студентов, количество двоечников
    GroupStat* stats = new GroupStat[n];
    int statIndex = 0;

    for (int i = 0; i < n; ++i) {
        if (i == 0 || students[i].group != students[i - 1].group) { //защита от ошибки
            // Новая группа
            stats[statIndex].group = students[i].group;
            stats[statIndex].studentsCount = 1;
            stats[statIndex].failingCount = isFailing(students[i]) ? 1 : 0;//false - 0
            ++statIndex;//след ячейка
        } else {
            // Продолжение текущей группы если она не меняется
            stats[statIndex - 1].studentsCount++;
            if (isFailing(students[i])) {
                stats[statIndex - 1].failingCount++;
            }
        }
    }

    // Сортировка по убыванию количества двоечников
    sort(stats, stats + statIndex,
         [](const GroupStat& a, const GroupStat& b) {
             return a.failingCount > b.failingCount;
         });

    cout << "\n=== Summary table by groups ===\n";
    cout << left
         << setw(15) << "Group number"
         << setw(20) << "Students count"
         << setw(25) << "Failing students" << "\n";
    cout << string(60, '-') << "\n";
    for (int i = 0; i < statIndex; ++i) {
        cout << setw(15) << stats[i].group
             << setw(20) << stats[i].studentsCount
             << setw(25) << stats[i].failingCount << "\n";
    }

    // Освобождение памяти
    delete[] students;
    delete[] stats;

    return 0;
}
