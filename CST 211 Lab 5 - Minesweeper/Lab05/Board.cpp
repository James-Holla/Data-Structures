/**********************************************************************************
* Author:			James Holland
* Filename:			Board.cpp
* Date Created:		1/17/26
* Modifications:	1/20/26 - Completely refactored code due to technical
*							  debt accumilation
**********************************************************************************/
#include "Board.h"

Board::Board() : m_cellArray(Array2D<Cell>()), m_numBombs(0), m_touchedMine(false)
{
}

/******************************************************************************
* Purpose:
*		-> This 1-arg ctor constructs the actual board you play on
*
* Precondition:
*		-> Difficulty must be one of the qualifying chars (b/i/e)
*
* Postcondition:
*		-> The games board has been created and there are bombs to be placed!
******************************************************************************/
Board::Board(char difficulty): m_touchedMine(false)
{
	if (difficulty == 'b') // beginner (10 x 10; 10 mines)
	{
		m_cellArray.setRows(10);
		m_cellArray.setColumns(10);
		m_numBombs = 10;
	}
	else if (difficulty == 'i') // intermediate (16 x 16; 40 mines)
	{
		m_cellArray.setRows(16);
		m_cellArray.setColumns(16);
		m_numBombs = 40;
	}
	else if (difficulty == 'e')// expert (16 x 30; 100 mines)
	{
		m_cellArray.setRows(16);
		m_cellArray.setColumns(30);
		m_numBombs = 100;
	}
	else
		throw Exception("Error: Difficulty must be (b/i/e)!");
}

Board::Board(const Board& copy) : m_cellArray(copy.m_cellArray), m_numBombs(copy.m_numBombs), m_touchedMine(copy.m_touchedMine)
{
}

Board::Board(Board&& copy) noexcept : m_cellArray(copy.m_cellArray), m_numBombs(copy.m_numBombs), m_touchedMine(copy.m_touchedMine)
{
}

Board& Board::operator=(const Board& rhs)
{
	if (this != &rhs)
	{
		m_cellArray = rhs.m_cellArray;
		m_numBombs = rhs.m_numBombs;
		m_touchedMine = rhs.m_touchedMine;
	}
	return *this;
}

Board& Board::operator=(Board&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_cellArray = std::move(rhs.m_cellArray);
		m_numBombs = rhs.m_numBombs;
		m_touchedMine = rhs.m_touchedMine;
		rhs.m_cellArray = Array2D<Cell>();
		rhs.m_numBombs = 0;
		rhs.m_touchedMine = false;
	}
	return *this;
}

Board::~Board()
{
}

/******************************************************************************
* Purpose:
*		-> This setter sets the number of bombs to the necessary amount
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> The number of bombs have been set!
******************************************************************************/
void Board::setNumBombs(int numBombs)
{
	m_numBombs = numBombs;
}

/******************************************************************************
* Purpose:
*		-> This getter returns the number of bombs the board has
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> The number of bombs have been returned!
******************************************************************************/
int Board::getNumBombs() const
{
	return m_numBombs;
}

/******************************************************************************
* Purpose:
*		-> This setter sets this bool to true or false depending on if you
*		   touched a mine or not
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> The win/lose condition has been set!
******************************************************************************/
void Board::setTouchedMine(bool touched)
{
	m_touchedMine = touched;
}

/******************************************************************************
* Purpose:
*		-> This getter returns the m_touchedMine boolean
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> The win/lose condition has been returned!
******************************************************************************/
bool Board::TouchedMine() const
{
	return m_touchedMine;
}

