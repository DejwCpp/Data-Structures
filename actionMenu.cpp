#include "actionMenu.h"
#include <Windows.h>
#include <iostream>
#include <conio.h>

void SetCursor(int x, int y) {
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}


void SetCursorVisibility(bool visible) {
	HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_CURSOR_INFO info;
	info.dwSize = 10;
	info.bVisible = visible;

	SetConsoleCursorInfo(consoleHandle, &info);
}


void ClearArena(int startY, int stopY) {
	for (int y = startY; y <= stopY; y++) {
		SetCursor(0, y);
		std::cout << "                                                            ";
	}
}


int ChooseAction(const char* text, const char* option[], const int N, const int topMargin)
{
	SetCursorVisibility(false);

	int chosenOpt = 0;
	int key;

	while (true)
	{
		SetCursor(0, topMargin);

		std::cout << text << '\n';

		for (int i = 0; i < N; i++)
		{
			if (i == chosenOpt)
			{
				// red color
				std::cout << "\033[91m";

				std::cout << "->" << option[i] << '\n';

				// Default color
				std::cout << "\033[0m";
			}
			else
			{
				std::cout << "  " << option[i] << '\n';
			}
		}

		key = _getch();

		if (key == 224 || key == 0) {
			key = _getch();

			if (key == 72) { // 72 = arrow up
				chosenOpt--;
				if (chosenOpt < 0) chosenOpt = 0;
			}
			else if (key == 80) { // 80 = arrow down
				chosenOpt++;
				if (chosenOpt >= N) chosenOpt = N - 1;
			}
		}
		else if (key == 13) { // 13 = ENTER
			break;
		}
	}
	std::cout << '\n';

	return chosenOpt;
}