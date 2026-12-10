#include <iostream> // cin, cout
#include <sstream>  // istringstream - розбір введеного рядка
#include <string>   // string, getline
#include <cstdlib>  // exit

using namespace std;

const int N = 50; // максимальний розмір масиву

// Функції введення чисел з перевіркою
int ReadInt(string prompt, int minValue, int maxValue);
double ReadReal(string prompt);

// Функції роботи з масивом (з параметрами)
void InputArray(double arr[N], int &n);                     // введення
void OutputArray(const double arr[N], int n, string title); // виведення
void FormGeom(double arr[N], int n, double a, double d);    // прогресія
void ShiftRight(double arr[N], int n);                      // зсув вправо

// Процедури завдань (функції без параметрів)
void task1(); // Array4 - масив з членів геометричної прогресії
void task2(); // Array83 - циклічний зсув масиву вправо на 1 позицію

int main()
{
    int menu; // номер завдання

    do // цикл з післяумовою: меню показується хоча б один раз
    {
        cout << "\n1 - Array4, 2 - Array83, 0 - Exit\n";
        menu = ReadInt("Task: ", 0, 2);

        switch (menu)
        {
        case 1: task1(); break; // завдання 1
        case 2: task2(); break; // завдання 2
        case 0: cout << "Exit ..." << endl; break; // вихід
        }
    } while (menu != 0); // повторюємо, поки не введено 0

    return 0;
}

// Введення цілого числа від minValue до maxValue.
// Поки введення неправильне - просимо ввести ще раз.
int ReadInt(string prompt, int minValue, int maxValue)
{
    string line;
    int value;
    char extra;

    while (true)
    {
        cout << prompt;
        if (!getline(cin, line)) // введення закінчилось (кінець файлу)
        {
            cout << "\nInput ended." << endl;
            exit(0);
        }

        istringstream input(line);
        // є число, після нього нічого зайвого, і воно в межах
        if ((input >> value) && !(input >> extra) &&
            value >= minValue && value <= maxValue)
            return value;

        cout << "Invalid integer. Enter from " << minValue
             << " to " << maxValue << "." << endl;
    }
}

// Введення одного дійсного числа
double ReadReal(string prompt)
{
    string line;
    double value;
    char extra;

    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
        {
            cout << "\nInput ended." << endl;
            exit(0);
        }

        istringstream input(line);
        // є число і після нього нічого зайвого
        if ((input >> value) && !(input >> extra))
            return value;

        cout << "Invalid real number." << endl;
    }
}

// Введення розміру n (від 2 до N) і n елементів масиву
void InputArray(double arr[N], int &n)
{
    n = ReadInt("N (2..50): ", 2, N);
    for (int i = 0; i < n; i++)
    {
        // номер елемента для користувача починається з 1
        arr[i] = ReadReal("A" + to_string(i + 1) + " = ");
    }
}

// Виведення масиву в рядок у порядку зростання індексів
void OutputArray(const double arr[N], int n, string title)
{
    cout << title;
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Формування n перших членів геометричної прогресії:
// A, A*D, A*D^2, ... (кожен наступний = попередній * D)
void FormGeom(double arr[N], int n, double a, double d)
{
    arr[0] = a; // перший член
    for (int i = 1; i < n; i++)
    {
        arr[i] = arr[i - 1] * d;
    }
}

// Циклічний зсув вправо на одну позицію без допоміжного масиву:
// A1 -> A2, A2 -> A3, ..., AN -> A1
void ShiftRight(double arr[N], int n)
{
    double last = arr[n - 1]; // запам'ятовуємо останній елемент
    for (int i = n - 1; i > 0; i--) // йдемо з кінця, щоб нічого не затерти
    {
        arr[i] = arr[i - 1];
    }
    arr[0] = last; // останній елемент стає першим
}

// Завдання 1 (Array4). Дано ціле число N (> 1), а також перший член A
// і знаменник D геометричної прогресії. Сформувати і вивести масив
// розміру N, що містить N перших членів даної прогресії.
void task1()
{
    double arr[N]; // масив
    int n;         // кількість елементів
    double a, d;   // перший член і знаменник

    n = ReadInt("N (2..50): ", 2, N);
    a = ReadReal("A = ");
    d = ReadReal("D = ");

    FormGeom(arr, n, a, d);              // формування масиву
    OutputArray(arr, n, "Array: ");      // виведення масиву
}

// Завдання 2 (Array83). Дан масив розміру N. Здійснити циклічний зсув
// елементів масиву вправо на одну позицію.
void task2()
{
    double arr[N]; // масив
    int n;         // кількість елементів

    InputArray(arr, n);                     // введення масиву
    OutputArray(arr, n, "Source array: ");  // заданий масив
    ShiftRight(arr, n);                     // перетворення
    OutputArray(arr, n, "Result array: ");  // змінений масив
}
