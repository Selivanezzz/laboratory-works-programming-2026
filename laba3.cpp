#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <cctype>
using namespace std;

// Проверка ввода

void myCin(auto& value, string comment)
{
    cout << comment;

    while (!(cin >> value))
    {
        cout << "Ошибка ввода. Повторите попытку." << endl << comment;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void myCinStr(string& value, string comment)
{
    cout << comment;
    getline(cin, value);
}

// Задача 1
bool isLucky(int number)
{
    if((number % 10 + number % 100 / 10 + number % 1000 / 100) == (number % 10000 / 1000 + number % 100000 / 10000 + number / 100000)){
        return true;
    }
    else{
        return false;
    }
}

int countLuckyInRange(int from, int to)
{
    int count = 0;

    for(int i = from; i <= to; ++i)
    {
        if(isLucky(i)){
            ++count;
        }
    }

    return count;
}

void printFirstNLucky(int n)
{
    int count = 0;

    for(int i = 0; i <= 999999; ++i)
    {
        if((isLucky(i)) && (count <= n)){
            cout << setfill('0') << setw(6) << i << setfill(' ') << endl;
            ++count;
        }
        if(count == n){
            break;
        }
    }
}

void task1()
{
    int function, ticket, from, to, n;

    cout << "Счастливые билеты.\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Проверить счастливый ли билет\n"
        "2. Кол-во счастливых билетов в диапазоне\n"
        "3. Вывести первые n счастливых билетов\n"
        "0. Закончить\n";

        myCin(function, "Выберите действие: ");

        switch(function)
        {
            case 0:
                return;
            case 1:
                while(true)
                {
                    myCin(ticket, "Введите номер билета: ");
                    if((ticket <= 999999) && (ticket >= 000000)){
                        break;
                    }
                    else{
                        cout << "Принимаются номера билетов от 000000 до 999999. Попробуйте ещё раз." << endl;
                    }
                }
                if(isLucky(ticket)){
                    cout << "Счастливый билет!" << endl;
                }
                else{
                    cout << "Не счастливый билет." << endl;
                }
                break;
            case 2:
                myCin(from, "Введите начало диапазона: ");
                myCin(to, "Введите конец диапазона: ");
                if(from < 0){
                    from = 0;
                }
                if(to > 999999){
                    to = 999999;
                }
                cout << "В указанном диапазоне " << countLuckyInRange(from, to) << " счастливых билетов." << endl;
                break;
            case 3:
                myCin(n, "Введите кол-во счастливых билетов: ");
                if(n > 55252){
                    n = 55252;
                    printFirstNLucky(n);
                }
                else if(n > 0){
                    printFirstNLucky(n);
                }
                else if(n <= 0){
                    cout << "Невозможно вывести ни один билет." << endl;
                }
                break;
            default:
                cout << "Такого действия нет. Попробуйте ещё раз." << endl;
        }
    }
}

// Задача 2

void drawFirTree(int height, char needle, char trunk)
{
    int widthLine, width = height * 2 - 1;

    for(int i = 1; i <= height; ++i)
    {
        string line = "";
        widthLine = i * 2 - 1;

        for(int j = 1; j <= widthLine; ++j)
        {
            line += needle;
        }

        cout.width((width - widthLine) / 2 + widthLine);
        cout << line;
        cout.width((width - widthLine) / 2);
        cout << '\n';
    }
    cout.width(width / 2 + 1);
    cout << trunk << endl;
    cout.width(width / 2 + 1);
    cout << trunk << endl;
}

void drawDiamond(int size, char symbol)
{
    int widthLine, width = size * 2 - 1;

    for(int i = 1; i <= size; ++i)
    {
        string line = "";
        widthLine = i * 2 - 1;

        for(int j = 1; j <= widthLine; ++j)
        {
            line += symbol;
        }

        cout.width((width - widthLine) / 2 + widthLine);
        cout << line;
        cout.width((width - widthLine) / 2);
        cout << '\n';
    }

    for(int i = (size - 1); i >= 1; --i)
    {
        string line = "";
        widthLine = i * 2 - 1;

        for(int j = 1; j <= widthLine; ++j)
        {
            line += symbol;
        }

        cout.width((width - widthLine) / 2 + widthLine);
        cout << line;
        cout.width((width - widthLine) / 2);
        cout << '\n';
    }
}

void task2()
{
    int function, height, size;
    char needle, trunk, symbol;

    cout << "Ёлочка из символов.\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Нарисовать ёлку заданной высоты\n"
        "2. Нарисовать ромб\n"
        "0. Закончить\n";

        myCin(function, "Выберите действие: ");

        switch(function)
        {
            case 0:
                return;
            case 1:
                myCin(height, "Введите высоту ёлки: ");
                myCin(needle, "Введите символ для иголок: ");
                myCin(trunk, "Введите символ для ствола: ");
                drawFirTree(height, needle, trunk);
                break;
            case 2:
                myCin(size, "Введите размер ромба: ");
                myCin(symbol, "Введите символ: ");
                drawDiamond(size, symbol);
                break;
            default:
                cout << "Такого действия нет. Попробуйте ещё раз." << endl;
        }
    }
}

