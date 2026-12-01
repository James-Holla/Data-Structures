/**********************************************************************************
* Author:			James Holland
* Filename:			array.h
* Date Created:		1/5/26
* Modifications:	1/5/26 - Implemented class definition and function definitions
*					1/6/26 - Fixed the memory leaks and capitalization issues
**********************************************************************************/
#ifndef ARRAY_H
#define ARRAY_H
#include "exception.h"
/******************************************************************************
* Class: Array
*
* Purpose: This class creates a dynamic one-dimensional array that can be
* started at any index.
*
* Manager functions:
* Array ( )
* The default size is zero and the base is zero.
* Array (int length, int start_index = 0)
* Creates an appropriate sized array with the starting index
* either zero or the supplied starting value.
* Array (const Array & copy)
* operator = (const Array & copy)
* ~Array()
*
* Methods:
* operator [ ] (int index)
* getStartIndex - returns an int in relation to the data member m_start_index
* setStartIndex (int start_index) - sets m_start_index to start_index param.
* getLength - returns an int in relation to the length of the array
* setLength (int length) - sets m_length to length param.
*******************************************************************************/

template <typename T>
class Array
{
public:
	Array();
	Array(int length, int start_index = 0);
	Array(const Array<T>& copy);
	Array(Array&& copy) noexcept;
	Array<T>& operator=(const Array<T>& rhs);
	Array<T>& operator=(Array<T>&& rhs) noexcept;
	~Array();
	T& operator[](int index);
	int getStartIndex();
	void setStartIndex(int start_index);
	int getLength();
	void setLength(int length);

private:
	T* m_array;
	int m_start_index;
	int m_length;
};

/******************************************************************************
* Purpose: This function default constructs the Array object
*
* Precondition:
			Must be instantiated before it is called
*
* Postcondition:
*			The Array object is created and able to be modified until dtored!
******************************************************************************/
template<typename T>
inline Array<T>::Array() : m_array(nullptr), m_start_index(0), m_length(0)
{
}

/******************************************************************************
* Purpose: This function constructs the Array object using two arguments
*		   (int length && int start_index)
*
* Precondition:
			Must be assigned using specific way and length must not be negative:
			(Array<int> twoArg = (8, 1))
*
* Postcondition:
*			The Array object is created and able to be modified until dtored!
******************************************************************************/
template<typename T>
inline Array<T>::Array(int length, int start_index) : m_length(length), m_start_index(start_index)
{
	m_array = new T[length];
}

/******************************************************************************
* Purpose: This function copy constructs an Array object using another
*		   Array object or T*
*
* Precondition:
*			Must be assigned using an Array or T* object:
*			Array<int> copy; // fires default ctor
*			Array<int> copier = copy; // fires copy ctor
*
* Postcondition:
*			The Array object is created and able to be modified until dtored!
******************************************************************************/
template<typename T>
inline Array<T>::Array(const Array<T>& copy) : m_length(copy.m_length), m_start_index(copy.m_start_index)
{
	m_array = new T[copy.m_length];
	for (int i = 0; i < copy.m_length; ++i)
	{
		m_array[i] = copy.m_array[i];
	}
}

/******************************************************************************
* Purpose: This function move constructs an Array object using another
*		   Array object (in turn nulling the rhs object)
*
* Precondition:
*			Must be assigned using an Array:
*			Array<int> copy; // fires default ctor
*			Array<int> copier = std::move(copy); // fires move ctor
*
* Postcondition:
*			The Array object is created and able to be modified until dtored!
******************************************************************************/
template<typename T>
inline Array<T>::Array(Array&& copy) noexcept : m_array(move(copy.m_array)), m_length(copy.m_length), m_start_index(copy.m_start_index)
{
	copy.m_array = nullptr;
}

