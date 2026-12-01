/**********************************************************************************
* Author:			James Holland
* Filename:			Board.h
* Date Created:		1/17/26
* Modifications:	1/20/26 - Completely refactored code due to technical
*							  debt accumilation
**********************************************************************************/
#ifndef BOARD_H
#define BOARD_H
#include "Cell.h"
using std::srand;
using std::cin;
/************************************************************************
* Class: Board
*
* Purpose: This class is used as the container of Cell objects while also being
*		   the logic behind the game of Minesweeper.
*
* Manager functions:
* Board ( )
* Board ( char difficulty )
*	-> This 1-arg ctor is used to determine how many mines there will be along with the length and width of the game
* Board (const Board & copy)
* Board (Board && copy) noexcept
* operator = (const Board & rhs)
* operator = (Board && rhs) noexcept
* ~Board ( )
*
* Methods:
* setNumBombs ( int numBombs )
*	-> This setter is mainly used in the 1-arg ctor to correctly build the Minesweeper map
* 
* int getNumBombs ( ) const
*	-> This getter returns the number of bombs on the map
* 
* setTouchedMine ( bool touched )
*	-> This is the lose condition and will be set to true if you reveal a bomb
* 
* bool TouchedMine ( ) const
*	-> This is a win condition; TouchedMine must be false in order to win
* 
* Flood ( const int row, const int col )
*	->	This is a recursive function that starts as a cell and
*		it calls itself every time another blank cell has been found (reveals all blank cells in an area)
* 
* PlaceMines ( const int row, const int col )
*	->	This function is used to create the map and place the mines randomly throughout the map
* 
* IncrementAdjacentCells ( const int row, const int col )
*	->	This function is called in the PlaceMines function so the cells around it increment their numbers
* 
* Display ( )
*	->	This function is called in the Run ( ) function inside of Minesweeper cpp. Used to actually see the game
* 
* GameOverDisplay ( )
*	->	This function is called when you win or lose so the entire board is visible
* 
* Uncover ( const int row, const int col )
*	->	This function is called every time you enter a command to reveal a cell
* 
* Flag ( const int row, const int col )
*	-> This function is called every time you enter a command 'm' to mark a cell with '!'
* 
* Unflag ( const int row, const int col )
*	-> This function is used to undo the Flag ( ) function to go back to '?'
* 
* bool HasWonGame ( )
*	-> This function is used to check to see if you revealed all of the cells or touched a mine
*************************************************************************/
class Board
{
public:
	Board();
	Board(char difficulty);
	Board(const Board& copy);
	Board(Board&& copy) noexcept;
	Board& operator=(const Board& rhs);
	Board& operator=(Board&& rhs) noexcept;
	~Board();

	void setNumBombs(int numBombs);
	int getNumBombs() const;
	void setTouchedMine(bool touched);
	bool TouchedMine() const;

	void Flood(const int row, const int col);
	void PlaceMines(const int row, const int col);
	void IncrementAdjacentCells(const int row, const int col);
	void Display();
	void GameOverDisplay();
	void Uncover(const int row, const int col);
	void Flag(const int row, const int col);
	void Unflag(const int row, const int col);
	bool HasWonGame();

private:
	Array2D<Cell> m_cellArray;
	int m_numBombs;
	bool m_touchedMine;
};

#endif
