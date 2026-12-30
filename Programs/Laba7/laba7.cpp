#define NOMINMAX
#include <windows.h>
#include <cmath>
#include <vector>
#include <chrono>
#include <cstdint>
#include <algorithm>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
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

bool validName(const string& name)
{
    return name.size() <= 1024 && name.find_first_not_of(" \t\r\n") != string::npos;
}

string readName()
{
    while(true)
    {
        string name;
        myCinStr(name, "Название: ");
        if(validName(name)){
            return name;
        }
        cout << "Введите непустое название длиной до 1024 байт." << endl;
    }
}

// В формате ГГГГ-ММ-ДД даты можно сравнивать как строки
bool validDate(const string& date)
{
    if(date.size() != 10){
        return false;
    }
    for(int i = 0; i < 10; ++i)
    {
        if(i == 4 || i == 7){
            if(date[i] != '-'){
                return false;
            }
        }
        else if(date[i] < '0' || date[i] > '9'){
            return false;
        }
    }
    int year = stoi(date.substr(0, 4));
    // stoul - string to unsigned long
    unsigned month = stoul(date.substr(5, 2));
    unsigned day = stoul(date.substr(8));
    // Проверяем, что дата существует (нет 31 февраля, 20 месяца и тп)
    return year > 0 && (chrono::year{year} / month / day).ok();
}

string readDate(const string& prompt)
{
    while(true)
    {
        string date;
        myCinStr(date, prompt + " (ГГГГ-ММ-ДД): ");
        if(validDate(date)){
            return date;
        }
        cout << "Некорректная дата." << endl;
    }
}

string today()
{
    time_t now = time(nullptr); // Текущее время в системе
    tm local{};
    if(localtime_s(&local, &now) != 0){
        throw runtime_error("Не удалось определить дату.");
    }
    ostringstream result;
    result << put_time(&local, "%Y-%m-%d"); // Формат вывода даты - год.месяц.день
    return result.str();
}

// Отсутствие файла при первом запуске означает пустой список
template<class T> // Универсальная функция, то же, что auto
vector<T> load(const string& path, bool (*readRecord)(istream&, T&))
{
    vector<T> data;
    if(!filesystem::exists(path)){
        return data;
    }
    ifstream file(path, ios::binary); // Открываем файл для чтения
    if(!file){
        throw runtime_error("Не удалось открыть " + path);
    }
    while(file.peek() != EOF) // peek позволяет посмотреть следующий символ в потоке, не извлекая его
    {
        T record{};
        if(!readRecord(file, record)){
            throw runtime_error("Ошибка чтения или повреждённая запись в " + path);
        }
        data.push_back(record);
    }
    if(file.bad() || !file.eof()){
        throw runtime_error("Ошибка чтения " + path);
    }
    return data;
}

// Заменяем старый файл только после успешной записи всех данных
template<class T>
void save(const string& path, const vector<T>& data, void (*writeRecord)(ostream&, const T&))
{
    string temp = path + ".tmp";
    ofstream file(temp, ios::binary); // Открываем файл для записи
    if(!file){
        throw runtime_error("Не удалось открыть для записи " + temp);
    }
    for(const T& record : data)
    {
        writeRecord(file, record);
    }
    file.close();
    if(!file){
        throw runtime_error("Ошибка записи " + temp);
    }
    filesystem::rename(temp, path);
    cout << "Данные сохранены.\n";
}

// Задача 1

const string diaryFile = "mood.csv";

struct Mood
{
    string date;
    int score;
    string comment;
};

void writeMood(ostream& out, const Mood& mood)
{
    out << mood.date << ',' << mood.score << ",\"";
    for(char c : mood.comment)
    {
        if(c == '"'){
            out << '"';
        }
        out << c;
    }
    out << "\"\n";
}

