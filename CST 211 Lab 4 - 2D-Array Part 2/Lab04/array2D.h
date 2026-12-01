/**********************************************************************************
* Author:			James Holland
* Filename:			array2D.h
* Date Created:		1/10/26
* Modifications:	1/12/26 - Completed core functionality and applied coding standard for lab 3
*					1/12/26 - Started the modification process since m_array became a T** instead of an Array<T> object
*					1/13/26 - Completed core functionality and applied coding standard
**********************************************************************************/
#ifndef ARRAY2D_H
#define ARRAY2D_H
#include "row.h"
/************************************************************************
* Class: Array2D
*
* Purpose: This class creates a two-dimensional array that uses a T** object
* with our new Row<T> class to Create a 2D-Array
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
	Array2D(Array2D<T>&& copy);
	Array2D<T>& operator=(const Array2D<T>& rhs);
	Array2D<T>& operator=(Array2D<T>&& rhs);
	~Array2D();

	int getRows() const;
	int getColumns() const;
	void setRows(int rows);
	void setColumns(int columns);
	Row<T> operator[](int row);
	T& Select(int desired_row, int desired_column) const;

private:
	T** m_array;	  // A T pointer that points to T pointers
	int m_rows;       // number of rows in the 2D array
	int m_columns;    // number of columns in the 2D array
};

template<typename T>
inline Array2D<T>::Array2D() : m_array(nullptr), m_rows(0), m_columns(0)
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
inline Array2D<T>::Array2D(int rows, int columns) : m_array(nullptr), m_rows(rows), m_columns(columns)
{
	m_array = new T * [rows];
	for (int i = 0; i < rows; ++i)
		m_array[i] = new T[columns];
}

template<typename T>
inline Array2D<T>::Array2D(const Array2D<T>& copy) : m_array(nullptr), m_rows(copy.m_rows), m_columns(copy.m_columns)
{
	m_array = new T*[copy.m_rows];

	for (int i = 0; i < copy.m_rows; ++i)
		m_array[i] = new T[copy.m_columns];

	for (int i = 0; i < copy.m_rows; ++i)
		for (int j = 0; j < copy.m_columns; ++j)
			m_array[i][j] = copy.m_array[i][j];
}

template<typename T>
inline Array2D<T>::Array2D(Array2D<T>&& copy) : m_array(std::move(copy.m_array)), m_rows(copy.m_rows), m_columns(copy.m_columns)
{
	copy.m_array = nullptr;
}

template<typename T>
inline Array2D<T>& Array2D<T>::operator=(const Array2D<T>& rhs)
{
	if (this != &rhs)
	{
		for (int i = 0; i < m_rows; ++i)
			delete[] m_array[i];
		delete[] m_array;

		m_array = new T * [rhs.m_rows];
		for (int i = 0; i < rhs.m_rows; ++i)
			m_array[i] = new T[rhs.m_columns];

		for (int i = 0; i < rhs.m_rows; ++i)
			for (int j = 0; j < rhs.m_columns; ++j)
				m_array[i][j] = rhs.m_array[i][j];

		m_rows = rhs.m_rows;
		m_columns = rhs.m_columns;
	}
	return *this;
}

template<typename T>
inline Array2D<T>& Array2D<T>::operator=(Array2D<T>&& rhs)
{
	if (this != &rhs)
	{
		for (int i = 0; i < m_rows; ++i)
			delete[] m_array[i];
		delete[] m_array;

		m_array = std::move(rhs.m_array);
		m_rows = rhs.m_rows;
		m_columns = rhs.m_columns;
		rhs.m_array = nullptr;
	}
	return *this;
}

template<typename T>
inline Array2D<T>::~Array2D()
{
	static int delCount = 0;

	for (int i = 0; i < m_rows; ++i)
		delete[] m_array[i];
	delete[] m_array;
	m_array = nullptr;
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
*		-> This function returns the number of columns inside the array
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

	T** temp = new T*[rows]; // temp array used to allocate the correct space before storing the actual data
	for (int i = 0; i < rows; ++i)
		temp[i] = new T[m_columns];

	for (int i = 0; i < rows && i < m_rows; ++i)
		for (int j = 0; j < m_columns; ++j)
			temp[i][j] = m_array[i][j];

	for (int i = 0; i < m_rows; ++i)
		delete[] m_array[i];
	delete[] m_array;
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
		throw Exception("Error: Rows must not be negative.");

	T** temp = new T *[m_rows]; // temp array used to allocate the correct space before storing the actual data
	for (int i = 0; i < m_rows; ++i)
		temp[i] = new T[columns];

	for (int i = 0; i < m_rows; ++i)
		for (int j = 0; j < columns && j < m_columns; ++j)
			temp[i][j] = m_array[i][j];

	for (int i = 0; i < m_rows; ++i)
		delete[] m_array[i];
	delete[] m_array;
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

	return m_array[desired_row][desired_column];
}

#endif