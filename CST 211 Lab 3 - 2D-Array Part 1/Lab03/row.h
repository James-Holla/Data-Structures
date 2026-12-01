/**********************************************************************************
* Author:			James Holland
* Filename:			row.h
* Date Created:		1/10/26
* Modifications:	1/12/26 - Completed core functionality and applied coding standard
**********************************************************************************/
#ifndef ROW_H
#define ROW_H
#include "exception.h"

template <typename U>
class Array2D;

/************************************************************************
* Class: Row
*
* Purpose: This class is used as a tool for the Array2D class (helps dereference T item with two subscripts)
*
* Manager functions:
* Row (Array<T>& array2D, int row)
*		-> 2-arg ctor that initializes a Row object to a referenced 2D-array and a desired row
* ~Row()
*
* Method:
* operator [ ] (int column) const
*		-> This subscript operator is used to allow dereferences of the Array2D<T> 
*		   objects when being accessed like so: array2D[3][5];
* 
*************************************************************************/
template <typename T>
class Row
{
public:
	T& operator[](int column) const;
	Row(Array2D<T>& array2D, int row);
	~Row() = default;

private:
	Array2D<T>& m_array2D; // private data member initialized by ref to manipulate the 2D array
	int m_row; // private data member used to track the desired row for Array2D<T> class
};

/**********************************************************************
* Purpose:
*		-> This is a 2-arg ctor that initializes both data members to allow
*		   array manipulation
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Both data members become initialized
************************************************************************/
template<typename T>
inline Row<T>::Row(Array2D<T>& array2D, int row): m_array2D(array2D), m_row(row)
{
}

/**********************************************************************
* Purpose: 
		-> This function returns a function call to dereference the value
*		   located at a specific index
*
* Precondition:
*		-> column may not be negative nor exceed the index of the member variable
*		   m_columns
*
* Postcondition:
*		-> Returns a function call, Array2D::Select(), in which it will
*		   locate the value of the T& and return that value
************************************************************************/
template<typename T>
inline T& Row<T>::operator[](int column) const
{
	if (column < 0 || column >= m_array2D.getColumns())
		throw Exception("Error: Column may not be less than zero. Alternatively, Column may not equal or exceed legal accessibility.");

	return m_array2D.Select(m_row, column);
}

#endif