/******************************************************************************
* Purpose:
*		-> This function recursively calls itself every time it finds another cell 
*		   that is blank. The method is to check the value of the cell and call flood if
*		   it qualifies.
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> The board has been visually opened up a little!
******************************************************************************/
void Board::Flood(int row, int col)
{
	m_cellArray[row][col].setState(Blank);
	m_cellArray[row][col].setVisited(true);
	// North West (row - 1 && col - 1)
	if (row - 1 >= 0 && col - 1 >= 0 && m_cellArray[row - 1][col - 1].getNumber() < 9)
	{
		if (m_cellArray[row - 1][col - 1].getNumber() == 0 && m_cellArray[row - 1][col - 1].wasVisited() == false)
			Flood(row - 1, col - 1); m_cellArray[row - 1][col - 1].setVisited(true);

		if (m_cellArray[row - 1][col - 1].getNumber() == 0)
			m_cellArray[row - 1][col - 1].setState(Blank);

		else if (m_cellArray[row - 1][col - 1].getNumber() >= 0)
			m_cellArray[row - 1][col - 1].setState(Number);
	}

	// North (row - 1 && col)
	if (row - 1 >= 0 && m_cellArray[row - 1][col].getNumber() < 9)
	{
		if (m_cellArray[row - 1][col].getNumber() == 0 && m_cellArray[row - 1][col].wasVisited() == false)
			Flood(row - 1, col); m_cellArray[row - 1][col].setVisited(true);

		if (m_cellArray[row - 1][col].getNumber() == 0)
			m_cellArray[row - 1][col].setState(Blank);

		else if (m_cellArray[row - 1][col].getNumber() >= 0)
			m_cellArray[row - 1][col].setState(Number);
	}

	// North East (row - 1 && col + 1)
	if (row - 1 >= 0 && col + 1 < m_cellArray.getColumns() && m_cellArray[row - 1][col + 1].getNumber() < 9)
	{
		if (m_cellArray[row - 1][col + 1].getNumber() == 0 && m_cellArray[row - 1][col + 1].wasVisited() == false)
			Flood(row - 1, col + 1); m_cellArray[row - 1][col + 1].setVisited(true);

		if (m_cellArray[row - 1][col + 1].getNumber() == 0)
			m_cellArray[row - 1][col + 1].setState(Blank);

		else if (m_cellArray[row - 1][col + 1].getNumber() >= 0)
			m_cellArray[row - 1][col + 1].setState(Number);
	}

	// West (row && col - 1)
	if (col - 1 >= 0 && m_cellArray[row][col - 1].getNumber() != 9)
	{
		if (m_cellArray[row][col - 1].getNumber() == 0 && m_cellArray[row][col - 1].wasVisited() == false)
			Flood(row, col - 1); m_cellArray[row][col - 1].setVisited(true);

		if (m_cellArray[row][col - 1].getNumber() == 0)
			m_cellArray[row][col - 1].setState(Blank);

		else if (m_cellArray[row][col - 1].getNumber() >= 0)
			m_cellArray[row][col - 1].setState(Number);
	}

	// East (row && col + 1)
	if (col + 1 < m_cellArray.getColumns() && m_cellArray[row][col + 1].getNumber() < 9)
	{
		if (m_cellArray[row][col + 1].getNumber() == 0 && m_cellArray[row][col + 1].wasVisited() == false)
			Flood(row, col + 1); m_cellArray[row][col + 1].setVisited(true);

		if (m_cellArray[row][col + 1].getNumber() == 0)
			m_cellArray[row][col + 1].setState(Blank);

		else if (m_cellArray[row][col + 1].getNumber() >= 0)
			m_cellArray[row][col + 1].setState(Number);
	}

	// South West (row + 1 && col - 1)
	if (row + 1 < m_cellArray.getRows() && col - 1 >= 0 && m_cellArray[row + 1][col - 1].getNumber() < 9)
	{
		if (m_cellArray[row + 1][col - 1].getNumber() == 0 && m_cellArray[row + 1][col - 1].wasVisited() == false)
			Flood(row + 1, col - 1); m_cellArray[row + 1][col - 1].setVisited(true);

		if (m_cellArray[row + 1][col - 1].getNumber() == 0)
			m_cellArray[row + 1][col - 1].setState(Blank);

		else if (m_cellArray[row + 1][col - 1].getNumber() >= 0)
			m_cellArray[row + 1][col - 1].setState(Number);
	}

	// South (row + 1 && col)
	if (row + 1 < m_cellArray.getRows() && m_cellArray[row + 1][col].getNumber() < 9)
	{
		if (m_cellArray[row + 1][col].getNumber() == 0 && m_cellArray[row + 1][col].wasVisited() == false)
			Flood(row + 1, col); m_cellArray[row + 1][col].setVisited(true);

		if (m_cellArray[row + 1][col].getNumber() == 0)
			m_cellArray[row + 1][col].setState(Blank);

		else if (m_cellArray[row + 1][col].getNumber() >= 0)
			m_cellArray[row + 1][col].setState(Number);
	}

	// South East (row + 1 && col + 1)
	if (row + 1 < m_cellArray.getRows() && col + 1 < m_cellArray.getColumns() && m_cellArray[row + 1][col + 1].getNumber() < 9)
	{
		if (m_cellArray[row + 1][col + 1].getNumber() == 0 && m_cellArray[row + 1][col + 1].wasVisited() == false)
			Flood(row + 1, col + 1); m_cellArray[row + 1][col + 1].setVisited(true);

		if (m_cellArray[row + 1][col + 1].getNumber() == 0)
			m_cellArray[row + 1][col + 1].setState(Blank);

		else if (m_cellArray[row + 1][col + 1].getNumber() >= 0)
			m_cellArray[row + 1][col + 1].setState(Number);
	}
}

