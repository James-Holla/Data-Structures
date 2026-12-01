/**********************************************************************************
* Author:			James Holland
* Filename:			Cell.h
* Date Created:		1/17/26
**********************************************************************************/
#ifndef CELL_H
#define CELL_H
#include "Array2D.h"

enum m_state // enum states inside of class
{
	Covered,
	Number,
	Blank,
	Bomb,
	Marked
};

/************************************************************************
* Class: Cell
*
* Purpose: This class is used as the building blocks for the game of Minesweeper
*
* Manager functions:
* Cell ( )
* Cell (const Cell & copy)
* Cell (Cell && copy) noexcept
* operator = (const Cell & rhs)
* operator = (Cell && rhs) noexcept
* ~Cell ( )
*
* Methods:
* setState ( m_state status )
*	-> Used to assign given cells one of 5 different statuses they may be (Covered, Number, Blank, Bomb, & Marked)
* getState ( )
*	-> Used to return the cells current status
* setNumber ( int number )
*	-> Used to assign a cells number (number corresponds to the number of mines adjacent to it)
* getNumber ( )
*	-> Used to return the number of mines adjacent to it
* setVisited ( bool visited )
*	-> Used for the Recursive "Flood" function inside of the Board class. If it has already been "visited" then Flood won't be called again.
* wasVisited ( )
*	-> Returns if the cell has been visited or not inside the Flood function
*************************************************************************/
class Cell
{
public:
	Cell();
	Cell(const Cell& copy);
	Cell(Cell&& copy) noexcept;
	Cell& operator=(const Cell& rhs);
	Cell& operator=(Cell&& rhs) noexcept;
	~Cell();

	void setState(m_state status);
	m_state getState();
	void setNumber(int number);
	int getNumber();
	bool wasVisited();
	void setVisited(bool visited);
private:
	m_state m_status;
	int m_number;
	bool m_visited;
};
#endif
