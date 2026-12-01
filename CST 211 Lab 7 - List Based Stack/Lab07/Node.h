/*************************************************************
* Author: James Holland
* Filename: Node.h
* Date Created: 1/7/26
* Modifications: 1/7/26 - Basic Functionality
*				 1/8/26 - Removed S/Getters
*				1/24/26 - Replaced pragma once with ifndef
**************************************************************/

#include <iostream>
#include "Exception.h"
using std::cout;
using std::move;
using std::endl;
#ifndef NODE_H
#define NODE_H
template <typename T>
class List;

/************************************************************************
* Class: Node
*
* Purpose: This class creates a templated node to insert inside of this
*		   programs List class.
*
* Manager functions:
* Node ( )
* Node ( T data ) -> Creates a node instantiated with data
* Node ( const Node<T>& other )
* Node ( Node<T>&& other )
* Node<T> & operator = ( const Node<T>& rhs ) -> copy assignment operator
* Node<T> & operator = ( Node<T>&& rhs ) -> move assignment operator
* ~Node ( )
*
* Methods:
* None.
*************************************************************************/
template <typename T>
class Node
{
public:
	Node<T>& operator=(const Node<T>& rhs);
	Node<T>& operator=(Node<T>&& rhs) noexcept;
	~Node();

private:
	// data members
	T m_data; // actual data the node will be
	Node<T>* m_next; // pointer to the next node
	Node<T>* m_prev; // pointer to the previous node

	// friending List class
	template <typename U>
	friend class List;

	// private ctors
	Node();
	Node(T data);
	Node(const Node<T>& other);
	Node(Node<T>&& other) noexcept;
};

template<typename T>
inline Node<T>::Node() : m_data(T()), m_next(nullptr), m_prev(nullptr)
{
}

/**********************************************************************
* Purpose: This function is a one-arg ctor with T data
*
* Precondition: None
*
* Postcondition: Instantiates a node with T data parameter
************************************************************************/
template<typename T>
inline Node<T>::Node(T data) : m_data(data), m_next(nullptr), m_prev(nullptr)
{
}

template<typename T>
inline Node<T>::Node(const Node<T>& other) : m_data(other.m_data), m_next(other.m_next), m_prev(other.m_prev)
{
}

template<typename T>
inline Node<T>::Node(Node<T>&& other) noexcept : m_data(other.m_data), m_next(other.m_next), m_prev(other.m_prev)
{
	other.m_next = nullptr;
	other.m_prev = nullptr;
}

/**********************************************************************
* Purpose: This function is a copy assignment operator but logic-wise it's a second move assignment operator
*
* Precondition: Both nodes must already be created to use this op =
*
* Postcondition: Instantiates a node with stolen data
************************************************************************/
template<typename T>
inline Node<T>& Node<T>::operator=(const Node<T>& rhs)
{
	if (this != &rhs)
	{
		m_data = rhs.m_data;
		m_next = rhs.m_next;
		m_prev = rhs.m_prev;
		rhs.m_next = nullptr;
		rhs.m_prev = nullptr;
	}
	return *this;
}

/**********************************************************************
* Purpose: This function is a move assignment operator
*
* Precondition: Both nodes must already be created to use this move op =
*
* Postcondition: Instantiates a node with stolen data
************************************************************************/
template<typename T>
inline Node<T>& Node<T>::operator=(Node<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_data = rhs.m_data;
		m_next = rhs.m_next;
		m_prev = rhs.m_prev;
		rhs.m_next = nullptr;
		rhs.m_prev = nullptr;
	}
	return *this;
}

template<typename T>
inline Node<T>::~Node()
{
	m_data = T();
	m_next = nullptr;
	m_prev = nullptr;
}
#endif