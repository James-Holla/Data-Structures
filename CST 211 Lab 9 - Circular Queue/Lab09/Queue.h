/*************************************************************
* Author:			James Holland
* Filename:			Queue.h
* Date Created:			1/24/26
* Modifications:			1/27/26 - Completed Total Functionality
**************************************************************/
#include "Array.h"
#ifndef QUEUE_H
#define QUEUE_H
/******************************************************************************
* Class: Queue
*
* Purpose: This class creates a circular queue data structure that wraps
*		   around a templated 1D-Array
*
* Manager functions:
* Queue ( )
*	-> Default Values are:
*		- m_queue -> Array<T>();
*		- m_size -> 0
*		- m_head -> -1
*		- m_tail -> -1
* 
* Queue ( int size )
*	-> Since there is no setter for size, I made a 1-arg ctor that
*	   instantiates queue's with a specific size.
* 
* Queue ( const Queue <T> & copy )
* Queue ( Queue <T> && copy ) noexcept
* Queue <T> & operator = ( const Queue <T> & rhs )
* Queue <T> & operator = ( Queue <T> && rhs ) noexcept
* ~Queue ( )
* 
* Methods:
* Enqueue ( T data )
*	-> Adding data to the back of the line (FIFO structure)
* T Dequeue ( )
*	-> Removing the oldest data (FIFO structure)
* T Peek ( ) const
*	-> Returning the head of the queue
* int getSize ( ) const
*	-> Returning the data member m_size
* bool isEmpty ( ) const
*	-> Checking to see if head and tail are -1
* bool isFull ( ) const
*	-> Checking to see if adding 1 to tail will cause overflow
*******************************************************************************/
template <typename T>
class Queue
{
public:
	Queue();
	Queue(int size);
	Queue(const Queue<T>& copy);
	Queue(Queue<T>&& copy) noexcept;
	Queue<T>& operator=(const Queue<T>& rhs);
	Queue<T>& operator=(Queue<T>&& rhs) noexcept;
	~Queue();

	void Enqueue(T data);
	T Dequeue();
	T Peek() const;
	int getSize() const;
	bool isEmpty() const;
	bool isFull() const;

private:
	Array<T> m_queue;
	int m_size;
	int m_head;
	int m_tail;
};


template<typename T>
inline Queue<T>::Queue(): m_queue(Array<T>()), m_size(0), m_head(-1), m_tail(-1)
{
}

/******************************************************************************
* Purpose: 
*			This 1-arg ctor is called when told what space it should allocate
*
* Precondition:
*			size must be positive
*
* Postcondition:
*			A queue with space is created!
******************************************************************************/
template<typename T>
inline Queue<T>::Queue(int size) : m_queue(Array<T>()), m_size(size), m_head(-1), m_tail(-1)
{
	if (size <= 0)
		throw Exception("Error: You may not create a negative or zero sized queue.");

	m_queue.setLength(size);
}

template<typename T>
inline Queue<T>::Queue(const Queue<T>& copy): m_queue(copy.m_queue), m_size(copy.m_size), m_head(copy.m_head), m_tail(copy.m_tail)
{
}

template<typename T>
inline Queue<T>::Queue(Queue<T>&& copy) noexcept : m_queue(std::move(copy.m_queue)), m_size(copy.m_size), m_head(copy.m_head), m_tail(copy.m_tail)
{
	copy.m_queue = Array<T>();
	copy.m_size = 0;
	copy.m_head = -1;
	copy.m_tail = -1;
}

template<typename T>
inline Queue<T>& Queue<T>::operator=(const Queue<T>& rhs)
{
	if (this != &rhs)
	{
		m_queue = rhs.m_queue;
		m_size = rhs.m_size;
		m_head = rhs.m_head;
		m_tail = rhs.m_tail;
	}
	return *this;
}

template<typename T>
inline Queue<T>& Queue<T>::operator=(Queue<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_queue = std::move(rhs.m_queue);
		m_size = rhs.m_size;
		m_head = rhs.m_head;
		m_tail = rhs.m_tail;
		rhs.m_queue = Array<T>();
		rhs.m_size = 1;
		rhs.m_head = -1;
		rhs.m_tail = -1;
	}
	return *this;
}

template<typename T>
inline Queue<T>::~Queue()
{
}

/******************************************************************************
* Purpose: 
*			This function adds data to the "back of the line"
*
* Precondition:
*			The queue must not be full
*
* Postcondition:
*			Data is stored!
******************************************************************************/
template<typename T>
inline void Queue<T>::Enqueue(T data)
{
	if (isFull())
		throw Exception("Error: Overflow Occurred.");

	else if (m_head == -1)
	{
		m_head = 0;
		m_tail = 0;
	}

	else
		m_tail = (m_tail + 1) % m_size;

	m_queue[m_tail] = data;
}

/******************************************************************************
* Purpose: 
*			This function removes data that was added first
*
* Precondition:
*			The queue must not be empty
*
* Postcondition:
*			Data is removed!
******************************************************************************/
template<typename T>
inline T Queue<T>::Dequeue()
{
	if (isEmpty())
		throw Exception("Error: Underflow Occurred.");
	T data = m_queue[m_head];

	if (m_head == m_tail)
	{
		m_head = -1;
		m_tail = -1;
	}
	else
		m_head = (m_head + 1) % m_size;

	return data;
}

/******************************************************************************
* Purpose: 
*			This function returns the data at the front of the line
*
* Precondition:
*			The queue must not be empty
*
* Postcondition:
*			Data is returned!
******************************************************************************/
template<typename T>
inline T Queue<T>::Peek() const
{
	if (isEmpty())
		throw Exception("Error: Underflow Occurred.");

	return m_queue[m_head];
}

/******************************************************************************
* Purpose: 
*			This function returns the data member m_size
*
* Precondition:
*			None
*
* Postcondition:
*			m_size is returned!
******************************************************************************/
template<typename T>
inline int Queue<T>::getSize() const
{
	return m_size;
}

/******************************************************************************
* Purpose: 
*			This function returns if m_head has moved or not
*
* Precondition:
*			None
*
* Postcondition:
*			A boolean is returned!
******************************************************************************/
template<typename T>
inline bool Queue<T>::isEmpty() const
{
	return m_head == -1;
}

/******************************************************************************
* Purpose: 
*			This function returns if m_tail will equal m_head if incremented
*
* Precondition:
*			None
*
* Postcondition:
*			A boolean is returned!
******************************************************************************/
template<typename T>
inline bool Queue<T>::isFull() const
{
	bool full = false;

	if (m_head == (m_tail + 1) % m_size) // if m_tail will equal m_head on the next increment
		full = true;
	
	return full;
}

#endif