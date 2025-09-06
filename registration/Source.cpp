#include <iostream>
#include <string>
#include <fstream>
#include <conio.h>
#include <windows.h>

using namespace std;

class User //саздаем класс для ползователя
{
private: 
	string name;
	string last_name;
	string login;
	string password;
public:
	
	User() // конструктор которыйспо умалчанию создает обект сполями *
	{
		this->name = "*";
		last_name = "*";
		login = "*";
		password = "*";
		
	}

	void Set() // метод класа Ползователь свызовом которого вводим свойства/поля класса
	{
		cout << "Registration" << endl;
		cout << "Imput your name" << endl;
		cin >> name;
		cout << "Imput your lastname" << endl;
		cin >> last_name;
		cout << "Imput your login" << endl;
		cin >> login;
		cout << "Imput your password" << endl;
		cin >> password;
		
	}

	void Get() // метод класса короый выводит параметры/цвойства обекта
	{
		cout << name << "\t" << last_name << "\t" << login << "\t" << password << endl;
	}

	string  Get_password() // метод возврашает параметр password у обекта
	{
		return password;
	}

	string  Get_login() // метод возврашает параметр ллогин у обекта
	{
		return login;
	}



	friend ostream& operator << (ostream& fs, const User& obj); // обявляем дружественный метот который перегружает оператор << чтобыон мог работать с приватными параметрами класса
	friend istream& operator >> (istream& fs, User& obj); // обявляем дружественный метот который перегружает оператор >>
};


ostream & operator << (ostream & fs, const User & obj) // перегрузка оператора <<
{
	fs << obj.name << "\t" << obj.last_name << "\t" << obj.login << "\t" << obj.password <<"\n";
	return fs;
}

istream & operator >> (istream& fs, User& obj) // перегрузка оператора >>
{
	fs >> obj.name >> obj.last_name >> obj.login >> obj.password;
	return fs;
}


void Regisstration(string & adress, fstream& file)
{
	
	User obj; // создание обекта
	system("cls");
	file.open(adress, fstream::in | fstream::out | fstream::app); //отрытие файла
	if (!file.is_open()) //проверка на то что файл открылся
	{
		cout << "File couldnt be opened" << endl;
	}
	else
	{
		obj.Set(); // ввод параметров обекта с помашю метода
		file << obj; // запись обекта в файл
		cout << "Your registration is succses" << endl<<endl;
	}
	

	file.close(); // закрытие файла
	system("pause");
}

void Login(string& adress, fstream& file)
{
	system("cls");
	file.open(adress, fstream::in | fstream::out | fstream::app); //отрытие файла
	if (!file.is_open()) //проверка на то что файл открылся
	{
		cout << "File couldnt be opened" << endl;
	}
	else
	{

		int size = 0; // переменная для счета количества обектов
		while (!file.eof())
		{

			User ob; // создане файла
			file >> ob; // запись в обект из фалйла
			if (file.eof()) //  чтоб не читалась пустая строка 
				break;
			size++;
		}
		
		file.close(); // закрытие файла

		file.open(adress, fstream::in | fstream::out | fstream::app); //открытие файла
		User* obj = new User[size]; // создаем массив в финамическойпамяти 
		int i = 0;
		while (!file.eof()) 
		{

			file >> obj[i]; //заполняется массив обектов из файла 
			if (file.eof())
				break;
			i++;

		}
		string login, password;
		cout << "Input your login" << endl; // ввод логина
		cin >> login;
		cout << "Input your password" << endl; // ввод пареля
		cin >> password;
		bool find = false;
		for (int j = 0; j < i; j++) //проверяются все обекты на совпадение логина и пароля 
		{
			if (obj[j].Get_login() == login && obj[j].Get_password() == password) // проверка
			{
				system("cls");
				cout << "Your login is success " << endl; // при совпадении выводится сообшение о успешном входе
				obj[j].Get(); // вывод обекта который совпал по логину и паролю
				cout << endl;
				delete[]obj; // удаление динамического массива
				find = true;
				break;
			}
		}
		if (!find) // в случае если обекта стаким логином и паролем нет 
			cout <<endl <<"Wrong password or login" << endl;
			system("pause");
			
	}
	file.close();
}


int main()
{
	
	
	string adress = "base.txt";
	fstream file;

	bool b = true; // логическая переменная для завершения работы
	while (b) // открываем цикл чтобы работа программы не закончилась автоматически  
	{

		system("cls"); //стираем экран
		cout << "press 1 for regisstration" << "\n" << "press 2 for login" << endl << "press 3 for exit " << endl; // меню команд
		_kbhit(); // ввод с клавиатуры для управления змеей
		{

			switch (_getch())
			{
			case '1':
				Regisstration(adress, file);
				break;
			case '2':
				cout << "File Read" << endl;
				Login(adress, file);
				break;
			case'3':
				system("cls");
				cout << "File is closed" << endl;
				b = false; // быход из цикла
				break;
			}
		}
	}
	return 0;
}