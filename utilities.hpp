#ifndef UTILITIES_HPP
#define UTILITIES_HPP
#include <iostream>
#include <string>
#include <sstream>
#include <limits>


class Menu {
public:


	static void Header(const std::string& header)
	{
		DrawHorizontalBar(80);
		std::string head = " |" + header + " |";
		std::cout << " " << head << std::endl << "  ";
		DrawHorizontalBar(head.size());
		std::cout << std::endl;

	}
	static void DrawHorizontalBar(int width, char symbol = '-')
	{
		for (int i = 0; i < width; i++)
		{
			std::cout << symbol;
		}
		std::cout << std::endl;
	}

	static void ClearScreen()
	{
#if defined(_WIN32) || defined(_WIN64)
		system("cls");
#else
		system("clear");
#endif
	}



	static std::string GetStringLine(const std::string& message = "")
	{
		if (message != "")
		{
			std::cout << "" << message << std::endl;
		}

		std::string choice;
		std::cout << std::endl << ">> ";
		std::getline(std::cin, choice);
		std::cout << std::endl;
		return choice;
	}



	static void Pause()
	{
#if defined(_WIN32) || defined (_WIN64) || defined (_CYGWIN)
		system("pause");
#else
       std::cout << "Press ENTER to continue..." << std::endl;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
#endif
	}



};
class stringUtil
{
public:
	template <typename T>
	static std::string ToString(const T& value);
	static int StringToInt(const std::string& str);
	static std::string ToUpper(const std::string& val);
	static std::string ToLower(const std::string& val);
	std::string ColumnText(int colWidth, const std::string& text);
	


};

template <typename T>
std::string stringUtil::ToString(const T& value)

{
    std::stringstream ss;
	ss << value;
	return ss.str();
}

inline int stringUtil::StringToInt(const std::string& str)

{
	std::istringstream ss(str);
	int val;
	ss >> val;
	if (!(ss >> val)) { // check for invalid characters
		return -1;
	}

	return val;
}

inline std::string stringUtil::ToUpper(const std::string& val)

{
	std::string upper = "";
	for (unsigned int i = 0; i < val.size(); i++)
	{
		upper += static_cast<char>(
			toupper(static_cast<unsigned char>(val[i])));
	}
	return upper;
}

inline std::string stringUtil::ToLower(const std::string& val)

{
	std::string upper = "";
	for (unsigned int i = 0; i < val.size(); i++)
	{
		upper += static_cast<char>(
			tolower(static_cast<unsigned char>(val[i])));
	}
	return upper;
}

inline std::string stringUtil::ColumnText(int colWidth, const std::string& text)

{
	std::string adjusted = text;
	for (int i = 0; i < colWidth - text.size(); i++)
	{
		adjusted += " ";
	}
	return adjusted;
}


#endif 




































