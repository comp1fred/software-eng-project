#ifndef UTILITIES_HPP
#define UTILITIES_HPP
#include <iostream>
#include <string>
#include <sstream>
#include "obstacles.h"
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
		cout << "Press ENTER to continue..." << endl;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
#endif
	}

	

};
class stringUtil
{
public:
	template <typename T>
	static string ToString(const T& value);
	static int StringToInt(const string& str);
	static string ToUpper(const string& val);
	static string ToLower(const string& val);
	string ColumnText(int colWidth, const string& text);
	static string ColumnText(int colWidth, const string& text, char fillchar = ' ');


 };

template <typename T>
string stringUtil::ToString(const T& value)

{
	stringstream ss;
	ss << value;
	return ss.str();
}

inline int stringUtil::StringToInt(const string& str)

{
	istringstream ss(str);
	int val;
	ss >> val;
	return val;
}

inline string stringUtil::ToUpper(const string& val)

{
	string upper = "";
	for (unsigned int i = 0; i < val.size(); i++)
	{
		upper += toupper(val[i]);

	}
	return upper;
}

inline string stringUtil::ToLower(const string& val)

{
	string upper = "";
	for (unsigned int i = 0; i < val.size(); i++)
	{
		upper += tolower(val[i]);
	}
	return upper;
}

inline string stringUtil::ColumnText(int colWidth, const string& text)

{
	string adjusted = text;
	for ( int i = 0; i < colWidth - text.size(); i++)
	{
		adjusted += " ";
	}
	return adjusted;
}

inline string stringUtil::ColumnText(int colWidth, const string& text, char fillchar)
{
	return string();
}


#endif 



















