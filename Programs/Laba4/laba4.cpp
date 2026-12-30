#define NOMINMAX
#include <windows.h>
#include <cmath>
#include <memory>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <limits>
using namespace std;

// Читаем целую строку, чтобы после числа в потоке не оставался перевод строки
void myCinStr(string& value, string comment)
{
    while(true)
    {
        cout << comment;
        if(!getline(cin, value)){
            throw runtime_error("Ввод завершён.");
        }
        if(value.find_first_not_of(" \t") != string::npos){
            // Проверили, что в строке есть хоть что-то кроме табуляции и пробелов
            return;
        }
        cout << "Пустая строка. Попробуйте ещё раз." << endl;
    }
}

void myCin(auto& value, string comment)
{
    string line;
    char extra;

    while(true)
    {
        myCinStr(line, comment);
        istringstream input(line);
        // Проверяем, что после значения нет лишних символов, например 12abc
        if((input >> value) && !(input >> extra)){
            return;
        }
        cout << "Ошибка ввода. Попробуйте ещё раз." << endl;
    }
}

int number(string comment, int from, int to)
{
    int value;
    while(true)
    {
        myCin(value, comment);
        if(value >= from && value <= to){
            return value;
        }
        cout << "Введите число от " << from << " до " << to << "." << endl;
    }
}

// Задача 1

void task1()
{
    int grades[15], count[4] = {0};
    int sum = 0, maxCount = 0, maxGrade = 0;

    cout << "Анализатор успеваемости группы" << endl << "Оценки группы: ";
    for(int i = 0; i < 15; ++i)
    {
        grades[i] = rand() % 4 + 2;
        cout << grades[i] << ' ';
        sum += grades[i];
        ++count[grades[i] - 2]; // Сохраняем кол-во в ячейку оценка - 2
    }

    cout << endl << "Средний балл: " << round(sum * 100.0 / 15) / 100 << endl;
    cout << "Неуспевающих: " << count[0] << endl; // В индексе оценка - 2, получаем 2-2=0 и тд
    cout << "Отличников: " << round(count[3] * 10000.0 / 15) / 100 << "%" << endl;

    for(int i = 3; i >= 0; --i)
    {
        cout << "Оценка " << i + 2 << " встречается " << count[i] << " раз." << endl;
        if(count[i] > maxCount){
            maxCount = count[i];
            maxGrade = i + 2;
        }
    }

    cout << "Самая частая оценка: " << maxGrade << ' ' << endl;
}

// Задача 2

void swapValues(double* a, double* b)
{
    double temp = *a;
    *a = *b;
    *b = temp;
}

void findMinMax(const double* a, const double* b, double* minimum, double* maximum)
{
    *minimum = *a;
    *maximum = *b;
    if(*minimum > *maximum){
        swapValues(minimum, maximum);
    }
}

bool calculate(const double* a, const double* b, char sign, double* result)
{
    switch(sign)
    {
        case '+': *result = *a + *b; break;
        case '-': *result = *a - *b; break;
        case '*': *result = *a * *b; break;
        case '/':
            if(*b == 0){
                cout << "Делить на ноль нельзя." << endl;
                return false;
            }
            *result = *a / *b;
            break;
        default:
            cout << "Неизвестный знак операции." << endl;
            return false;
    }
    return true;
}

void task2()
{
    const int historySize = 5;
    static string history[historySize];
    static int count = 0;
    double a, b, result, min, max;
    char sign;

    cout << "Умный калькулятор с историей операций\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Выполнить вычисление\n"
        "2. История\n"
        "3. Обменять значения\n"
        "4. Найти минимум и максимум\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 4);

        if(function == 1 || function == 3 || function == 4){
            myCin(a, "Введите первое число: ");
            myCin(b, "Введите второе число: ");
        }

        switch(function)
        {
            case 0:
                return;
            case 1:
            {
                myCin(sign, "Введите операцию (+, -, *, /): ");
                while(!calculate(&a, &b, sign, &result))
                {
                    if(sign == '/'){
                        myCin(b, "Введите второе число ещё раз: ");
                    }
                    else{
                        myCin(sign, "Введите операцию (+, -, *, /): ");
                    }
                }

                // Здесь записали всю операцию в line
                ostringstream line;
                line << a << ' ' << sign << ' ' << b << " = " << result;
                cout << line.str() << endl;
                if(count == historySize){
                    // Если память заполнилась - освобождаем последнее место, сдвинув записи влево
                    for(int i = 1; i < historySize; ++i)
                    {
                        history[i - 1] = history[i];
                    }
                    --count;
                }
                history[count] = line.str();
                ++count;
                break;
            }
            case 2:
                if(count == 0){
                    cout << "История пуста." << endl;
                }
                for(const string* p = history; p < history + count; ++p)
                {
                    cout << *p << endl;
                }
                break;
            case 3:
                swapValues(&a, &b);
                cout << "После обмена: " << a << " " << b << endl;
                break;
            case 4:
                findMinMax(&a, &b, &min, &max);
                cout << "Минимум: " << min << ", максимум: " << max << endl;
                break;
        }
    }
}