bool readMood(istream& file, Mood& mood)
{
    string line;
    if(!getline(file, line)){
        return false;
    }
    if(!line.empty() && line.back() == '\r'){
        line.pop_back();
    }
    if(line.size() < 15 || line[10] != ',' || line[12] != ',' ||
        line[13] != '"' || line.back() != '"'){
        return false;
    }
    mood.date = line.substr(0, 10);
    mood.score = line[11] - '0';
    // Две кавычки внутри поля CSV обозначают одну кавычку
    for(size_t i = 14; i < line.size() - 1; ++i)
    {
        if(line[i] == '"' && (++i == line.size() - 1 || line[i] != '"')){
            return false;
        }
        mood.comment += line[i];
    }
    return validDate(mood.date) && mood.score >= 1 && mood.score <= 5;
}

void task1()
{
    auto diary = load(diaryFile, readMood);

    cout << "Дневник настроения\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Добавить запись\n"
        "2. Записи за день\n"
        "3. Среднее за период\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 3);
        if(function == 0){
            return;
        }

        if(function == 1){
            Mood mood;
            mood.date = readDate("Дата");
            mood.score = number("Оценка (1–5): ", 1, 5);
            cout << "Комментарий (можно оставить пустым): ";
            if(!getline(cin, mood.comment)){
                throw runtime_error("Ввод завершён.");
            }
            diary.push_back(mood);
            save(diaryFile, diary, writeMood);
        }
        else if(function == 2){
            string date = readDate("Дата");
            bool found = false;
            for(const Mood& mood : diary)
            {
                if(mood.date != date){
                    continue;
                }
                cout << mood.score << "/5  " << mood.comment << endl;
                found = true;
            }
            if(!found){
                cout << "За этот день записей нет.\n";
            }
        }
        else if(function == 3){
            string start = readDate("Начало периода");
            string end = readDate("Конец периода");
            while(end < start)
            {
                cout << "Конец периода раньше начала.\n";
                end = readDate("Конец периода");
            }
            double sum = 0;
            int count = 0;
            for(const Mood& mood : diary)
            {
                if(start <= mood.date && mood.date <= end){
                    sum += mood.score;
                    ++count;
                }
            }
            if(count){
                cout << "Средняя оценка: " << round(sum * 100 / count) / 100 << endl;
            }
            else{
                cout << "За этот период записей нет.\n";
            }
        }
    }
}

// Задача 2

const string todoFile = "tasks.txt";

struct Task
{
    string name;
    int priority;
    string deadline;
    bool done;
};

void writeTask(ostream& out, const Task& task)
{
    // quoted - средство из библиотеки <iomanip>, позволяющее записывать и читать строки в кавычках
    out << quoted(task.name) << ' ' << task.priority << ' ' << task.deadline << ' ' << task.done << endl;
}

bool readTask(istream& file, Task& task)
{
    string line;
    if(!getline(file, line)){
        return false;
    }
    istringstream input(line);
    char extra;
    return (input >> quoted(task.name) >> task.priority >> task.deadline >> task.done)
        && !(input >> extra) && validName(task.name) && validDate(task.deadline)
        && task.priority >= 1 && task.priority <= 3;
}

void showTasks(const vector<Task>& tasks, int filter)
{
    string date = today();
    bool found = false;
    for(size_t i = 0; i < tasks.size(); ++i)
    {
        const Task& task = tasks[i];
        if(filter == 5 && task.deadline != date){
            continue;
        }
        if(filter == 6 && (task.done || task.deadline >= date)){
            continue;
        }
        cout << i + 1;

        if(task.done){
            cout << ". [x] ";
        }
        else{
            cout << ". [ ] ";
        }
        cout << task.name << " | Приоритет: " << task.priority << " | Срок: " << task.deadline << endl;

        found = true;
    }
    if(!found){
        cout << "Дел нет." << endl;
    }
}

