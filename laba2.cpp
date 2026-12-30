#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

void task1()
{
	string name = "Яна", city = "Москва";
	cout << name << endl << city;
}

void task2()
{
	int a = 5, b = 10;
	cout << "Сумма чисел: " << a + b;
}

void task3()
{
	int a = 15, b = 25, t;
	cout << "a = " << a << ", b = " << b << endl;
	t = a;
	a = b;
	b = t;
	cout << "a = " << a << ", b = " << b;
}

void task4()
{
	int width, length;

	cout << "Введите длину: ";
	cin >> length;
	cout << "Введите ширину: ";
	cin >> width;

	cout << "Площадь прямоугольника: " << length * width;
}

void task5()
{
	const double rate = 87.25;
	double sum, e;

	cout << "Введите сумму в рублях: ";
	cin >> sum;
	e = sum / rate;
	cout << sum << " рублей = " << e << " долларов";

}

void task6()
{
	int a, tens, ones;
	cout << "Введите число: ";
	cin >> a;
	tens = a / 10;
	ones = a % 10;
	cout << "В числе " << a << ": десятков - " << tens << ", единиц - " << ones;
}

void task7()
{
	int x = 5;
	cout << "++x + x++ = " << ++x + x++ << ", x = " << x;
}

void task8()
{
	int a;
	cout << "Введите число: ";
	cin >> a;

	if (a % 2 == 0) {
		cout << a << " - четное? Да." << endl;
	} else {
		cout << a << " - четное? Нет." << endl;
	}

	if (a % 5 == 0) {
		cout << "Делится на 5? Да." << endl;
	} else {
		cout << "Делится на 5? Нет." << endl;
	}

	if ((a >= 10) && (a <= 50)) {
		cout << "Принадлежит диапазону [10, 50]? Да.";
	} else {
		cout << "Принадлежит диапазону [10, 50]? Нет.";
	}
}

void task9()
{
	bool a = true, b = false, c = true;
	cout << ((a && !b) || (c && !a)) && (b || !c);
}

void task10()
{
	int num = rand() % 100;

	if (num < 10) {
		cout << num << " - двузначное? Нет." << endl;
	} else {
		cout << num << " - двузначное? Да." << endl;
	}

	if ((num % 5 == 0) && (num % 3 == 0)) {
		cout << "Кратно одновременно 3 и 5? Да." << endl;
	} else {
		cout << "Кратно одновременно 3 и 5? Нет." << endl;
	}

	if ((num / 10 + num % 10 == 7) || (num / 10 + num % 10 == 13)) {
		cout << "Счастливое? Да.";
	} else {
		cout << "Счастливое? Нет.";
	}
}

void task11()
{
	int a, b;
	char operation;

	while(true)
	{
		cout << "Введите первое число: ";
		cin >> a;

		if(!cin.fail()) {
			break;
		}

		cout << "Ошибка: введено не число! Попробуйте ещё раз." << endl;
    	cin.clear();
		cin.ignore(1000, '\n');
	}

	while(true)
	{
		cout << "Введите оператор (+, -, *, /, %): ";
		cin >> operation;
	
		if(operation == '+' || operation == '-' ||
    		operation == '*' || operation == '/' ||
    		operation == '%') {
			break;
		}

		cout << "Ошибка: неизвестная операция!" << endl;
		cin.clear();
		cin.ignore(1000, '\n');
	}

	while(true)
	{
		cout << "Введите второе число: ";
		cin >> b;

		if(!cin.fail()) {
			break;
		}

		cout << "Ошибка: введено не число! Попробуйте ещё раз." << endl;
    	cin.clear();
		cin.ignore(1000, '\n');
	}

	switch(operation){
		case '+':
			cout << "Результат: " << a + b;
			break;
		case '-':
			cout << "Результат: " << a - b;
			break;
		case '*':
			cout << "Результат: " << a * b;
			break;
		case '/':
			if (b == 0) {
                cout << "Ошибка: деление на ноль!";
            }
            else {
                cout << "Результат: " << a / b;
            }
            break;
		case '%':
			cout << "Результат: " << a % b;
			break;
	}
}

void task12()
{
	int number, days, hours, minutes, seconds;
	
	cout << "Введите количество секунд: ";
	cin >> number;

	seconds = number % 60;
	minutes = number / 60;

	hours = minutes / 60;
	minutes = minutes % 60;

	days = hours / 24;
	hours = hours % 24;

	cout << days << ':' << hours << ':' << minutes << ':' << seconds;
}

int main()
{
	setlocale(LC_ALL, "ru_RU.UTF-8");
	srand(time(0));

	int task;
	cout << "Введите номер задачи: ";
	cin >> task;

	while (task != 0)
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
			case 6:
				task6();
				break;
			case 7:
				task7();
				break;
			case 8:
				task8();
				break;
			case 9:
				task9();
				break;
			case 10:
				task10();
				break;
			case 11:
				task11();
				break;
			case 12:
				task12();
				break;
		}

		cout << "\nВведите номер задачи: ";
		cin >> task;
	}

	return 0;
}