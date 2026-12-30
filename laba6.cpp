#define NOMINMAX
#include <windows.h>
#include <cmath>
#include <vector>
#include <map>
#include <algorithm>
#include <fstream>
#include <filesystem>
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
    cout << "Умный анализатор успеваемости\n";

    int rows = number("Количество студентов: ", 1, 1000);
    int cols = number("Количество предметов: ", 1, 100);
    vector<vector<int>> grades(rows, vector<int>(cols));
    vector<string> subjects(cols), names(rows);
    map<string, double> average;

    for(int j = 0; j < cols; ++j)
    {
        do
        {
            myCinStr(subjects[j], "Название предмета: ");
            if(average.count(subjects[j]) == 0){
                break;
            }
            cout << "Такой предмет уже есть." << endl;
        }while(true);
        average[subjects[j]] = 0;
    }

    for(int i = 0; i < rows; ++i)
    {
        myCinStr(names[i], "Имя студента: ");
        for(int j = 0; j < cols; ++j)
        {
            grades[i][j] = number(subjects[j] + " (2–5): ", 2, 5);
            average[subjects[j]] += grades[i][j];
        }
    }

    // Номера столбцов сохраняют выравнивание даже при длинных названиях
    cout << "Журнал оценок:" << endl;
    for(int j = 0; j < cols; ++j)
    {
        cout << setw(5) << j + 1;
    }
    cout << "   Студент" << endl;
    for(int i = 0; i < rows; ++i)
    {
        for(int grade : grades[i])
        {
            cout << setw(5) << grade;
        }
        cout << "   " << names[i] << endl;
    }

    for(int j = 0; j < cols; ++j)
    {
        average[subjects[j]] /= rows;
        cout << j + 1 << ". " << subjects[j] << ", средний балл: " << round(average[subjects[j]] * 100) / 100 << endl;
    }
    cout << "Предметы со средним баллом ниже 3.5:" << endl;
    bool found = false;
    for(const auto& subject : average)
    {
        if(subject.second < 3.5){
            cout << subject.first << endl;
            found = true;
        }
    }
    if(!found){
        cout << "Таких предметов нет." << endl;
    }
}

// Задача 2

// Собираем строку из символов (опять усложнения из-за UTF-8)
vector<string> splitText(const string& text)
{
    vector<string> letters;
    for(unsigned char c : text)
    {
        if(letters.empty() || c < 128 || c >= 192){
            letters.push_back("");
        }
        letters.back() += c;
    }
    return letters;
}

bool isPalindrome(const vector<string>& word)
{
    for(int i = 0; i < word.size() / 2; ++i)
    {
        if(word[i] != word[word.size() - 1 - i]){
            return false;
        }
    }
    return true;
}

void task2()
{
    cout << "Текст-шифровальщик\n";

    string text;
    myCinStr(text, "Введите текст: ");

    while(true)
    {
        cout << "Действия:\n"
        "1. Шифр Цезаря\n"
        "2. Частота символов\n"
        "3. Слова-палиндромы\n"
        "4. Статистика текста\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 4);
        if(function == 0){
            return;
        }

        int shift = 0;
        if(function == 1){
            myCin(shift, "Введите сдвиг: ");
        }

        vector<string> alphabets = {"abcdefghijklmnopqrstuvwxyz",
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
            "абвгдеёжзийклмнопрстуфхцчшщъыьэюя",
            "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
        };
        map<string, string> lower, cipher;
        for(int i = 0; i < 4; ++i)
        {
            vector<string> alphabet = splitText(alphabets[i]);
            vector<string> lowerAlphabet = splitText(alphabets[i - i % 2]);
            int size = alphabet.size();
            // Остаток может быть отрицательным, возвращаем сдвиг в диапазон от 0 до size - 1
            int k = (shift % size + size) % size;
            for(int j = 0; j < size; ++j)
            {
                lower[alphabet[j]] = lowerAlphabet[j];
                cipher[alphabet[j]] = alphabet[(j + k) % size];
            }
        }

        vector<string> letters = splitText(text);
        map<string, int> frequency;
        vector<string> word, palindromes;
        string original;
        int words = 0, sentences = 0, digits = 0;
        bool hasText = false;

        // Дополнительный пробел завершает последнее слово даже без точки
        for(int i = 0; i <= letters.size(); ++i)
        {
            string c;
            if(i == letters.size()){
                c = " ";
            }
            else{
                c = letters[i];
            }

            if(i < letters.size()){
                ++frequency[c];
                if(function == 1){
                    if(cipher.count(c)){
                        cout << cipher[c];
                    }
                    else{
                        cout << c;
                    }
                }
            }

            if(lower.count(c)){
                word.push_back(lower[c]);
                original += c;
                hasText = true;
            }
            else{
                if(!word.empty()){
                    ++words;
                    if(isPalindrome(word)){
                        palindromes.push_back(original);
                    }
                    original.clear();
                    word.clear();
                }
                if(c >= "0" && c <= "9"){
                    ++digits;
                    hasText = true;
                }
                if(hasText && (c == "." || c == "!" || c == "?")){
                    ++sentences;
                    hasText = false;
                }
            }
        }

        switch(function)
        {
            case 1:
                cout << endl;
                break;
            case 2:
                for(const auto& item : frequency)
                {
                    cout << "'" << item.first << "' - " << item.second << endl;
                }
                break;
            case 3:
                if(palindromes.empty()){
                    cout << "Палиндромов нет." << endl;
                }
                for(const string& item : palindromes)
                {
                    cout << item << endl;
                }
                break;
            case 4:
                if(hasText){
                    ++sentences;
                }
                cout << "Символов: " << letters.size() << endl << "Слов: " << words << endl;
                cout << "Предложений: " << sentences << endl << "Цифр: " << digits << endl;
                break;
        }
    }
}