void task2()
{
    auto tasks = load(todoFile, readTask);

    cout << "Умный список дел" << endl;

    while(true)
    {
        cout << "Действия:\n"
        "1. Добавить дело\n"
        "2. Изменить отметку выполнения\n"
        "3. Удалить дело\n"
        "4. Все дела\n"
        "5. На сегодня\n"
        "6. Просроченные\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 6);
        if(function == 0){
            return;
        }

        if(function == 1){
            Task task;
            task.name = readName();
            task.priority = number("Приоритет (1 — низкий, 2 — средний, 3 — высокий): ", 1, 3);
            task.deadline = readDate("Срок выполнения");
            task.done = number("Выполнено (1 — да, 0 — нет): ", 0, 1) == 1;
            tasks.push_back(task);
        }
        else{
            showTasks(tasks, function);
            if(function >= 4 || tasks.empty()){
                continue;
            }
            int index = number("Номер дела: ", 1, static_cast<int>(tasks.size())) - 1;
            if(function == 2){
                tasks[index].done = !tasks[index].done;
            }
            else{
                tasks.erase(tasks.begin() + index);
            }
        }
        save(todoFile, tasks, writeTask);
    }
}

// Задача 3

const string inventoryFile = "inventory.bin";
const string types[] = {"", "Оружие", "Зелье", "Броня"};

struct Item
{
    string name;
    int32_t count, type;
};

// В файл записываем длину и байты названия, затем количество и тип
void writeItem(ostream& out, const Item& item)
{
    uint32_t length = static_cast<uint32_t>(item.name.size());
    // Просим компилятор рассматривать память переменной как последовательность байтов, gри этом само число не меняется и в текст не преобразуется
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out.write(item.name.data(), length);
    out.write(reinterpret_cast<const char*>(&item.count), sizeof(item.count));
    out.write(reinterpret_cast<const char*>(&item.type), sizeof(item.type));
}

bool readItem(istream& in, Item& item)
{
    uint32_t length;
    if(!in.read(reinterpret_cast<char*>(&length), sizeof(length)) ||
        length == 0 || length > 1024){
        return false;
    }
    item.name.resize(length);
    return in.read(item.name.data(), length)
        && in.read(reinterpret_cast<char*>(&item.count), sizeof(item.count))
        && in.read(reinterpret_cast<char*>(&item.type), sizeof(item.type))
        && validName(item.name) && item.count > 0 && item.type >= 1 && item.type <= 3;
}

int readType()
{
    return number("Тип (1 — оружие, 2 — зелье, 3 — броня): ", 1, 3);
}

void task3()
{
    auto inventory = load(inventoryFile, readItem);

    cout << "Инвентарь геймера" << endl;

    while(true)
    {
        cout << "Действия:\n"
        "1. Добавить предмет\n"
        "2. Показать по типу\n"
        "3. Сортировать по убыванию количества\n"
        "4. Весь инвентарь\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 4);
        if(function == 0){
            return;
        }

        if(function == 1 || function == 3){
            auto updated = inventory;
            if(function == 1){
                Item item;
                item.name = readName();
                item.count = number("Количество: ", 1, numeric_limits<int>::max());
                item.type = readType();
                updated.push_back(item);
            }
            else{
                stable_sort(updated.begin(), updated.end(), [](const Item& a, const Item& b){
                    return a.count > b.count;
                });
            }
            save(inventoryFile, updated, writeItem);
            inventory.swap(updated);
            if(function == 1){
                continue;
            }
        }

        int type = 0;
        if(function == 2){
            type = readType();
        }

        long long total = 0;
        for(const Item& item : inventory)
        {
            if(type && item.type != type){
                continue;
            }
            cout << types[item.type] << " | " << item.name << " | " << item.count << " шт." << endl;
            total += item.count;
        }
        if(!total){
            cout << "Предметов нет." << endl;
        }
        if(type){
            cout << "Общее количество: " << total << endl;
        }
    }
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");

    try
    {
        while(true)
        {
            cout << "=== ЛАБОРАТОРНАЯ РАБОТА 7 ===\n"
            "Задача 1. Дневник настроения\n"
            "Задача 2. Умный список дел\n"
            "Задача 3. Инвентарь геймера\n"
            "0. Выход\n";

            int task = number("Выберите задачу: ", 0, 3);
            if(task == 0){
                break;
            }

            int smallTask;
            do
            {
                try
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
                    }
                }
                catch(const runtime_error& error)
                {
                    if(!cin){
                        throw;
                    }
                    cout << error.what() << endl;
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