// Задача 3

void fillRandom(int array[], int size)
{
    for(int i = 0; i < size; ++i)
    {
        array[i] = rand() % 100 + 1;
    }
}

void printArray(int array[], int size)
{
    for(int i = 0; i < size; ++i)
    {
        cout << array[i] << ' ';
    }
    cout << endl;
}

void splitEvenOdd(int array[], int size, int arrayEven[], int& countEven, int arrayOdd[], int& countOdd)
{
    countEven = 0;
    countOdd = 0;

    for(int i = 0; i < size; ++i)
    {
        if(array[i] % 2 == 0){
            arrayEven[countEven] = array[i];
            ++countEven;
        }
        else{
            arrayOdd[countOdd] = array[i];
            ++countOdd;
        }
    }
}

int maxEven(int array[], int size)
{
    int max = -1;

    for(int i = 0; i < size; ++i)
    {
        if(array[i] % 2 == 0){
            if(max < array[i]){
                max = array[i];
            }
        }
    }

    return max;
}

int minOdd(int array[], int size)
{
    int min = 150;

    for(int i = 0; i < size; ++i)
    {
        if(array[i] % 2 == 1){
            if(min > array[i]){
                min = array[i];
            }
        }
    }

    if(min == 150){
        min = -1;
    }

    return min;
}

void task3()
{
    const int N = 13;
    int array[N];
    int arrayEven[N] = {0}, arrayOdd[N] = {0};
    int countEven = 0, countOdd = 0;

    cout << "Массив: чётные и нечётные.\n";

    fillRandom(array, N);
    cout << "Исходный массив: ";
    printArray(array, N);

    splitEvenOdd(array, N, arrayEven, countEven, arrayOdd, countOdd);
    cout << "Чётные числа: ";
    printArray(arrayEven, countEven);
    cout << "Нечётные числа: ";
    printArray(arrayOdd, countOdd);

    cout << "Максимальное чётное число: " << maxEven(array, N) << endl;
    cout << "Минимальное нечётное число: " << minOdd(array, N) << endl;
}

// Задача 4

void swapValues(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
}

void rotateLeft(int arr[], int size, int k)
{
    if(size <= 1){
        return;
    }

    k %= size;
    if(k < 0){
        k += size;
    }

    for(int i = 0; i < k; ++i)
    {
        int temp = arr[0];

        for(int j = 0; j < size - 1; ++j)
        {
            arr[j] = arr[j + 1];
        }

        arr[size - 1] = temp;
    }
}

void rotateRight(int arr[], int size, int k)
{
    if(size <= 1){
        return;
    }

    k %= size;
    if(k < 0){
        k += size;
    }

    for(int i = 0; i < k; ++i)
    {
        int temp = arr[size - 1];

        for(int j = size - 1; j > 0; --j)
        {
            arr[j] = arr[j - 1];
        }

        arr[0] = temp;
    }
}

