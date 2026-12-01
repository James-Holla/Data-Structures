#define _CRTDBG_MAP_ALLOC
#include "Minesweeper.h"
#include <crtdbg.h>

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	Minesweeper minesweeper;
	try
	{
		minesweeper.Run();
	}
	catch (Exception ex)
	{
		cout << ex.getMessage();
	}

	return 0;
}