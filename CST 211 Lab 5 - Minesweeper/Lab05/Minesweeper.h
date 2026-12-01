/**********************************************************************************
* Author:			James Holland
* Filename:			Minesweeper.h
* Date Created:		1/17/26
* Modifications:	1/20/26 - Completely refactored code due to technical
*							  debt accumilation
**********************************************************************************/
#ifndef MINESWEEPER_H
#define MINESWEEPER_H
#include "Board.h"

// The include after this comment was used by ChatGPT, 
// inputs are given in the Minesweeper cpp && Board cpp file where necessary
#include <regex>

/************************************************************************
* Class: Minesweeper
*
* Purpose: This class is used as the "input processor" of the entire game of Minesweeper
*
* Manager functions:
* Minesweeper ( )
* Minesweeper (const Minesweeper & copy)
* Minesweeper (Minesweeper && copy) noexcept
* operator = (const Minesweeper & rhs)
* operator = (Minesweeper && rhs) noexcept
* ~Minesweeper ( )
*
* Methods:
* Run ( )
*	-> This function is a conditional while loop that allows you to actually
*	   play the game of minesweeper
* 
* ParseInput ( const std::string & input )
*	-> This function takes in a string command and parses it so it can 
*	   translate your text into actual commands for Minesweeper
*************************************************************************/
class Minesweeper
{
public:
	Minesweeper();
	Minesweeper(const Minesweeper& copy);
	Minesweeper(Minesweeper&& copy) noexcept;
	Minesweeper& operator=(const Minesweeper& rhs);
	Minesweeper& operator=(Minesweeper&& rhs) noexcept;
	~Minesweeper();

	void Run();
	void ParseInput(const std::string& input);

private:
	Board m_board;
};

#endif