void task4()
{
    int function, first, second, k;
    int array[13] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};

    cout << "Сдвиг массива.\n"
    "Исходный массив: ";
    printArray(array, 13);

    while(true)
    {
        cout << "Действия:\n"
        "1. Поменять местами два элемента массива\n"
        "2. Сдвинуть массив влево на k позиций\n"
        "3. Сдвинуть массив вправо на k позиций\n"
        "0. Закончить\n";

        myCin(function, "Выберите действие: ");

        switch(function)
        {
            case 0:
                return;
            case 1:
                cout << "Номера элементов от 1 до 13" << endl;
                while(true)
                {
                    myCin(first, "Введите номер первого элемента: ");
                    myCin(second, "Введите номер второго элемента: ");
                    if(first >= 1 && first <= 13 && second >= 1 && second <= 13){
                        break;
                    }
                    cout << "Неверные номера элементов. Попробуйте ещё раз." << endl;
                }
                swapValues(array[first - 1], array[second - 1]);
                cout << "После обмена: ";
                printArray(array, 13);
                break;
            case 2:
                myCin(k, "Введите количество позиций для сдвига влево: ");
                rotateLeft(array, 13, k);
                cout << "Сдвиг влево на " << k << ": ";
                printArray(array, 13);
                break;
            case 3:
                myCin(k, "Введите количество позиций для сдвига вправо: ");
                rotateRight(array, 13, k);
                cout << "Сдвиг вправо на " << k << ": ";
                printArray(array, 13);
                break;
            default:
                cout << "Такого действия нет. Попробуйте ещё раз." << endl;
        }
    }
}

// Задача 5

int countChar(const string& s, char c)
{
    int count = 0;

    int size = s.length();
    for(int i = 0; i < size; ++i)
    {
        if(s[i] == c){
            ++count;
        }
    }

    return count;
}

int countWords(const string& s)
{
    int count = 0;

    int size = s.length();
    for(int i = 0; i < size; ++i)
    {
        if(s[i] != ' ' && (i == 0 || s[i - 1] == ' ')){
            ++count;
        }
    }

    return count;
}

string removeChar(const string& s, char c)
{
    string result = "";

    int size = s.length();
    for(int i = 0; i < size; ++i)
    {
        if(s[i] != c){
            result += s[i];
        }
    }

    return result;
}

string replaceChar(const string& s, char from, char to)
{
    string result = s;

    int size = s.length();
    for(int i = 0; i < size; ++i)
    {
        if(s[i] == from){
            result[i] = to;
        }
    }

    return result;
}

string capitalizeWords(const string& s)
{
    string result = s;
    const string lower = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    const string upper = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

    int size = s.length();
    for(int i = 0; i < size; ++i)
    {
        if(s[i] != ' ' && (i == 0 || s[i - 1] == ' ')){
            // Русская буква в UTF-8 занимает 2 байта, поэтому извлекаем 2 байта и получаем одну букву
            size_t position = lower.find(s.substr(i, 2));

            // Тут проверяем вдруг не нашли позицию (сразу большая буква, например)
            if(position != string::npos){
                result.replace(i, 2, upper, position, 2);
            }
            else if(s[i] >= 'a' && s[i] <= 'z'){
                // Для англ букв
                result[i] = toupper(s[i]);
            }
        }
    }

    return result;
}

string longestWord(const string& s)
{
    string word = "", longest = "";
    int length = 0, maxLength = 0;

    int size = s.length();
    for(int i = 0; i <= size; ++i)
    {
        if(i < size && s[i] != ' '){
            word += s[i];

            // К пребольшому сожалению, так как UTF-8 с русским языком делает финт ушами и делит русским символ на два байта
            // (а соответственно и два элемента при проходе с использованием length), то нужно проверить - возможно в данный момент мы проверяем просто вторую часть русской буквы
            // Нужно для корректной работы при вводе строки одновременно с англ и рус символами
            if(s[i] < 128 || s[i] >= 192){
                ++length;
            }
        }
        else{
            if(length > maxLength){
                longest = word;
                maxLength = length;
            }
            word = "";
            length = 0;
        }
    }

    return longest;
}

