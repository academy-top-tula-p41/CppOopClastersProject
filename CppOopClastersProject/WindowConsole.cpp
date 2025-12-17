#include "WindowConsole.h"

void WindowConsole::BufferWindowCreate()
{
	WORD foreColor = (WORD)this->foreground;
	WORD backColor = (WORD)((int)this->background << 4);

	WORD bufferAttributes = (foreColor | backColor);

	if (this->borderStyle == BorderStyle::None)
	{
		for (int i{}; i < size.width * size.height; i++)
		{
			bufferWindow[i].Char.AsciiChar = ' ';
			bufferWindow[i].Attributes = bufferAttributes;
		}
		return;
	}

	for (int i{}; i < size.width * size.height; i++)
		bufferWindow[i].Attributes = bufferAttributes;

	int* border{ (this->borderStyle == BorderStyle::Single) ? borderSingle : borderDouble };
	
	// top line
	int index{};
	bufferWindow[index].Char.AsciiChar = border[Border::TopLeft];
	for (index = 1; index < this->size.width - 1; index++)
		bufferWindow[index].Char.AsciiChar = border[Border::Horizontal];
	bufferWindow[index++].Char.AsciiChar = border[Border::TopRight];

	// title
	if (this->title.length() > 0)
	{
		int tindex{ (this->size.width - (int)this->title.length() - 2) / 2 };
		bufferWindow[tindex++].Char.AsciiChar = ' ';
		for(char tc : this->title)
			bufferWindow[tindex++].Char.AsciiChar = tc;
		bufferWindow[tindex].Char.AsciiChar = ' ';
	}
	
	// middle lines
	for (int r{ 1 }; r < this->size.height - 1; r++)
	{
		bufferWindow[index++].Char.AsciiChar = border[Border::Vertical];
		for(int c{ 0 }; c < this->size.width - 2; c++)
			bufferWindow[index++].Char.AsciiChar = ' ';
		bufferWindow[index++].Char.AsciiChar = border[Border::Vertical];
	}

	// bottom line
	bufferWindow[index++].Char.AsciiChar = border[Border::BottomLeft];
	for (int c = 1; c < this->size.width - 1; c++)
		bufferWindow[index++].Char.AsciiChar = border[Border::Horizontal];
	bufferWindow[index++].Char.AsciiChar = border[Border::BottomRight];
}

WindowConsole::WindowConsole(Console* console)
	: WindowConsole(console, {0, 0}, {1, 1}) { }

WindowConsole::WindowConsole(Console* console, Position position, Size size)
	: console{ console }, position{ position }, size{ size }
{
	bufferSaved = new CHAR_INFO[size.width * size.height];
	bufferWindow = new CHAR_INFO[size.width * size.height];
	bufferShadowSaved = new CHAR_INFO[size.width * size.height];
}

Position& WindowConsole::WinPosition() { return this->position; }

int& WindowConsole::Row() { return this->position.row; }

int& WindowConsole::Column() { return this->position.column; }

Size WindowConsole::WinSize() const { return this->size; }

int WindowConsole::Width() const { return this->size.width; }

int WindowConsole::Height() const { return this->size.height; }

BorderStyle& WindowConsole::Style() { isModifed = true; return this->borderStyle; }

Colors& WindowConsole::Background() { isModifed = true; return this->background; }

Colors& WindowConsole::Foreground() { isModifed = true; return this->foreground; }

std::string& WindowConsole::Title() { isModifed = true; return this->title; }

bool WindowConsole::IsShow() const { return this->isShow; }

bool& WindowConsole::IsShadow() { return this->isShadow; }

void WindowConsole::Show()
{
	COORD bufferSize{ this->size.width, this->size.height };
	COORD bufferPosition{ 0, 0 };
	SMALL_RECT screenRect{
		this->position.column,
		this->position.row,
		this->position.column + this->size.width,
		this->position.row + this->size.height
	};


	bool success = ReadConsoleOutputA(
		this->console->Descriptor(),
		this->bufferSaved,
		bufferSize,
		bufferPosition,
		&screenRect);

	if (this->isShadow)
	{
		SMALL_RECT screenShadow{
			this->position.column + 2,
			this->position.row + 1,
			this->position.column + this->size.width + 2,
			this->position.row + this->size.height + 1
		};

		success = ReadConsoleOutputA(
			this->console->Descriptor(),
			this->bufferShadowSaved,
			bufferSize,
			bufferPosition,
			&screenShadow);

		CHAR_INFO* bufferShadow = new CHAR_INFO[size.width * size.height];

		WORD shadowAttributes = (WORD)(0b00000111);
		for (int i{}; i < size.width * size.height; i++)
		{
			bufferShadow[i].Char.AsciiChar = bufferShadowSaved[i].Char.AsciiChar;
			bufferShadow[i].Attributes = shadowAttributes;
		}

		success = WriteConsoleOutputA(
			this->console->Descriptor(),
			bufferShadow,
			bufferSize,
			bufferPosition,
			&screenShadow);
	}

	if (isModifed)
	{
		BufferWindowCreate();
		isModifed = false;
	}
	

	success = WriteConsoleOutputA(
		this->console->Descriptor(),
		this->bufferWindow,
		bufferSize,
		bufferPosition,
		&screenRect);
	
	this->isShow = true;
}

void WindowConsole::Hide()
{
	if (!this->isShow) return;

	COORD bufferSize{ this->size.width, this->size.height };
	COORD bufferPosition{ 0, 0 };
	SMALL_RECT screenRect{
		this->position.column,
		this->position.row,
		this->position.column + this->size.width,
		this->position.row + this->size.height };

	if (this->isShadow)
	{
		SMALL_RECT screenShadow{
			this->position.column + 2,
			this->position.row + 1,
			this->position.column + this->size.width + 2,
			this->position.row + this->size.height + 1
		};

		WriteConsoleOutputA(
			this->console->Descriptor(),
			this->bufferShadowSaved,
			bufferSize,
			bufferPosition,
			&screenShadow);
	}


	bool success = WriteConsoleOutputA(
		this->console->Descriptor(),
		this->bufferSaved,
		bufferSize,
		bufferPosition,
		&screenRect);

	this->isShow = false;

}

WindowConsole::~WindowConsole()
{
	delete[] bufferWindow;
	delete[] bufferSaved;
}
