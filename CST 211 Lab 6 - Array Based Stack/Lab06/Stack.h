/**********************************************************************************
* Author:			James Holland
* Filename:			Stack.h
* Date Created:		1/24/26
**********************************************************************************/
#include "Array.h"
#ifndef STACK_H
#define STACK_H

/******************************************************************************
* Class: Stack
*
* Purpose: 
*	This class creates a stack-based data structure that is a wrapper for
*	the templated 1D-Array data structure.
*
* Manager functions:
* Stack ( )
* Stack ( const Stack <T> & copy )
* Stack ( Stack <T> && copy )
* Stack <T> & operator = ( const Stack <T> & copy )
* Stack <T> & operator = ( Stack <T> && copy )
* ~Stack ( )
* 
* Methods:
* Push ( T data )
*	-> "Pushes"/Prepends the given T data to the head/"top" of the stack
* T Pop ( )
*	-> "Pops"/Removes the head/"top" of the stack
* const T Peek ( ) const
*	-> Returns the T data at the head of the stack
* int getNumElements ( ) const
*	-> Returns the number of elements inside the stack
* int getSize ( ) const
*	-> Returns the space allocated for the stack
* setSize ( int new_size )
*	-> Resizes the allocated space of the array
* bool isEmpty ( ) const
*	-> Returns true if the top of the array is 0
* bool isFull ( ) const
*	-> Returns true if the top of the array is the same index as size is
*******************************************************************************/
template <typename T>
class Stack
{
public:
	Stack();
	Stack(const Stack<T>& copy);
	Stack(Stack<T>&& copy) noexcept;
	Stack<T>& operator=(const Stack<T>& rhs);
	Stack<T>& operator=(Stack<T>&& rhs) noexcept;
	~Stack();

	void Push(T data);
	T Pop();
	const T Peek() const;
	int getNumElements() const;
	int getSize() const;
	void setSize(int new_size);
	bool isEmpty() const;
	bool isFull() const;

private:
	Array<T> m_stack; // The data being treated as a stack
	int m_size; // the space allocated/capacity
	int m_top; // where the index is/number of elements
};

template<typename T>
inline Stack<T>::Stack(): m_stack(Array<T>()), m_size(1), m_top(0)
{
}

template<typename T>
inline Stack<T>::Stack(const Stack<T>& copy): m_stack(copy.m_stack), m_size(copy.m_size), m_top(copy.m_top)
{
}

template<typename T>
inline Stack<T>::Stack(Stack<T>&& copy) noexcept: m_stack(std::move(copy.m_stack)), m_size(copy.m_size), m_top(copy.m_top)
{
	copy.m_stack = Array<T>();
	copy.m_size = 1;
	copy.m_top = 0;
}

template<typename T>
inline Stack<T>& Stack<T>::operator=(const Stack<T>& rhs)
{
	if (this != &rhs)
	{
		m_stack = rhs.m_stack;
		m_size = rhs.m_size;
		m_top = rhs.m_top;
	}
	return *this;
}

template<typename T>
inline Stack<T>& Stack<T>::operator=(Stack<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_stack = std::move(rhs.m_stack);
		m_size = rhs.m_size;
		m_top = rhs.m_top;
		rhs.m_stack = Array<T>();
		rhs.m_size = 1;
		rhs.m_top = 0;
	}
	return *this;
}

template<typename T>
inline Stack<T>::~Stack()
{
}

/******************************************************************************
* Purpose: This function prepends data to the array
*
* Precondition:
			The stack must not be full
*
* Postcondition:
*			The top of the stack is incremented and there's new data inside!
******************************************************************************/
template<typename T>
inline void Stack<T>::Push(T data)
{
	if (isFull())
		throw Exception("Error: Overflow! You may not add any more data objects to the stack.");

	m_stack[m_top] = data;
	m_top += 1;
}

/******************************************************************************
* Purpose: This function removes data from the top/head of the stack
*
* Precondition:
			The stack must not be empty
*
* Postcondition:
*			The top of the stack is decremented and the removed item was returned!
******************************************************************************/
template<typename T>
inline T Stack<T>::Pop()
{
	if (isEmpty())
		throw Exception("Error: Underflow! You may not remove/pop objects if there are no objects on the stack.");

	T buffer = m_stack[m_top - 1];
	m_top -= 1;

	return buffer;
}

/******************************************************************************
* Purpose: This function returns the data from the top of the stack
*
* Precondition:
			The stack must not be empty
*
* Postcondition:
*			The T object on the top of the stack is returned!
******************************************************************************/
template<typename T>
inline const T Stack<T>::Peek() const
{
	if (isEmpty())
		throw Exception("Error: Underflow! You may not peek at the stack if there is no stack.");

	return m_stack[m_top - 1];
}

/******************************************************************************
* Purpose: This function returns the number of elements inside the stack.
*
* Precondition:
			None
*
* Postcondition:
*			The index (m_top) is returned!
******************************************************************************/
template<typename T>
inline int Stack<T>::getNumElements() const
{
	return m_top;
}

/******************************************************************************
* Purpose: This function returns the capacity/space allocated for the stack
*
* Precondition:
			None
*
* Postcondition:
*			The size (m_size) is returned!
******************************************************************************/
template<typename T>
inline int Stack<T>::getSize() const
{
	return m_size;
}

/******************************************************************************
* Purpose: This function resizes the space allocated to the stack
*
* Precondition:
			None
*
* Postcondition:
*			m_size is a new size and m_top was changed if the new size was smaller!
******************************************************************************/
template<typename T>
inline void Stack<T>::setSize(int new_size)
{
	if (m_top > new_size)
		m_top = new_size;

	m_size = new_size;
	m_stack.setLength(new_size);
}

/******************************************************************************
* Purpose: This function returns a boolean dependent on if the stack is empty
*
* Precondition:
			None
*
* Postcondition:
*			It returns true if m_top is 0 and false if m_top is bigger!
******************************************************************************/
template<typename T>
inline bool Stack<T>::isEmpty() const
{
	return m_top == 0;
}

/******************************************************************************
* Purpose: This function returns a boolean dependent on if the stack is full
*
* Precondition:
			None
*
* Postcondition:
*			It returns true if m_top is equal to m_size and false if m_top isn't!
******************************************************************************/
template<typename T>
inline bool Stack<T>::isFull() const
{
	return m_top == m_size;
}

#endif