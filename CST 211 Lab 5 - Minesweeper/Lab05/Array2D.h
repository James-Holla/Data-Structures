/**********************************************************************************
* Author:			James Holland
* Filename:			array2D.h
* Date Created:		1/10/26
* Modifications:	1/12/26 - Completed core functionality and applied coding standard
**********************************************************************************/
#ifndef ARRAY2D_H
#define ARRAY2D_H
#include "Array.h"
#include "Row.h"

/************************************************************************
* Class: Array2D
*
* Purpose: This class creates a two-dimensional array that uses our
* Array<T> class along with our new Row<T> class to portray a 2D-array
*
* Manager functions:
* Array2D ( )
*		-> rows/columns are set to 0 and the array is default ctor'd
* Array2D (int rows, int columns)
*		-> 2-arg ctor that allocates data for the array without assigning the data yet
* Array2D (const Array2D<T> & copy)
* Array2D (Array2D<T> && copy)
* operator = (const Array2D<T> & rhs)
* operator = (Array2D<T> && rhs)
* ~Array2D ( )
*
* Methods:
* getRows ( ) const
*		-> This method returns the number of rows in the 2D array
* getColumns ( ) const
*		-> This method returns the number of columns in the 2D array
* setRows (int rows)
*		-> This method sets the number of rows in the 2D array and
*		   reallocates data accordingly
* setColumns (int columns)
*		-> This method sets the number of columns in the 2D array and
*		   reallocates data accordingly
* operator [] (int row)
*		-> returns a Row<T> object by value to allow for the dereferenced
*		   value at a certain index
* Select (int desired_row, int desired_column) const
*		-> Returns the T object that corresponds to the index indicated (used for Row<T>'s subscript operator)
*************************************************************************/
template <typename T>
class Array2D
{
public:
	Array2D();
	Array2D(int rows, int columns);
	Array2D(const Array2D<T>& copy);
	Array2D(Array2D<T>&& copy) noexcept;
	Array2D<T>& operator=(const Array2D<T>& rhs);
	Array2D<T>& operator=(Array2D<T>&& rhs) noexcept;
	~Array2D();

	int getRows() const;
	int getColumns() const;
	void setRows(int rows);
	void setColumns(int columns);
	Row<T> operator[](int row);
	T& Select(int desired_row, int desired_column) const;

private:
	Array<T> m_array; // 1D array that will act as a 2D array
	int m_rows;       // number of rows in the 2D array
	int m_columns;    // number of columns in the 2D array
};

template<typename T>
inline Array2D<T>::Array2D() : m_array(Array<T>()), m_rows(0), m_columns(0)
{
}

/**********************************************************************
* Purpose:
		-> This 2-arg ctor is used to allocate a contiguous block for the
		   2D-array
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Constructs the 2D-Array before data is inside of it
************************************************************************/
template<typename T>
inline Array2D<T>::Array2D(int rows, int columns) : m_array(Array<T>(rows* columns)), m_rows(rows), m_columns(columns)
{
}

template<typename T>
inline Array2D<T>::Array2D(const Array2D<T>& copy) : m_array(copy.m_array), m_rows(copy.m_rows), m_columns(copy.m_columns)
{
}

template<typename T>
inline Array2D<T>::Array2D(Array2D<T>&& copy) noexcept: m_array(std::move(copy.m_array)), m_rows(copy.m_rows), m_columns(copy.m_columns)
{
}

template<typename T>
inline Array2D<T>& Array2D<T>::operator=(const Array2D<T>& rhs)
{
	if (this != &rhs)
	{
		m_array = rhs.m_array;
		m_rows = rhs.m_rows;
		m_columns = rhs.m_columns;
	}
	return *this;
}

template<typename T>
inline Array2D<T>& Array2D<T>::operator=(Array2D<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_array = std::move(rhs.m_array);
		m_rows = rhs.m_rows;
		m_columns = rhs.m_columns;
	}
	return *this;
}

template<typename T>
inline Array2D<T>::~Array2D()
{
	m_columns = 0;
	m_rows = 0;
}

/**********************************************************************
* Purpose:
		-> This function returns the number of rows inside the array
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Returns m_rows
************************************************************************/
template<typename T>
inline int Array2D<T>::getRows() const
{
	return m_rows;
}

/**********************************************************************
* Purpose:
		-> This function returns the number of columns inside the array
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Returns m_columns
************************************************************************/
template<typename T>
inline int Array2D<T>::getColumns() const
{
	return m_columns;
}

/**********************************************************************
* Purpose:
*		-> This function sets the number of rows inside the array.
*		   Allocation also happens since the index of the numbers change.
*
* Precondition:
*		-> The integer passed in must be positive
*
* Postcondition:
*		-> Manipulates the 2D-array into the new structure
************************************************************************/
template<typename T>
inline void Array2D<T>::setRows(int rows)
{
	if (rows < 0)
		throw Exception("Error: Rows must not be negative.");

	Array<T> temp(m_columns * rows); // temp array used to allocate the correct space before storing the actual data

	for (int i = 0; i < rows && i < m_rows; ++i) // iteration through rows
	{
		for (int j = 0; j < m_columns; ++j) // iteration through columns
			temp[i * m_columns + j] = m_array[i * m_columns + j]; // m_array assigning the data to the new data locations
	}

	m_array = temp;
	m_rows = rows;
}

/**********************************************************************
* Purpose:
*		-> This function sets the number of columns inside the array.
*		   Allocation also happens since the index of the numbers change.
*
* Precondition:
*		-> The integer passed in must be positive
*
* Postcondition:
*		-> Manipulates the 2D-array into the new structure
************************************************************************/
template<typename T>
inline void Array2D<T>::setColumns(int columns)
{
	if (columns < 0)
		throw Exception("Error: Columns must not be negative.");

	Array<T> temp(m_rows * columns); // temp array used to allocate the correct space before storing the actual data

	for (int i = 0; i < m_rows; ++i) // iteration through rows
	{
		for (int j = 0; j < m_columns && j < columns; ++j) // iteration through columns
			temp[i * columns + j] = m_array[i * m_columns + j]; // m_array assigning the data to the new data locations
	}

	m_array = temp;
	m_columns = columns;
}

/**********************************************************************
* Purpose:
*		-> This subscript returns a local Row<T> object that returns
*		   that object by value
*
* Precondition:
*		-> The integer passed in must be positive and may not exceed
*		   m_rows in size
*
* Postcondition:
*		-> Starts the dereference process to locate the T& object
************************************************************************/
template<typename T>
inline Row<T> Array2D<T>::operator[](int row)
{
	if (row < 0 || row >= m_rows)
		throw Exception("Error: Row may not be less than zero nor greater than or equal to current row amount.");

	return Row<T>(*this, row);
}

/**********************************************************************
* Purpose:
*		-> This subscript returns a T& object that was stored inside
*		   the 2D-array
*
* Precondition:
*		-> The integers given must not be negative nor may they exceed
*		   the outlined index from the data members
*
* Postcondition:
*		-> Returns the data the Row<T> subscript operator needs in order
*		   to dereference
************************************************************************/
template<typename T>
inline T& Array2D<T>::Select(int desired_row, int desired_column) const
{
	if (desired_row < 0 || desired_column < 0 || desired_row >= m_rows || desired_column >= m_columns)
		throw Exception("Error: Rows nor Columns may be negative. Alternatively, Rows nor Columns may equal or exceed the Arrays' Rows and Columns.");

	return m_array[desired_row * m_columns + desired_column];
}

#endif