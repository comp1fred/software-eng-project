#ifndef UTILITIES_HPP
#define UTILITIES_HPP
#include <iostream>
#include <string>
using namespace std;

class Menu {
public :

	
	static void Header(const string& header)
	{
		DrawHorizontalBar(80);
		string head = " |" + header + " |";
		cout << " " << head << endl << "  ";
		DrawHorizontalBar(head.size());
		cout << endl;

	}
	static void DrawHorizontalBar(int width, char symbol = '-')
	{
		for (int i = 0; i < width; i++)
		{
			cout << symbol;
		}
		cout << endl;
	}
	
	static void ClearScreen()
	{
#if defined(_WIN32) || defined(_WIN64)
		system("cls");
#else
		system("clear");
#endif
	}

	

	static string GetStringLine(const string& message = "")
	{
		if (message != "")
		{
			cout << "" << message << endl;
		}

		string choice;
		cout << endl << ">> ";
		getline(cin, choice);
		cout << endl;
		return choice;
	}

	static void PrintPwd()
	{
#if defined(_WIN32) || defined(_WIN64)
		system("echo %cd%");
#else
		system("pwd");
#endif
	}

	static void Pause()
	{
#if defined(_WIN32) || defined (_WIN64) || defined (_CYGWIN)
		system("pause");
#else
		cout << "Press enter to continue...";
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
#endif
	}

	

};






#endif 

