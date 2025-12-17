#pragma once
#include "Console.h"

enum class KeyCode
{
	ArrowUp = 72,
	ArrowRight = 77,
	ArrayDown = 80,
	ArrayLeft = 75,

	Enter = 13,
	Esc = 27,
	Space = 32,

	F1 = 59,
	F2 = 60,
	F3 = 61
};

enum Border
{
	TopLeft,
	TopCenter,
	TopRight,
	MiddleLeft,
	MiddleCenter,
	MiddleRight,
	BottomLeft,
	BottomCenter,
	BottomRight,
	Horizontal,
	Vertical,
	Cross = 4
};

enum class BorderStyle
{
	None,
	Single,
	Double
};

class WindowConsole
{
protected:
	Console* console{};

	Position position{};
	Size size{};

	BorderStyle borderStyle{};

	Colors background{ Colors::Black };
	Colors foreground{ Colors::White };

	std::string title{ "" };

	bool isShow{};
	bool isModifed{ true };
	bool isShadow{};

	CHAR_INFO* bufferSaved;
	CHAR_INFO* bufferShadowSaved;
	CHAR_INFO* bufferWindow;

	void BufferWindowCreate();

	int borderSingle[11]{ 218, 194, 191, 195, 197, 180, 192, 193, 217, 196, 179 };
	int borderDouble[11]{ 201, 203, 187, 204, 206, 185, 200, 202, 188, 205, 186 };

public:
	WindowConsole(Console* console);
	WindowConsole(Console* console, Position position, Size size);

	Position& WinPosition();
	int& Row();
	int& Column();

	Size WinSize() const;
	int Width() const;
	int Height() const;

	BorderStyle& Style();

	Colors& Background();
	Colors& Foreground();

	std::string& Title();

	bool IsShow() const;
	bool& IsShadow();

	virtual void Show();
	virtual void Hide();

	virtual ~WindowConsole();
};