void task5()
{
    int function;
    string s;
    char c, from, to;

    cout << "Строка: подсчёт и замена." << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    myCinStr(s, "Введите строку: ");

    while(true)
    {
        cout << "Действия:\n"
        "1. Посчитать количество вхождений символа\n"
        "2. Посчитать количество слов в строке\n"
        "3. Удалить все вхождения символа\n"
        "4. Заменить один символ на другой\n"
        "5. Написать каждое слово с большой буквы\n"
        "6. Найти самое длинное слово\n"
        "0. Закончить\n";

        myCin(function, "Выберите действие: ");

        switch(function)
        {
            case 0:
                return;
            case 1:
                myCin(c, "Введите символ: ");
                cout << "Количество вхождений символа: " << countChar(s, c) << endl;
                break;
            case 2:
                cout << "Количество слов: " << countWords(s) << endl;
                break;
            case 3:
                myCin(c, "Введите символ для удаления: ");
                cout << "Строка после удаления: " << removeChar(s, c) << endl;
                break;
            case 4:
                myCin(from, "Введите символ, который нужно заменить: ");
                myCin(to, "Введите новый символ: ");
                cout << "Строка после замены: " << replaceChar(s, from, to) << endl;
                break;
            case 5:
                cout << "Строка с заглавными буквами: " << capitalizeWords(s) << endl;
                break;
            case 6:
                cout << "Самое длинное слово: " << longestWord(s) << endl;
                break;
            default:
                cout << "Такого действия нет. Попробуйте ещё раз." << endl;
        }
    }
}

// Задача 6

int myStrlen(const char* str)
{
    int length = 0;

    // Указатель движется по байтам до конца строки
    while(*str != '\0')
    {
        ++length;
        ++str;
    }

    return length;
}

bool myStreq(const char* a, const char* b)
{
    while(*a != '\0' && *b != '\0')
    {
        if(*a != *b){
            return false;
        }
        ++a;
        ++b;
    }

    // Если одна строка закончилась раньше, строки разные
    return *a == *b;
}

void myStrcpy(char* dest, const char* src)
{
    while(*src != '\0')
    {
        *dest = *src;
        ++dest;
        ++src;
    }
    *dest = '\0';
}

void myStrcat(char* dest, const char* src)
{
    // Начинаем копирование на месте завершающего нуля первой строки
    while(*dest != '\0')
    {
        ++dest;
    }
    myStrcpy(dest, src);
}

int countVowelsCStr(const char* str)
{
    int count = 0;

    while(*str != '\0')
    {
        const char* englishVowels = "aeiouAEIOU";
        while(*englishVowels != '\0')
        {
            if(*str == *englishVowels){
                ++count;
                break;
            }
            ++englishVowels;
        }

        // Для русской гласной сравниваем оба байта
        const char* russianVowels = "аеёиоуыэюяАЕЁИОУЫЭЮЯ";
        while(*russianVowels != '\0')
        {
            if(*str == *russianVowels && *(str + 1) == *(russianVowels + 1)){
                ++count;
                break;
            }
            russianVowels += 2;
        }
        ++str;
    }

    return count;
}

void toUpperCStr(char* str)
{
    while(*str != '\0')
    {
        if(*str >= 'a' && *str <= 'z'){
            *str = *str - 'a' + 'A';
        }
        else{
            const char* lower = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
            const char* upper = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

            while(*lower != '\0')
            {
                if(*str == *lower && *(str + 1) == *(lower + 1)){
                    *str = *upper;
                    *(str + 1) = *(upper + 1);
                    ++str;
                    break;
                }
                lower += 2;
                upper += 2;
            }
        }
        ++str;
    }
}