// Задача 3

struct Student
{
    string name;
    int age;
    double average;
    vector<string> subjects;
};

Student readStudent()
{
    Student student;
    myCinStr(student.name, "Имя студента: ");
    student.age = number("Возраст: ", 1, 120);
    while(true)
    {
        myCin(student.average, "Средний балл от 0 до 5: ");
        if(student.average >= 0 && student.average <= 5){
            break;
        }
        cout << "Неверный средний балл." << endl;
    }

    int count = number("Количество предметов: ", 0, 100);
    for(int i = 0; i < count; ++i)
    {
        string subject;
        myCinStr(subject, "Название предмета: ");
        student.subjects.push_back(subject);
    }
    return student;
}

// Один и тот же вывод подходит для консоли (cout) и файла (ofstream)
void printStudents(ostream& out, const vector<Student>& students)
{
    out << "Список студентов" << endl;
    for(int i = 0; i < students.size(); ++i)
    {
        const Student& student = students[i];
        out << i + 1 << ". " << student.name << endl;
        out << "   Возраст: " << student.age << ", средний балл: " << round(student.average * 100) / 100 << endl;
        out << "   Предметы: ";
        if(student.subjects.empty()){
            out << "нет";
        }
        for(int j = 0; j < student.subjects.size(); ++j)
        {
            if(j > 0){
                out << ", ";
            }
            out << student.subjects[j];
        }
        out << endl;
    }
}

void exportStudents(const vector<Student>& students)
{
    string name;
    myCinStr(name, "Введите имя нового файла без расширения: ");
    if(name.find_first_of("\\/:*?\"<>|") != string::npos){
        cout << "Неверное имя файла." << endl;
        return;
    }
    name += ".txt";
    if(filesystem::exists(name)){
        cout << "Такой файл уже существует. Выберите другое имя." << endl;
        return;
    }

    // Поток сам освобождает ресурсы при выходе из функции
    ofstream file(name);
    if(!file){
        cout << "Не удалось создать файл." << endl;
        return;
    }
    printStudents(file, students);
    file.close();
    if(file.fail()){
        cout << "Ошибка записи." << endl;
    }
    else{
        cout << "Список сохранён в " << name << endl;
    }
}

void task3()
{
    static vector<Student> students;
    int index;
    vector<Student> best;

    cout << "База данных студентов\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Добавить студента\n"
        "2. Показать всех\n"
        "3. Изменить данные\n"
        "4. Удалить студента\n"
        "5. Пять лучших студентов\n"
        "6. Сохранить список в файл\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 6);
        if(function == 0){
            return;
        }

        if(students.empty() && function != 1){
            cout << "Список пуст." << endl;
            continue;
        }

        switch(function)
        {
            case 1:
                students.push_back(readStudent());
                cout << "Студент добавлен." << endl;
                break;
            case 2:
                printStudents(cout, students);
                break;
            case 3:
                printStudents(cout, students);
                index = number("Номер студента: ", 1, students.size()) - 1;
                students[index] = readStudent();
                cout << "Данные обновлены." << endl;
                break;
            case 4:
                printStudents(cout, students);
                index = number("Номер студента: ", 1, students.size()) - 1;
                students.erase(students.begin() + index);
                cout << "Студент удалён." << endl;
                break;
            case 5:
                // Сортируем копию, чтобы номера в основном списке не изменились
                best = students;
                sort(best.begin(), best.end(), [](const Student& a, const Student& b){
                    return a.average > b.average;
                });
                if(best.size() > 5){
                    best.resize(5);
                }
                printStudents(cout, best);
                break;
            case 6:
                exportStudents(students);
                break;
        }
    }
}

