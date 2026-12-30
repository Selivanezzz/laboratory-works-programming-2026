#define NOMINMAX
#include <windows.h>
#include <cmath>
#include <vector>
#include <map>
#include <algorithm>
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

void addTemperature(vector<double>& week, double value)
{
    if(value < -60 || value > 60){
        throw out_of_range("Температура вне диапазона от -60 до 60.");
    }
    week.push_back(value);
}

void printWeather(const vector<vector<double>>& weeks)
{
    for(int i = 0; i < weeks.size(); ++i)
    {
        cout << "Неделя " << i + 1 << ": ";
        for(double value : weeks[i])
        {
            cout << setw(7) << value;
        }
        cout << endl;
    }
}

void task1()
{
    cout << "Погодная станция\n";
    int count = number("Введите количество недель: ", 1, 10000);
    vector<vector<double>> weeks(count);
    // <ключ, значение> переменная, содаем для средних значений
    map<string, double> average;

    for(int i = 0; i < count; ++i)
    {
        double sum = 0;
        while(weeks[i].size() < 7)
        {
            double value = (rand() % 1201 - 600) / 10.0; // Получаем значения от -60.0 до 60.0
            try
            {
                addTemperature(weeks[i], value);
                sum += value;
            }
            catch(const out_of_range& error)
            {
                cout << error.what() << endl;
            }
        }
        string name = "Неделя " + to_string(i + 1);
        average[name] = sum / 7;
    }

    cout << "Температуры с понедельника по воскресенье:" << endl;
    printWeather(weeks);
    for(int i = 1; i <= count; ++i)
    {
        string name = "Неделя " + to_string(i);
        cout << name << ", средняя температура: " << round(average[name] * 100) / 100 << endl;
    }

    // В map first хранит название недели, а second ее среднюю температуру
    auto compare = [](const auto& a, const auto& b){
        return a.second < b.second;
    };
    auto cold = min_element(average.begin(), average.end(), compare);
    auto warm = max_element(average.begin(), average.end(), compare);
    // -> равняется (*указатель) для итератора, разыменовываем
    cout << "Самая холодная: " << cold->first << endl;
    cout << "Самая тёплая: " << warm->first << endl;

    for(auto& week : weeks)
    {
        sort(week.begin(), week.end());
    }
    cout << "Температуры по возрастанию:" << endl;
    printWeather(weeks);
}

// Задача 2

void task2()
{
    static map<string, double> votes;
    static map<string, int> count;
    string name;

    cout << "Голосование за фильм\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Проголосовать\n"
        "2. Все фильмы и количество голосов\n"
        "3. Рейтинг фильмов\n"
        "4. Три лучших и три худших фильма\n"
        "5. Найти фильм\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 5);
        if(function == 0){
            return;
        }

        if(function == 1){
            myCinStr(name, "Введите название фильма: ");
            int score = number("Ваша оценка от 1 до 10: ", 1, 10);

            // Восстанавливаем сумму старых оценок и добавляем новую
            double sum = votes[name] * count[name];
            sum += score;
            ++count[name];
            votes[name] = sum / count[name];

            cout << "Средняя оценка: " << round(votes[name] * 100) / 100 << endl;
            continue;
        }
        if(votes.empty()){
            cout << "Пока нет голосов." << endl;
            continue;
        }

        // Создаем копию в виде вектора, чтобы отсортировать по оценкам
        vector<pair<string, double>> rating(votes.begin(), votes.end());
        auto compare = [](const auto& a, const auto& b){
            // Если сред оценки одинаковые, то сравниваем по названиям
            if(a.second == b.second){
                return a.first < b.first;
            }
            return a.second > b.second;
        };

        sort(rating.begin(), rating.end(), compare);

        switch(function)
        {
            case 2:
                for(const auto& film : votes)
                {
                    cout << film.first << ", голосов: " << count[film.first] << endl;
                }
                break;
            case 3:
                for(const auto& film : rating)
                {
                    cout << film.first << " - " << round(film.second * 100) / 100 << endl;
                }
                break;
            case 4:
                cout << "Лучшие фильмы:" << endl;
                for(int i = 0; i < 3 && i < rating.size(); ++i)
                {
                    cout << rating[i].first << " - " << round(rating[i].second * 100) / 100 << endl;
                }
                cout << "Худшие фильмы:" << endl;
                for(int i = 0; i < 3 && i < rating.size(); ++i)
                {
                    const auto& film = rating[rating.size() - 1 - i];
                    cout << film.first << " - " << round(film.second * 100) / 100 << endl;
                }
                break;
            case 5:
                myCinStr(name, "Введите название фильма: ");

                auto film = find_if(rating.begin(), rating.end(), [&name](const auto& item){
                    return item.first == name;
                });
                if(film == rating.end()){
                    cout << "Фильм не найден." << endl;
                }
                else{
                    cout << film->first << ", оценка: " << round(film->second * 100) / 100 << ", голосов: " << count[name] << endl;
                }
                break;
        }
    }
}

// Задача 3

struct Track
{
    string title, artist, genre;
    int seconds;
};

void printTrack(const Track& track)
{
    cout << track.artist << " - " << track.title << ", " << track.genre << ", " << track.seconds << " сек." << endl;
}