// Оставляем место для '\0' и повторяем ввод, если строка не поместилась
void readCStr(char* str, int size, string comment)
{
    cout << comment;

    while(!cin.getline(str, size))
    {
        if(cin.eof()){
            return;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Слишком длинная строка. Максимум " << size - 1 << " байт." << endl << comment;
    }
}

void task6()
{
    int function;
    char first[256], second[256], result[511];

    cout << "Строки C-style.\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    readCStr(first, 256, "Введите первую строку: ");
    readCStr(second, 256, "Введите вторую строку: ");

    cout << "Длина " << first << ": " << myStrlen(first) << endl;

    if(myStreq(first, second)){
        cout << "Равны ли " << first << " и " << second << ": да" << endl;
    }
    else{
        cout << "Равны ли " << first << " и " << second << ": нет" << endl;
    }

    myStrcpy(result, first);
    cout << "Копия: " << result << endl;

    myStrcpy(result, first);
    myStrcat(result, second);
    cout << "Конкатенация: " << result << endl;

    cout << "Гласных в " << first << ": " << countVowelsCStr(first) << endl;

    toUpperCStr(first);
    cout << "В верхнем регистре: " << first << endl;
}

// Общие функции для задач 7 и 8

void fillMatrixRandom(int matrix[][10], int rows, int cols)
{
    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            matrix[i][j] = rand() % 10;
        }
    }
}

void printMatrix(int matrix[][10], int rows, int cols)
{
    for(int i = 0; i < rows; ++i)
    {
        printArray(matrix[i], cols);
    }
}

void inputMatrixSize(int& rows, int& cols)
{
    while(true)
    {
        myCin(rows, "Введите количество строк от 1 до 10: ");
        myCin(cols, "Введите количество столбцов от 1 до 10: ");

        if(rows >= 1 && rows <= 10 && cols >= 1 && cols <= 10){
            break;
        }
        cout << "Неверный размер матрицы. Попробуйте ещё раз." << endl;
    }
}

// Задача 7

void findValue(int matrix[][10], int rows, int cols, int value, int& count, int& row, int& col)
{
    count = 0;
    row = -1;
    col = -1;

    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            if(matrix[i][j] == value){
                // Координаты запоминаем только при первом совпадении
                if(count == 0){
                    row = i;
                    col = j;
                }
                ++count;
            }
        }
    }

    cout << "Количество вхождений: " << count << ", координаты первого вхождения: [" << row << ", " << col << "]" << endl;
}

void replaceValue(int matrix[][10], int rows, int cols, int from, int to)
{
    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            if(matrix[i][j] == from){
                matrix[i][j] = to;
            }
        }
    }
}

void task7()
{
    int function;
    int value, count, row, col, from, to;
    int matrix[10][10];
    int rows = 0, cols = 0;

    cout << "Матрица: поиск и замена.\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Заполнить матрицу случайными числами\n"
        "2. Вывести матрицу на экран\n"
        "3. Найти число в матрице\n"
        "4. Заменить одно число на другое\n"
        "0. Закончить\n";

        myCin(function, "Выберите действие: ");

        if(rows == 0 && function >= 2 && function <= 4){
            cout << "Сначала заполните матрицу (действие 1)." << endl;
            continue;
        }

        switch(function)
        {
            case 0:
                return;
            case 1:
                inputMatrixSize(rows, cols);
                fillMatrixRandom(matrix, rows, cols);
                cout << "Матрица заполнена." << endl;
                break;
            case 2:
                printMatrix(matrix, rows, cols);
                break;
            case 3:
                myCin(value, "Введите число для поиска: ");
                findValue(matrix, rows, cols, value, count, row, col);
                cout << "Количество вхождений: " << count << endl;
                if(count > 0){
                    cout << "Первое вхождение в строке " << row + 1 << ", столбце " << col + 1 << endl;
                }
                break;
            case 4:
                myCin(from, "Введите число, которое нужно заменить: ");
                myCin(to, "Введите новое число: ");
                replaceValue(matrix, rows, cols, from, to);
                cout << "Матрица после замены:" << endl;
                printMatrix(matrix, rows, cols);
                break;
            default:
                cout << "Такого действия нет. Попробуйте ещё раз." << endl;
        }
    }
}