/******************************************************************************
* Purpose: This function assigns an Array object to another Array object
*
* Precondition:
*			Must be assigned using another Array:
*			Array<int> copy; // fires default ctor
*			Array<int> copier; // fires move ctor
*			copy = copier; // fires copy =
*
* Postcondition:
*			The Array object is assigned and able to be modified until dtored!
******************************************************************************/
template<typename T>
inline Array<T>& Array<T>::operator=(const Array<T>& rhs)
{
	if (this != &rhs)
	{
		delete[] m_array;
		m_array = new T[rhs.m_length];
		for (int i = 0; i < rhs.m_length; ++i)
		{
			m_array[i] = rhs.m_array[i];
		}
		m_length = rhs.m_length;
		m_start_index = rhs.m_start_index;
	}
	return *this;
}

/******************************************************************************
* Purpose: This function move assigns an Array object to another Array object
*
* Precondition:
*			Must be assigned using another Array:
*			Array<int> copy; // fires default ctor
*			Array<int> copier; // fires move ctor
*			copy = std::move(copier); // fires move op =
*			(in turn nulling the rhs object (copier))
*
* Postcondition:
*			The Array object is assigned and able to be modified until dtored!
******************************************************************************/
template<typename T>
inline Array<T>& Array<T>::operator=(Array<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		delete[] m_array;
		m_array = move(rhs.m_array);
		m_length = rhs.m_length;
		m_start_index = rhs.m_start_index;
		rhs.m_array = nullptr;
	}
	return *this;
}

/******************************************************************************
* Purpose: This function deletes Array objects
*
* Precondition:
*			Fires every time an Array ctor fires
*
* Postcondition:
*			The Array class has no memory leaks!
******************************************************************************/
template<typename T>
inline Array<T>::~Array()
{
	delete[] m_array;
	m_array = nullptr;
	m_length = 0;
	m_start_index = 0;
}

/******************************************************************************
* Purpose: This function accesses a specific index inside the Array object
*
* Precondition:
*			int index must be valid
*
* Postcondition:
*			returns the object pointed to in the Array (T*)
******************************************************************************/
template<typename T>
inline T& Array<T>::operator[](int index)
{
	if (!m_array) { // if null

		throw Exception("!!!!!!!!!!Error: Trying to access an empty array!!!!!!!!!!\n");
	}
	else if (index >= m_length + m_start_index) { // if index > length + starting index
		throw Exception("!!!!!!!!!!Error: Index exceeds legal range for given array!!!!!!!!!!\n");
	}
	else if (index < m_start_index) { // if index > starting index
		throw Exception("!!!!!!!!!!Error: Index preceeds (is less than) the legal range for given array!!!!!!!!!!\n");
	}
	return m_array[index - m_start_index];
}

/******************************************************************************
* Purpose: This function accesses the start of the index
*
* Precondition:
*			no precondition
*
* Postcondition:
*			returns the integer associated with start_index
******************************************************************************/
template<typename T>
inline int Array<T>::getStartIndex()
{
	return m_start_index;
}

/******************************************************************************
* Purpose: This function sets the start of the index
*
* Precondition:
*			start_index must work with the array to function correctly
*
* Postcondition:
*			Modifies m_start_index to become int start_index
******************************************************************************/
template<typename T>
inline void Array<T>::setStartIndex(int start_index)
{
	m_start_index = start_index;
}

/******************************************************************************
* Purpose: This function returns the length of the array
*
* Precondition:
*			no precondition
*
* Postcondition:
*			Returns m_length
******************************************************************************/
template<typename T>
inline int Array<T>::getLength()
{
	return m_length;
}

/******************************************************************************
* Purpose: This function returns the length of the array
*
* Precondition:
*			length must be greater than or equal to zero
*
* Postcondition:
*			sets m_length equal to length
******************************************************************************/
template<typename T>
inline void Array<T>::setLength(int length)
{
	if (length < 0) {
		throw Exception("!!!!!!!!!!Error: Length must not be negative!!!!!!!!!!\n");
	}
	else {
		T* buffer = m_array;
		m_array = new T[length];
		if (length < m_length) {
			m_length = length;
		}
		for (int i = 0; i < m_length; ++i) {
			m_array[i] = buffer[i];
		}
		m_length = length; // change after if length was greater than m_length
		delete[] buffer;
	}
}

#endif