/******************************************************************************
* Purpose:
*		-> This function randomly places mines throughout the map we created
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> The board has bombs now!
******************************************************************************/
void Board::PlaceMines(const int row, const int col)
{
	srand(time(NULL));

	int numBombs = m_numBombs;
	while (numBombs != 0)
	{
		int r = rand() % m_cellArray.getRows();
		int c = rand() % m_cellArray.getColumns();
		if (m_cellArray[r][c].getNumber() != 9)
		{
			if ((row == r && col == c) == false)
			{
				m_cellArray[r][c].setNumber(9);
				--numBombs;
				IncrementAdjacentCells(r, c);
			}
		}
	}
}

/******************************************************************************
* Purpose:
*		-> This function gets called every time a mine is placed
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> The cells on the board have numbers now!
******************************************************************************/
void Board::IncrementAdjacentCells(const int row, const int col)
{
	// North West (row - 1 && col - 1)
	if (row - 1 >= 0 && col - 1 >= 0 && m_cellArray[row - 1][col - 1].getNumber() != 9)
		m_cellArray[row - 1][col - 1].setNumber(m_cellArray[row - 1][col - 1].getNumber() + 1);

	// North (row - 1 && col)
	if (row - 1 >= 0 && m_cellArray[row - 1][col].getNumber() != 9)
		m_cellArray[row - 1][col].setNumber(m_cellArray[row - 1][col].getNumber() + 1);

	// North East (row - 1 && col + 1)
	if (row - 1 >= 0 && col + 1 < m_cellArray.getColumns() && m_cellArray[row - 1][col + 1].getNumber() != 9)
		m_cellArray[row - 1][col + 1].setNumber(m_cellArray[row - 1][col + 1].getNumber() + 1);

	// West (row && col - 1) <- Problem
	if (col - 1 >= 0 && m_cellArray[row][col - 1].getNumber() != 9)
		m_cellArray[row][col - 1].setNumber(m_cellArray[row][col - 1].getNumber() + 1);

	// East (row && col + 1) <- Problem
	if (col + 1 < m_cellArray.getColumns() && m_cellArray[row][col + 1].getNumber() != 9)
		m_cellArray[row][col + 1].setNumber(m_cellArray[row][col + 1].getNumber() + 1);

	// South West (row + 1 && col - 1) <- Problem
	if (row + 1 < m_cellArray.getRows() && col - 1 >= 0 && m_cellArray[row + 1][col - 1].getNumber() != 9)
		m_cellArray[row + 1][col - 1].setNumber(m_cellArray[row + 1][col - 1].getNumber() + 1);

	// South (row + 1 && col)
	if (row + 1 < m_cellArray.getRows() && m_cellArray[row + 1][col].getNumber() != 9)
		m_cellArray[row + 1][col].setNumber(m_cellArray[row + 1][col].getNumber() + 1);

	// South East (row + 1 && col + 1); <- Problem
	if (row + 1 < m_cellArray.getRows() && col + 1 < m_cellArray.getColumns() && m_cellArray[row + 1][col + 1].getNumber() != 9)
		m_cellArray[row + 1][col + 1].setNumber(m_cellArray[row + 1][col + 1].getNumber() + 1);

}

