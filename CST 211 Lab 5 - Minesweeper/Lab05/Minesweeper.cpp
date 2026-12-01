/**********************************************************************************
* Author:			James Holland
* Filename:			Minesweeper.cpp
* Date Created:		1/17/26
* Modifications:	1/20/26 - Completely refactored code due to technical
*							  debt accumilation
**********************************************************************************/
#include "Minesweeper.h"

Minesweeper::Minesweeper(): m_board(Board())
{
}

Minesweeper::Minesweeper(const Minesweeper& copy): m_board(copy.m_board)
{
}

Minesweeper::Minesweeper(Minesweeper&& copy) noexcept: m_board(copy.m_board)
{
}

Minesweeper& Minesweeper::operator=(const Minesweeper& rhs)
{
	if (this != &rhs)
	{
		m_board = rhs.m_board;
	}
	return *this;
}

Minesweeper& Minesweeper::operator=(Minesweeper&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_board = rhs.m_board;
	}
	return *this;
}

Minesweeper::~Minesweeper()
{
}

/******************************************************************************
* Purpose:
*		-> This function gets called when you first start the game of Minesweeper.
*		   this starts all of the functionality
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Game is now running!
******************************************************************************/
void Minesweeper::Run()
{
	bool gameOver = false;
	char cmd = '\0';
	std::string input = "";

	cout << "Select Difficulty (b/i/e): ";
	cin >> cmd;
	m_board = Board(cmd);
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // I took this from google
	

	while (!m_board.HasWonGame() && !m_board.TouchedMine())
	{
		system("cls");
		m_board.Display();
		cout << "Input Move: ";
		getline(cin, input);
		ParseInput(input);
	}
	system("cls");

	if (m_board.TouchedMine())
		cout << "You touched a mine! Try Again!!" << endl;
	else
		cout << "You Won the Game! Play again sometime!!" << endl;

	m_board.GameOverDisplay();
}

/******************************************************************************
* Purpose:
*		-> This function gets called when you enter a command and it needs to be 
*		   parsed. The parsing allows your command to be read by the code
*		   and it will do what you tell it to.
*
* Precondition:
*		-> The input must follow the strict input
*
* Postcondition:
*		-> You can now control the game!
******************************************************************************/
void Minesweeper::ParseInput(const std::string& input)
{
	// CHAT GPT PARSE FUNCTION
	/*
	* INPUT:
	* " in c++ i need a regular expression to validate an input in the form of:
	* command, space, row, comma, space, column
	* The commands will be m and u for mark and unmark.
	* For example: m 0, 1
	* But, I also want to allow the command row, comma, space, col for uncovering a cell "
	*/
	// start of chat gpt code
	std::regex inputRegex(R"(^(?:([mu])\s)?(\d+),\s(\d+)$)");
	std::smatch matches;

	if (!std::regex_match(input, matches, inputRegex))
	{
		std::cout << "Invalid input\n";
		return;
	}

	char command = matches[1].matched ? matches[1].str()[0] : 'c'; // c = uncover
	int row = std::stoi(matches[2]);
	int col = std::stoi(matches[3]);
	
	// end of chat gpt code

	// End of Parse input and start of actual cell manipulation
	static bool firstMove = true;

	if (firstMove && command == 'c')
	{
		firstMove = false;
		m_board.PlaceMines(row, col);
		m_board.Uncover(row, col);
	}

	else if (command == 'c')
		m_board.Uncover(row, col);

	else if (command == 'm')
		m_board.Flag(row, col);

	else if (command == 'u')
		m_board.Unflag(row, col);
}