// Задача 4

struct Book
{
    string title, author, genre;
    int year;
    bool available = true;
};

void printBook(const Book& book, int index)
{
    cout << index + 1 << ". " << book.title << ", " << book.author << ", " << book.genre << ", " << book.year << " - ";
    if(book.available){
        cout << "в наличии" << endl;
    }
    else{
        cout << "выдана" << endl;
    }
}

void task4()
{
    static vector<Book> books;

    cout << "Система управления библиотекой\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Добавить книгу\n"
        "2. Показать каталог\n"
        "3. Выдать книгу\n"
        "4. Вернуть книгу\n"
        "5. Поиск книг\n"
        "6. Сортировать по жанру\n"
        "7. Сортировать по году\n"
        "8. Количество книг по жанрам\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 8);
        if(function == 0){
            return;
        }

        Book book;
        string query;
        bool found = false;
        map<string, int> genres;

        if(books.empty() && function != 1){
            cout << "В каталоге пока нет книг." << endl;
            continue;
        }

        switch(function)
        {
            case 1:
                myCinStr(book.title, "Название: ");
                myCinStr(book.author, "Автор: ");
                myCinStr(book.genre, "Жанр: ");
                book.year = number("Год издания: ", 1, 9999);
                books.push_back(book);
                cout << "Книга добавлена." << endl;
                continue;
            case 3:
            {
                for(int i = 0; i < books.size(); ++i)
                {
                    printBook(books[i], i);
                }
                int index = number("Номер книги: ", 1, books.size()) - 1;
                if(!books[index].available){
                    cout << "Книга уже выдана." << endl;
                }
                else{
                    books[index].available = false;
                    printBook(books[index], index);
                }
                continue;
            }
            case 4:
            {
                for(int i = 0; i < books.size(); ++i)
                {
                    printBook(books[i], i);
                }
                int index = number("Номер книги: ", 1, books.size()) - 1;
                if(books[index].available){
                    cout << "Книга уже в библиотеке." << endl;
                }
                else{
                    books[index].available = true;
                    printBook(books[index], index);
                }
                continue;
            }
            case 5:
            {
                cout << "Поиск книг:\n"
                "1. По названию\n"
                "2. По автору\n"
                "3. По жанру\n"
                "0. Вернуться в меню библиотеки\n";

                int search = number("Выберите способ поиска: ", 0, 3);
                if(search == 0){
                    continue;
                }

                myCinStr(query, "Введите текст для поиска: ");
                for(int i = 0; i < books.size(); ++i)
                {
                    const Book& item = books[i];
                    if((search == 1 && item.title.find(query) != string::npos) ||
                       (search == 2 && item.author.find(query) != string::npos) ||
                       (search == 3 && item.genre.find(query) != string::npos)){
                        printBook(item, i);
                        found = true;
                    }
                }
                if(!found){
                    cout << "Книги не найдены." << endl;
                }
                continue;
            }
            case 6:
                sort(books.begin(), books.end(), [](const Book& a, const Book& b){
                    return a.genre < b.genre;
                });
                break;
            case 7:
                sort(books.begin(), books.end(), [](const Book& a, const Book& b){
                    return a.year < b.year;
                });
                break;
            case 8:
                for(const Book& item : books)
                {
                    ++genres[item.genre];
                }
                for(const auto& item : genres)
                {
                    cout << item.first << " - " << item.second << endl;
                }
                continue;
        }

        for(int i = 0; i < books.size(); ++i)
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
            cout << "=== ЛАБОРАТОРНАЯ РАБОТА 6 ===\n"
            "Задача 1. Умный анализатор успеваемости\n"
            "Задача 2. Текст-шифровальщик\n"
            "Задача 3. База данных студентов\n"
            "Задача 4. Система управления библиотекой\n"
            "0. Выход\n";

            int task = number("Выберите задачу: ", 0, 4);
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
