/*************************************************************
* Author: James Holland
* Filename: Queue.h
* Date Created: 1/24/26
**************************************************************/
#include "List.h"
#ifndef QUEUE_H
#define QUEUE_H
/************************************************************************
* Class: Queue
*
* Purpose: This class creates a templated queue data structure that
*		   is based off of a doubly linked list
*
* Manager functions:
* Queue ( )
* Queue ( const Queue<T>& other )
* Queue ( Queue<T>&& other )
* Queue<T> & operator = ( const Queue<T>& rhs )
* Queue<T> & operator = ( Queue<T>&& rhs )
* ~Queue ( )
*
* Methods:
* Enqueue ( T data )
*	-> Appending (putting the data at the back of the line) data to the queue
* T Dequeue ( )
*	-> Extracting/Removing data from the front (FIFO)
* const T & Peek ( ) const
*	-> Returning the data that is at the head
* const int getNumElements ( ) const
*	-> Returning the number of elements (m_num_elements)
* const bool isEmpty ( ) const
*	-> Returning if m_num_elements == 0
*************************************************************************/
template <typename T>
class Queue
{
public:
	Queue();
	Queue(const Queue<T>& copy);
	Queue(Queue<T>&& copy) noexcept;
	Queue<T>& operator=(const Queue<T>& rhs);
	Queue<T>& operator=(Queue<T>&& rhs) noexcept;
	~Queue();

	void Enqueue(T data);
	T Dequeue();
	const T& Peek() const;
	const int getNumElements() const;
	const bool isEmpty() const;

private:
	List<T> m_queue; // The linked list that is being treated like a queue
	int m_num_elements; // number of elements inside the queue
};

template<typename T>
inline Queue<T>::Queue(): m_queue(List<T>()), m_num_elements(0)
{
}

template<typename T>
inline Queue<T>::Queue(const Queue<T>& copy): m_queue(copy.m_queue), m_num_elements(copy.m_num_elements)
{
}

template<typename T>
inline Queue<T>::Queue(Queue<T>&& copy) noexcept : m_queue(copy.m_queue), m_num_elements(copy.m_num_elements)
{
	copy.m_queue = List<T>();
	copy.m_num_elements = 0;
}

template<typename T>
inline Queue<T>& Queue<T>::operator=(const Queue<T>& rhs)
{
	if (this != &rhs)
	{
		m_queue = rhs.m_queue;
		m_num_elements = rhs.m_num_elements;
	}
	return *this;
}

template<typename T>
inline Queue<T>& Queue<T>::operator=(Queue<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_queue = std::move(rhs.m_queue);
		m_num_elements = rhs.m_num_elements;
		rhs.m_queue = List<T>();
		rhs.m_num_elements = 0;
	}
	return *this;
}

template<typename T>
inline Queue<T>::~Queue()
{
}

/**********************************************************************
* Purpose: This function appends the T data to the queue
*
* Precondition: None
*
* Postcondition: A new node is created and num_elements increments!
************************************************************************/
template<typename T>
inline void Queue<T>::Enqueue(T data)
{
	m_queue.Append(data);
	m_num_elements += 1;
}

/**********************************************************************
* Purpose: This function removes the T data that is at the head of the list
*
* Precondition: The queue must not be empty
*
* Postcondition: The node at the front is removed and num_elements decrements!
************************************************************************/
template<typename T>
inline T Queue<T>::Dequeue()
{
	if (m_num_elements == 0)
		throw Exception("Error: Underflow Occurred.");

	T buffer = m_queue.First();
	m_queue.Extract(m_queue.First());
	m_num_elements -= 1;
	return buffer;
}

/**********************************************************************
* Purpose: This function returns the head of the queue/list
*
* Precondition: The queue must not be empty
*
* Postcondition: The location and value of the object is returned!
************************************************************************/
template<typename T>
inline const T& Queue<T>::Peek() const
{
	if (m_num_elements == 0)
		throw Exception("Error: Underflow Occurred.");

	return m_queue.First();
}

/**********************************************************************
* Purpose: This function returns the number of elements in the queue
*
* Precondition: None
*
* Postcondition: m_num_elements is returned!
************************************************************************/
template<typename T>
inline const int Queue<T>::getNumElements() const
{
	return m_num_elements;
}

/**********************************************************************
* Purpose: This function returns a boolean on if the queue is empty
*
* Precondition: None
*
* Postcondition: returns true if m_num_elements is zero!
************************************************************************/
template<typename T>
inline const bool Queue<T>::isEmpty() const
{
	return m_num_elements == 0;
}
#endif