/******************************************************************************
* Purpose:
*		-> This function gets called every command so you have an updated view
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> You can see the map now!
******************************************************************************/
void Board::Display()
{
	cout << "    ";
	for (int i = 0; i < m_cellArray.getColumns(); ++i)
	{
		if (i < 10)
			cout << "[ " << i << "] ";
		else
			cout << "[" << i << "] ";
	}
	cout << endl;

	for (int i = 0; i < m_cellArray.getRows(); ++i)
	{
		if (i < 10)
			cout << "[ " << i << "]";
		else
			cout << "[" << i << "]";
		for (int j = 0; j < m_cellArray.getColumns(); ++j)
		{
			if (m_cellArray[i][j].getState() == Marked)
				cout << "[ !] ";

			else if (m_cellArray[i][j].getState() == Covered)
				cout << "[ ?] ";

			else if (m_cellArray[i][j].getState() == Blank || m_cellArray[i][j].getNumber() == 0)
				cout << "[  ] ";

			else if (m_cellArray[i][j].getState() == Bomb || m_cellArray[i][j].getNumber() == 9)
				cout << "\033[101m" << "[ " << char(235) << "]\033[0m "; // highlighted red (I did use ChatGPT to change the color of bombs)

			// CHATGPT CODE
			/*
			* INPUT:
			* " I'm making a minesweeper program in c++,
			* can you write me a small function that checks what the number is 
			* (i have a getNumber function that you may call by using "m_board.m_cellArray[i][j].getNumber()") 
			* and make different numbers a different color depending on how many mines there are? "
			*/
			// START OF CHAT GPT CODE
			else if (m_cellArray[i][j].getState() == Number) // Checks whether the current cell at row i, column j is in the "Number" state
			{
				std::cout << "\033[0m"; // Resets all ANSI terminal formatting (color, style, etc.) so we start clean

				int number = m_cellArray[i][j].getNumber(); // Retrieves the numeric value stored in the cell and stores it locally

				switch (number) // Chooses a text color based on the value of the number
				{
				case 1: std::cout << "\033[34m"; break; // blue
				case 2: std::cout << "\033[32m"; break; // green
				case 3: std::cout << "\033[31m"; break; // red
				case 4: std::cout << "\033[35m"; break; // magenta
				case 5: std::cout << "\033[33m"; break; // yellow
				case 6: std::cout << "\033[36m"; break; // cyan
				case 7: std::cout << "\033[37m"; break; // light gray
				case 8: std::cout << "\033[90m"; break; // dark gray
				}
				std::cout << "[ " << number << "]\033[0m "; // Prints the number inside brackets, then resets formatting again and adds a space
			}
			// END OF CHAT GPT CODE
		}
		cout << endl;
	}
}

/******************************************************************************
* Purpose:
*		-> This function gets called when you lose/win so you can see every
*		   cell
*
* Precondition:
*		-> You have to have won or lost
*
* Postcondition:
*		-> You can see the revealed map now!
******************************************************************************/
void Board::GameOverDisplay()
{
	for (int i = 0; i < m_cellArray.getRows(); ++i)
	{
		for (int j = 0; j < m_cellArray.getColumns(); ++j)
		{
			if (m_cellArray[i][j].getNumber() == 0)
				m_cellArray[i][j].setState(Blank);

			else if (0 < m_cellArray[i][j].getNumber() < 9)
				m_cellArray[i][j].setState(Number);

			else
				m_cellArray[i][j].setState(Bomb);
		}
	}
	Display();
}

/******************************************************************************
* Purpose:
*		-> This function gets called when you enter the command with just a
*		   row && column (uncovering a cell).
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> One of the cells is now uncovered!
******************************************************************************/
void Board::Uncover(int row, int col)
{
	if (m_cellArray[row][col].getState() == Marked)
	{
		cout << "You may not access a flagged cell!" << endl;
		system("pause");
	}
	else if (m_cellArray[row][col].getState() == Covered)
	{
		if (m_cellArray[row][col].getNumber() == 9)
		{
			m_touchedMine = true;
			GameOverDisplay();
		}

		else if (m_cellArray[row][col].getNumber() == 0)
			Flood(row, col);

		else if (0 < m_cellArray[row][col].getNumber() < 9)
			m_cellArray[row][col].setState(Number);
	}
}

/******************************************************************************
* Purpose:
*		-> This function gets called when you enter the command with an 'm' followed by a
*		   row && column (marking a cell).
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> One of the cells is now flagged as weary!
******************************************************************************/
void Board::Flag(int row, int col)
{
	m_cellArray[row][col].setState(Marked);
}

/******************************************************************************
* Purpose:
*		-> This function gets called when you enter the command with a 'u' followed by a
*		   row && column (unmarking a cell).
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> One of the cells is now unmarked as weary!
******************************************************************************/
void Board::Unflag(int row, int col)
{
	if (m_cellArray[row][col].getState() == Marked)
		m_cellArray[row][col].setState(Covered);
}

/******************************************************************************
* Purpose:
*		-> This function gets called when you make a command. It checks to see if you
*		   touched a mine or uncovered all of the non-mine cells
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> bool is returned to see if the game is lost or won
******************************************************************************/
bool Board::HasWonGame()
{
	bool allUncovered = true;
	for (int i = 0; i < m_cellArray.getRows(); ++i)
	{
		for (int j = 0; j < m_cellArray.getColumns(); ++j)
		{
			if (m_cellArray[i][j].getState() == Covered && m_cellArray[i][j].getNumber() != 9)
				allUncovered = false;
			else if (m_touchedMine)
				allUncovered = false;
		}
	}
	return allUncovered;
}