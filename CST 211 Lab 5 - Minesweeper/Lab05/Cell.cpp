/**********************************************************************************
* Author:			James Holland
* Filename:			Cell.cpp
* Date Created:		1/17/26
* Modifications:	1/20/26 - Applied all coding standards
**********************************************************************************/
#include "Cell.h"

Cell::Cell(): m_number(0), m_status(Covered), m_visited(false)
{
}

Cell::Cell(const Cell& copy): m_status(copy.m_status), m_number(copy.m_number), m_visited(copy.m_visited)
{
}

Cell::Cell(Cell&& copy) noexcept: m_status(copy.m_status), m_number(copy.m_number), m_visited(copy.m_visited)
{
}

Cell& Cell::operator=(const Cell& rhs)
{
	if (this != &rhs)
	{
		m_status = rhs.m_status;
		m_number = rhs.m_number;
		m_visited = rhs.m_visited;
	}
	return *this;
}

Cell& Cell::operator=(Cell&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_status = rhs.m_status;
		m_number = rhs.m_number;
		m_visited = rhs.m_visited;
		rhs.m_status = Blank;
		rhs.m_number = 0;
		rhs.m_visited = false;
	}
	return *this;
}

Cell::~Cell()
{
}

/******************************************************************************
* Purpose:
*		-> This setter modifies the status of the current cell
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> The cells status has been changed!
******************************************************************************/
void Cell::setState(m_state status)
{
	m_status = status;
}

/******************************************************************************
* Purpose:
*		-> This getter returns the current state of a cell
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Returns one of the enum values
******************************************************************************/
m_state Cell::getState()
{
	return m_status;
}

/******************************************************************************
* Purpose:
*		-> This setter sets the number of mines that are adjacent to the cell
*		   or it makes the cell a mine by saying its number is 9.
*
* Precondition:
*		-> The number must never be below 0
*
* Postcondition:
*		-> The number of adjacent bombs is now set
******************************************************************************/
void Cell::setNumber(int number)
{
	if (number < 0)
		throw Exception("Error: the number of bombs may never be less than zero");
	m_number = number;
}

/******************************************************************************
* Purpose:
*		-> This getter returns what the cell is
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Returns the number of adjacent bombs
******************************************************************************/
int Cell::getNumber()
{
	return m_number;
}

/******************************************************************************
* Purpose:
*		-> This getter returns if we've already called flood on this cell
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Returns a boolean
******************************************************************************/
bool Cell::wasVisited()
{
	return m_visited;
}

/******************************************************************************
* Purpose:
*		-> This setter gets set to true if Flood has already been called on this
*		   Cell
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Stack overflow won't happen anymore
******************************************************************************/
void Cell::setVisited(bool visited)
{
	m_visited = visited;
}