// Задача 3

// К пребольшому сожалению, так как у меня все работает на UTF-8 и она с русским языком делает финт ушами и делит русский символ на два байта
// (а соответственно и два элемента с-строке), то нужно проверить - возможно в данный момент мы смотрим на вторую часть русской буквы
// когда нам нужен адрес след символа
const char* nextChar(const char* p)
{
    ++p;
    // Вторая часть русского символа (и только она) всегда находится в диапазоне от 128 до 192
    while((unsigned char)*p >= 128 && (unsigned char)*p < 192)
    {
        ++p;
    }

    return p;
}

void copyPart(const char* first, const char* end, char* result)
{
    while(first < end)
    {
        *result = *first;
        ++result;
        ++first;
    }
    *result = '\0';
}

// Одинаковые номера в двух алфавитах = одна буква
int letterNumber(const char* p)
{
    const char* lower = "abcdefghijklmnopqrstuvwxyzабвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    const char* upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    int index = 0;
    // Проверяем, если буква из англ алфавита ИЛИ если это ру, что след байты тоже равны
    while(*lower != '\0')
    {
        // Проверяем, если буква из англ алфавита
        if(index < 26){
            if(*p == *lower || *p == *upper){
                return index;
            }
        }
        else{
            // Тк не англ, значит русский -> проверяем обе части символа на равенство
            if((p[0] == lower[0] && p[1] == lower[1]) ||
               (p[0] == upper[0] && p[1] == upper[1])){
                return index;
            }
        }

        lower = nextChar(lower);
        upper = nextChar(upper);
        ++index;
    }

    return -1;
}

bool cleanText(char* text)
{
    bool hasLetter = false;
    char* out = text;
    const char* p = text;

    while(*p != '\0')
    {
        const char* end = nextChar(p);
        // Проверяем, что символ это пробел или буква
        if(*p == ' ' || letterNumber(p) >= 0){
            if(*p != ' '){
                hasLetter = true;
            }
            // Копируем все байты буквы, сохраняя регистр
            while(p < end)
            {
                *out = *p;
                ++out;
                ++p;
            }
        }
        p = end;
    }
    *out = '\0';
    return hasLetter;
}

