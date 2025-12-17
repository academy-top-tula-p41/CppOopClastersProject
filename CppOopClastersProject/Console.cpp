#include "Console.h"

Console::Console(std::string title)
{
	this->descriptor = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTitleA(title.c_str());
}

HANDLE& Console::Descriptor()
{
	return descriptor;
}

void Console::Clear()
{
	std::system("cls");
}

void Console::CursorPosition(Position position)
{
	coordinate.X = position.column;
	coordinate.Y = position.row;
	SetConsoleCursorPosition(descriptor, coordinate);
}

void Console::Write(std::string message)
{
	LPDWORD writted{};
	WriteConsoleA(descriptor, message.c_str(), message.length(), writted, nullptr);
}

void Console::Write(char symbol)
{
	this->Write(std::string(1, symbol));
}

void Console::WritePosition(Position position, std::string message)
{
	this->CursorPosition(position);
	this->Write(message);
}

void Console::WritePosition(Position position, char symbol)
{
	this->WritePosition(position, std::string(1, symbol));
}

int Console::GetChar()
{
	int key{ _getch() };
	if (key == 0 || key == 0xE0)
		key = _getch();
	return key;
}

int Console::KeyPressed()
{
	return _kbhit();
}

void Console::Foreground(Colors color)
{
	CONSOLE_SCREEN_BUFFER_INFO info{};
	GetConsoleScreenBufferInfo(this->descriptor, &info);
	byte backColor = info.wAttributes & (0b1111 << 4);
	byte foreColor = (int)color;
	SetConsoleTextAttribute(this->descriptor, foreColor | backColor);
}

void Console::Background(Colors color)
{
	CONSOLE_SCREEN_BUFFER_INFO info{};
	GetConsoleScreenBufferInfo(this->descriptor, &info);
	byte foreColor = info.wAttributes & 0b1111;
	byte backColor = (int)color << 4;
	SetConsoleTextAttribute(this->descriptor, foreColor | backColor);
}

void Console::Rectangle(Position position, Size size, Colors color)
{
	CHAR_INFO* bufferRect = new CHAR_INFO[size.width * size.height];
	COORD bufferSize{ size.width, size.height };
	COORD bufferPosition{ 0, 0 };
	SMALL_RECT screenRect{
		position.column,
		position.row,
		position.column + size.width,
		position.row + size.height
	};

	CONSOLE_SCREEN_BUFFER_INFO info{};
	GetConsoleScreenBufferInfo(this->descriptor, &info);
	
	WORD wAttributes{ info.wAttributes };

	byte foreColor = info.wAttributes & 0b1111;
	byte backColor = (byte)color << 4;

	WORD bufferAttributes = ((WORD)foreColor | (WORD)backColor);

	for (int i{}; i < size.width * size.height; i++)
	{
		bufferRect[i].Char.UnicodeChar = ' ';
		bufferRect[i].Attributes = bufferAttributes;
	}

	bool isSuccess = WriteConsoleOutput(
		this->descriptor,
		bufferRect,
		bufferSize,
		bufferPosition,
		&screenRect);
}
