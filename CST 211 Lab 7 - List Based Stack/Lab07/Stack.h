/*************************************************************
* Author: James Holland
* Filename: Stack.h
* Date Created: 1/24/26
**************************************************************/
#ifndef STACK_H
#define STACK_H
#include "List.h"

/******************************************************************************
* Class: Stack
*
* Purpose:
*	This class creates a stack-based data structure that is a wrapper for
*	the templated linked list data structure.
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
* const T& Peek ( ) const
*	-> Returns the T data at the head of the stack
* int getNumElements ( ) const
*	-> Returns the number of elements inside the stack
* bool isEmpty ( ) const
*	-> Returns true if num_elements is 0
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
	const T& Peek() const;
	int getNumElements() const;
	bool isEmpty() const;

private:
	List<T> m_stack; // Data structure we're treating as a stack
	int num_elements; // number of elements on the stack
};
#endif

template<typename T>
inline Stack<T>::Stack(): m_stack(List<T>()), num_elements(0)
{
}

template<typename T>
inline Stack<T>::Stack(const Stack<T>& copy): m_stack(copy.m_stack), num_elements(copy.num_elements)
{
}

template<typename T>
inline Stack<T>::Stack(Stack<T>&& copy) noexcept: m_stack(copy.m_stack), num_elements(copy.num_elements)
{
	copy.m_stack = List<T>();
	copy.num_elements = 0;
}

template<typename T>
inline Stack<T>& Stack<T>::operator=(const Stack<T>& rhs)
{
	if (this != &rhs)
	{
		m_stack = rhs.m_stack;
		num_elements = rhs.num_elements;
	}
	return *this;
}

template<typename T>
inline Stack<T>& Stack<T>::operator=(Stack<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_stack = std::move(rhs.m_stack);
		num_elements = rhs.num_elements;
		rhs.m_stack = List<T>();
		rhs.num_elements = 0;
	}
	return *this;
}

template<typename T>
inline Stack<T>::~Stack()
{
}

/******************************************************************************
* Purpose: This function appends data to the array
*
* Precondition:
*			None
*
* Postcondition:
*			The top of the stack is incremented and there's new data inside!
******************************************************************************/
template<typename T>
inline void Stack<T>::Push(T data)
{
	m_stack.Append(data);
	num_elements += 1;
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
	if (num_elements == 0)
		throw Exception("Error: Underflow, there are no items to remove.");

	T buffer = m_stack.Last();
	m_stack.Extract(m_stack.Last());
	num_elements -= 1;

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
inline const T& Stack<T>::Peek() const
{
	if (num_elements == 0)
		throw Exception("Error: Underflow, there are no items to remove.");
	
	return m_stack.Last();
}

/******************************************************************************
* Purpose: This function returns the number of elements inside the stack.
*
* Precondition:
*			None
*
* Postcondition:
*			num_elements is returned!
******************************************************************************/
template<typename T>
inline int Stack<T>::getNumElements() const
{
	return num_elements;
}

/******************************************************************************
* Purpose: This function returns a boolean dependent on if the stack is empty
*
* Precondition:
*			None
*
* Postcondition:
*			It returns true if num_elements is 0 and false if num_elements is bigger!
******************************************************************************/
template<typename T>
inline bool Stack<T>::isEmpty() const
{
	return num_elements == 0;
}