void readText(char* text, string comment)
{
    while(true)
    {
        cout << comment;
        if(!cin.getline(text, 256)){
            if(cin.eof() || cin.bad()){
                throw runtime_error("Ввод завершён.");
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Строка слишком длинная. Попробуйте ещё раз." << endl;
            continue;
        }
        if(cleanText(text)){
            return;
        }
        cout << "Введите хотя бы одну русскую или английскую букву." << endl;
    }
}

bool sameChar(const char* a, const char* b)
{
    // Пробелы пропускаем в collectChars(), поэтому здесь остаются только буквы
    return letterNumber(a) == letterNumber(b);
}

// Сохраняем адреса букв в массив
int collectChars(const char* text, const char* chars[])
{
    int count = 0;
    for(const char* p = text; *p != '\0'; p = nextChar(p))
    {
        if(*p != ' '){
            chars[count] = p;
            ++count;
        }
    }
    return count;
}

bool isPalindrome(const char* text)
{
    const char* chars[256];
    int count = collectChars(text, chars);
    for(int i = 0; i < count / 2; ++i)
    {
        if(!sameChar(chars[i], chars[count - 1 - i])){
            return false;
        }
    }
    return true;
}

bool areAnagrams(const char* first, const char* second)
{
    const char* a[256];
    const char* b[256];
    bool used[256] = {false};
    int count = collectChars(first, a);
    if(count != collectChars(second, b)){
        return false;
    }

    for(int i = 0; i < count; ++i)
    {
        bool found = false;
        // Двигаемся дальше по строке, если еще не вышли за ее пределы и текущая буква не равна сравниваемой или уже использовалась во второй строке
        for(int j = 0; j < count; ++j)
        {
            if(!used[j] && sameChar(a[i], b[j])){
                used[j] = true;
                found = true;
                break;
            }
        }

        if(!found){
            return false;
        }
    }

    return true;
}

void reverseText(const char* text, char* result)
{
    char* out = result;
    const char* end = text;
    // Ищем адрес конечного символа, чтобы переносить начиная от него
    while(*end != '\0')
    {
        ++end;
    }

    while(end > text)
    {
        const char* start = end - 1;
        // Если это вторая часть русской буквы -> передвигаемся на один байт назад, чтобы перенести его полностью
        while(start > text && (unsigned char)*start >= 128 && (unsigned char)*start < 192)
        {
            --start;
        }
        copyPart(start, end, out);
        out += end - start; // Переместились на след позицию для записи
        end = start;
    }
    *out = '\0';
}

int analyzeWords(const char* text, char* longest)
{
    int count = 0, max = 0;
    const char* p = text;
    while(*p != '\0')
    {
        if(*p == ' ' || *p == '\t'){
            ++p;
            continue;
        }
        const char* start = p;
        int length = 0;
        while(*p != '\0' && *p != ' ' && *p != '\t')
        {
            ++length;
            p = nextChar(p);
        }
        ++count;
        if(length > max){
            max = length;
            copyPart(start, p, longest);
        }
    }
    return count;
}

void task3()
{
    char first[256], second[256], reversed[256], longest[256] = "";

    cout << "Детектор палиндромов и анаграмм" << endl;
    readText(first, "Введите первую строку: ");
    readText(second, "Введите вторую строку: ");

    cout << "Первая строка — палиндром: ";
    if(isPalindrome(first)){
        cout << "да" << endl;
    }
    else{
        cout << "нет" << endl;
    }

    cout << "Строки являются анаграммами: ";
    if(areAnagrams(first, second)){
        cout << "да" << endl;
    }
    else{
        cout << "нет" << endl;
    }

    reverseText(first, reversed);
    cout << "Первая строка в обратном порядке: " << reversed << endl;

    int count = analyzeWords(first, longest);
    cout << "Количество слов: " << count << endl;
    cout << "Самое длинное слово: " << longest << endl;
    cout << "Очищенная строка: " << first << endl;
}

// Задача 4

int** createMatrix(int rows, int cols, bool fillRandom)
{
    int** matrix = new int*[rows](); // Создали динамический массив указателей
    try
    {
        // Записываем адрес динамическаого массива строки
        for(int i = 0; i < rows; ++i)
        {
            matrix[i] = new int[cols];
            if(fillRandom){
                for(int j = 0; j < cols; ++j)
                {
                    matrix[i][j] = rand() % 100;
                }
            }
        }
    }
    catch(const bad_alloc&) // new сообщает об ошибке через bad_alloc
    {
        // Если не удалось выделить очередную строку, освобождаем уже созданные
        for(int i = 0; i < rows; ++i)
        {
            delete[] matrix[i];
        }
        delete[] matrix;
        throw;
    }
    return matrix;
}

void deleteMatrix(int** matrix, int rows)
{
    for(int i = 0; i < rows; ++i)
    {
        delete[] matrix[i];
    }
    delete[] matrix;
}

void printMatrix(int** matrix, int rows, int cols)
{
    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            cout.width(4); // Это для красоты просто
            cout << matrix[i][j];
        }
        cout << endl;
    }
}

void task4()
{
    cout << "Транспонирование матрицы произвольного размера" << endl;

    int rows = number("Количество строк: ", 1, 1000000);
    int cols = number("Количество столбцов: ", 1, 1000000 / rows);

    int** matrix = createMatrix(rows, cols, true);
    int** transposed;
    try
    {
        transposed = createMatrix(cols, rows, false);
    }
    catch(const bad_alloc&)
    {
        deleteMatrix(matrix, rows);
        throw;
    }

    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            // Строка исходной матрицы становится столбцом новой
            transposed[j][i] = matrix[i][j];
        }
    }

    cout << "Исходная матрица:" << endl;
    printMatrix(matrix, rows, cols);
    cout << "Транспонированная матрица:" << endl;
    printMatrix(transposed, cols, rows);

    for(int i = 0; i < rows; ++i)
    {
        int sum = 0;
        for(int j = 0; j < cols; ++j)
        {
            sum += matrix[i][j];
        }
        cout << "Сумма строки " << i + 1 << ": " << sum << endl;
    }
    for(int j = 0; j < cols; ++j)
    {
        int sum = 0;
        for(int i = 0; i < rows; ++i)
        {
            sum += matrix[i][j];
        }
        cout << "Сумма столбца " << j + 1 << ": " << sum << endl;
    }

    deleteMatrix(matrix, rows);
    deleteMatrix(transposed, cols);
}

// Задача 5

struct Book
{
    // unique_ptr (умный указатель) после завершения функции автоматически освободит свою память и память объекта, на который указывал
    // (также далее будем передавать владение через move)
    unique_ptr<char[]> title, author;
    int year = 0;
};