void task3()
{
    static vector<Track> tracks;
    Track track;
    string name;

    cout << "Музыкальный плейлист\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Добавить трек\n"
        "2. Показать плейлист\n"
        "3. Сортировать по длительности\n"
        "4. Сортировать по исполнителю\n"
        "5. Найти трек\n"
        "6. Треки длиннее 5 минут\n"
        "7. Общая длительность\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 7);
        if(function == 0){
            return;
        }

        if(tracks.empty() && function != 1){
            cout << "Плейлист пуст." << endl;
            continue;
        }

        switch(function)
        {
            case 1:
                myCinStr(track.title, "Название: ");
                myCinStr(track.artist, "Исполнитель: ");
                track.seconds = number("Длительность в секундах: ", 1, numeric_limits<int>::max());
                myCinStr(track.genre, "Жанр: ");
                tracks.push_back(track);
                cout << "Трек добавлен." << endl;
                continue;
            case 2:
                break;
            case 3:
                sort(tracks.begin(), tracks.end(), [](const Track& a, const Track& b){
                    return a.seconds < b.seconds;
                });
                break;
            case 4:
                sort(tracks.begin(), tracks.end(), [](const Track& a, const Track& b){
                    return a.artist < b.artist;
                });
                break;
            case 5:
            {
                myCinStr(name, "Введите название трека: ");

                auto found = find_if(tracks.begin(), tracks.end(), [&name](const Track& item){
                    return item.title == name;
                });
                if(found == tracks.end()){
                    cout << "Трек не найден." << endl;
                }
                else{
                    printTrack(*found);
                }
                continue;
            }
            case 6:
            {
                auto longTrack = [](const Track& item){
                    return item.seconds > 300;
                };
                cout << "Треков длиннее 5 минут: " << count_if(tracks.begin(), tracks.end(), longTrack) << endl;
                for(const Track& item : tracks)
                {
                    if(longTrack(item)){
                        printTrack(item);
                    }
                }
                continue;
            }
            case 7:
                long long total = 0;
                for(const Track& item : tracks)
                {
                    total += item.seconds;
                }
                long long hours = total / 3600;
                long long minutes = total / 60 % 60;
                long long seconds = total % 60;

                cout << setfill('0') << setw(2) << hours << ':' << setw(2) << minutes << ':' << setw(2) << seconds << setfill(' ') << endl;
                continue;
        }

        for(const Track& item : tracks)
        {
            printTrack(item);
        }
    }
}

// Задача 4

struct Train
{
    string number, from, to, departure;
};

void checkTime(const string& time)
{
    if(time.length() != 5 || time[2] != ':'){
        throw invalid_argument("Введите время в формате чч:мм.");
    }
    for(int i = 0; i < 5; ++i)
    {
        if(i != 2 && (time[i] < '0' || time[i] > '9')){
            throw invalid_argument("Часы и минуты должны быть записаны цифрами.");
        }
    }
    // stoi : string to int
    int hours = stoi(time.substr(0, 2));
    int minutes = stoi(time.substr(3, 2));

    if(hours > 23 || minutes > 59){
        throw out_of_range("Допустимое время от 00:00 до 23:59.");
    }
}

void task4()
{
    static vector<Train> trains;
    Train train;
    cout << "Расписание поездов\n";

    while(true)
    {
        cout << "Действия:\n"
        "1. Добавить поезд\n"
        "2. Показать расписание\n"
        "3. Сортировать по времени отправления\n"
        "4. Статистика по станциям назначения\n"
        "0. Закончить\n";

        int function = number("Выберите действие: ", 0, 4);
        if(function == 0){
            return;
        }

        if(trains.empty() && function != 1){
            cout << "Расписание пусто." << endl;
            continue;
        }

        switch(function)
        {
            case 1:
                myCinStr(train.number, "Номер поезда: ");
                myCinStr(train.from, "Станция отправления: ");
                myCinStr(train.to, "Станция назначения: ");

                while(true)
                {
                    myCinStr(train.departure, "Время отправления (чч:мм): ");
                    try
                    {
                        checkTime(train.departure);
                        break;
                    }
                    catch(const logic_error& error) // invalid_argument и out_of_range обе класса logic_error
                    {
                        cout << error.what() << endl;
                    }
                }
                trains.push_back(train);
                cout << "Поезд добавлен." << endl;
                continue;
            case 3:
                // Формат всегда одинаковый, поэтому время можно сравнивать как строки
                sort(trains.begin(), trains.end(), [](const Train& a, const Train& b){
                    return a.departure < b.departure;
                });
                break;
            case 4:
                map<string, int> count;
                for(const Train& item : trains)
                {
                    ++count[item.to];
                }
                for(const auto& station : count)
                {
                    cout << station.first << " - " << station.second << endl;
                }
                continue;
        }

        for(const Train& item : trains)
        {
            cout << item.departure << " № " << item.number << " " << item.from << " - " << item.to << endl;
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
            cout << "=== ЛАБОРАТОРНАЯ РАБОТА 5 ===\n"
            "Задача 1. Погодная станция\n"
            "Задача 2. Голосование за фильм\n"
            "Задача 3. Музыкальный плейлист\n"
            "Задача 4. Расписание поездов\n"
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