// Задача 8

// На главной диагонали i == j, на побочной i + j == cols - 1
int sumMainDiagonal(int matrix[][10], int rows, int cols)
{
    int sum = 0;

    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            if(i == j){
                sum += matrix[i][j];
            }
        }
    }

    return sum;
}

int sumSecondaryDiagonal(int matrix[][10], int rows, int cols)
{
    int sum = 0;

    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            if(i + j == cols - 1){
                sum += matrix[i][j];
            }
        }
    }

    return sum;
}

int sumAboveMain(int matrix[][10], int rows, int cols)
{
    int sum = 0;

    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            if(i < j){
                sum += matrix[i][j];
            }
        }
    }

    return sum;
}

int sumBelowMain(int matrix[][10], int rows, int cols)
{
    int sum = 0;

    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            if(i > j){
                sum += matrix[i][j];
            }
        }
    }

    return sum;
}

void printDiagonals(int matrix[][10], int rows, int cols)
{
    // В прямоугольной матрице останавливаемся у ближайшего края
    cout << "Главная диагональ: ";
    for(int i = 0; i < rows && i < cols; ++i)
    {
        cout << matrix[i][i] << ' ';
    }
    cout << endl;

    cout << "Побочная диагональ: ";
    for(int i = 0; i < rows && i < cols; ++i)
    {
        cout << matrix[i][cols - 1 - i] << ' ';
    }
    cout << endl;
}

void task8()
{
    int matrix[10][10];
    int rows, cols;

    cout << "Матрица: диагонали." << endl;
    inputMatrixSize(rows, cols);
    fillMatrixRandom(matrix, rows, cols);

    cout << "Исходная матрица:" << endl;
    printMatrix(matrix, rows, cols);

    cout << "Сумма элементов главной диагонали: " << sumMainDiagonal(matrix, rows, cols) << endl;
    cout << "Сумма элементов побочной диагонали: " << sumSecondaryDiagonal(matrix, rows, cols) << endl;
    cout << "Сумма элементов выше главной диагонали: " << sumAboveMain(matrix, rows, cols) << endl;
    cout << "Сумма элементов ниже главной диагонали: " << sumBelowMain(matrix, rows, cols) << endl;

    printDiagonals(matrix, rows, cols);
}

int main()
{
    // Это для решения проблемы из-за того, что комп использует кодировку UTF-8, а консоль СР866 
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    
    setlocale(LC_ALL, "ru_RU.UTF-8");
	srand(time(0));

    int task, smallTask;

    while (true)
	{
        cout << "=== ЛАБОРАТОРНАЯ РАБОТА 3 ===\n"
        "Задача 1. Подсчёт цифр и разрядов числа\n"
        "Задача 2. Ёлочка из символов\n"
        "Задача 3. Массив: чётные и нечётные\n"
        "Задача 4. Сдвиг массива\n"
        "Задача 5. Строка: подсчёт и замена\n"
        "Задача 6. Строки C-style: указатели и арифметика\n"
        "Задача 7. Матрица: поиск и замена\n"
        "Задача 8. Матрица: диагонали\n"
        "0. Выход\n";

        myCin(task, "Выберите задачу: ");

        if(task == 0){
            break;
        }
        
        do
        {
            switch(task)
            {
                case 1:
                    task1();
                    break;
                case 2:
                    cout << 2 << endl;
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
                case 6:
                    task6();
                    break;
                case 7:
                    task7();
                    break;
                case 8:
                    task8();
                    break;
            }

            cout << "Задача завершена.\n"
            "1. Выполнить задачу еще раз\n"
            "2. Вернуться в главное меню\n";

            myCin(smallTask, "Выберите действие: ");

            while(smallTask != 1 && smallTask != 2)
            {
                cout << "Неверное действие. Попробуйте еще раз.";
                myCin(smallTask, "Выберите действие: ");
            }
        }while(smallTask == 1);
    }

    return 0;
}