unique_ptr<char[]> readField(string comment)
{
    string text;
    myCinStr(text, comment);
    // Выделяем память под с-строку
    // text.length() + 1 тк для с-строки нужен завершающий символ '\0'
    unique_ptr<char[]> field(new char[text.length() + 1]);

    for(int i = 0; i < text.length(); ++i)
    {
        field[i] = text[i];
    }

    field[text.length()] = '\0';
    return field;
}

void printBook(const Book& book, int index)
{
    // .get() возвращает обычный указатель на данные, которыми владеет умный указатель
    cout << index + 1 << ". " << book.title.get() << ", " << book.author.get() << ", " << book.year << endl;
}

void task5()
{
    static unique_ptr<Book[]> books;
    static int count = 0;

    cout << "Система управления библиотекой книг\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Добавить книгу\n"
        "2. Показать книги\n"
        "3. Поиск по названию\n"
        "4. Все книги автора\n"
        "5. Удалить книгу\n"
        "6. Сортировать по году\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 6);
        if(count == 0 && function > 1){
            cout << "Библиотека пуста." << endl;
            continue;
        }

        // move передаёт владение, поэтому одну строку не удалят дважды
        switch(function)
        {
            case 0:
                return;
            case 1:
            {
                unique_ptr<Book[]> next(new Book[count + 1]);
                next[count].title = readField("Название: ");
                next[count].author = readField("Автор: ");
                next[count].year = number("Год издания: ", 1, 9999);
                for(int i = 0; i < count; ++i)
                {
                    next[i] = move(books[i]);
                }
                books = move(next);
                ++count;
                cout << "Книга добавлена." << endl;
                continue;
            }
            case 2:
                break;
            case 3:
            {
                string query;
                bool found = false;
                myCinStr(query, "Название: ");

                for(int i = 0; i < count; ++i)
                {
                    if(query == books[i].title.get()){
                        printBook(books[i], i);
                        found = true;
                    }
                }
                if(!found){
                    cout << "Книги не найдены." << endl;
                }
                continue;
            }
            case 4:
            {
                string query;
                bool found = false;
                myCinStr(query, "Автор: ");

                for(int i = 0; i < count; ++i)
                {
                    if(query == books[i].author.get()){
                        printBook(books[i], i);
                        found = true;
                    }
                }
                if(!found){
                    cout << "Книги не найдены." << endl;
                }
                continue;
            }
            case 5:
            {
                for(int i = 0; i < count; ++i)
                {
                    printBook(books[i], i);
                }
                int index = number("Номер книги: ", 1, count) - 1;
                for(int i = index; i < count - 1; ++i)
                {
                    books[i] = move(books[i + 1]);
                }
                --count;
                books[count] = Book{}; // Очищаем books[count] тк год останется
                cout << "Книга удалена." << endl;
                break;
            }
            case 6:
                for(int i = 0; i < count - 1; ++i)
                {
                    for(int j = 0; j < count - i - 1; ++j)
                    {
                        if(books[j].year > books[j + 1].year){
                            Book temp = move(books[j]);
                            books[j] = move(books[j + 1]);
                            books[j + 1] = move(temp);
                        }
                    }
                }
                break;
        }
        for(int i = 0; i < count; ++i)
        {
            printBook(books[i], i);
        }
    }
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand(time(0));

    try
    {
        while(true)
        {
            cout << "=== ЛАБОРАТОРНАЯ РАБОТА 4 ===\n"
            "Задача 1. Анализатор успеваемости группы\n"
            "Задача 2. Умный калькулятор с историей операций\n"
            "Задача 3. Детектор палиндромов и анаграмм\n"
            "Задача 4. Транспонирование матрицы произвольного размера\n"
            "Задача 5. Система управления библиотекой книг\n"
            "0. Выход\n";

            int task = number("Выберите задачу: ", 0, 5);
            if(task == 0){
                break;
            }

            int smallTask;
            do
            {
                switch(task)
                {
                    case 1:
                        task1();
                        break;
                    case 2:
                        task2();
                        break;
                    case 3:
                        task3();
                        break;
                    case 4:
                        task4();
                        break;
                    case 5:
                        task5();
                        break;
                }

                cout << "Задача завершена.\n"
                "1. Выполнить задачу ещё раз\n"
                "2. Вернуться в главное меню\n";

                smallTask = number("Выберите действие: ", 1, 2);
            }while(smallTask == 1);
        }
    }
    catch(const bad_alloc&)
    {
        cout << "Недостаточно памяти." << endl;
        return 1;
    }
    catch(const exception& error)
    {
        cout << error.what() << endl;
        return 1;
    }

    return 0;
}
