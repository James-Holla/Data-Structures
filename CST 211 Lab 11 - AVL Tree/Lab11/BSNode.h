/*************************************************************
* Author: James Holland
* Filename: BSNode.h
* Date Created:  2/2/26
* Modifications: 2/5/26 - Applied Coding Standard
**************************************************************/
#include "Exception.h"
#ifndef BSNODE_H
#define BSNODE_H

template <typename U>
class BSTree;

/************************************************************************
* Class: BSNode
*
* Purpose: This class creates nodes that eventually become a bst
*
* Manager functions:
* BSNode ( )
*	-> m_data is a default ctord T object
*	-> m_left is set to nullptr
*	-> m_right is set to nullptr
* BSNode ( T data )
*	-> Allows user to create BSNode<T> objects with one line (i.e. m_root = new BSNode<T>(data)
*	-> m_data is set to parameter data, left == right == nullptr
* BSNode ( const BSNode<T>& copy )
* BSNode ( BSNode<T>&& copy ) noexcept
* BSNode<T> & operator = ( const BSNode<T>& rhs )
* BSNode<T> & operator = ( BSNode<T>&& rhs ) noexcept
* ~BSNode ( )
*
* Methods:
*	-> No methods, only manager functions
*************************************************************************/
template <typename T>
class BSNode
{
	enum Balance
	{
		LH = -1, EH = 0, RH = 1
	};

	template <typename U>
	friend class BSTree;

public:
	BSNode<T>& operator=(const BSNode<T>& rhs);
	BSNode<T>& operator=(BSNode<T>&& rhs) noexcept;
	~BSNode();

private:
	T m_data;
	BSNode<T>* m_left;
	BSNode<T>* m_right;
	Balance m_bal;

	BSNode();
	BSNode(T data);
	BSNode(const BSNode<T>& copy);
	BSNode(BSNode<T>&& copy) noexcept;
};

/**********************************************************************
* Purpose: This is the default ctor for BSNode
*
* Precondition: None
*
* Postcondition: A new node is constructed with default data
************************************************************************/
template<typename T>
inline BSNode<T>::BSNode() :m_data(T()), m_left(nullptr), m_right(nullptr), m_bal(EH)
{
}

/**********************************************************************
* Purpose: This is the one-arg ctor for BSNode
*
* Precondition: None
*
* Postcondition: A new node is constructed with initialized data! left && right are still nullptr
************************************************************************/
template<typename T>
inline BSNode<T>::BSNode(T data) :m_data(data), m_left(nullptr), m_right(nullptr), m_bal(EH)
{
}

/**********************************************************************
* Purpose: This is the copy ctor for BSNode
*
* Precondition: None
*
* Postcondition: A new node is constructed with the information of an already created node!
************************************************************************/
template<typename T>
inline BSNode<T>::BSNode(const BSNode<T>& copy) :m_data(copy.m_data), m_left(copy.m_left), m_right(copy.m_right), m_bal(copy.m_bal)
{
}

/**********************************************************************
* Purpose: This is the move ctor for BSNode
*
* Precondition: None
*
* Postcondition: An old node is defaulted and taken by the newly created node!
************************************************************************/
template<typename T>
inline BSNode<T>::BSNode(BSNode<T>&& copy) noexcept :m_data(copy.m_data), m_left(move(copy.m_left)), m_right(move(copy.m_right)), m_bal(copy.m_bal)
{
	copy.m_data = T();
	copy.m_left = nullptr;
	copy.m_right = nullptr;
	copy.m_bal = EH;
}

/**********************************************************************
* Purpose: This is the op equals for BSNode
*
* Precondition: None
*
* Postcondition: An already created node is assigned with the information of another node!
************************************************************************/
template<typename T>
inline BSNode<T>& BSNode<T>::operator=(const BSNode<T>& rhs)
{
	if (this != &rhs)
	{
		m_data = rhs.m_data;
		m_left = rhs.m_left;
		m_right = rhs.m_right;
		m_bal = rhs.m_bal;
	}
	return *this;
}

/**********************************************************************
* Purpose: This is the move op equals for BSNode
*
* Precondition: None
*
* Postcondition: An already created node steals the data from another node and defaults the rhs node!
************************************************************************/
template<typename T>
inline BSNode<T>& BSNode<T>::operator=(BSNode<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_data = rhs.m_data;
		m_left = std::move(rhs.m_left);
		m_right = std::move(rhs.m_right);
		rhs.m_data = T();
		rhs.m_left = nullptr;
		rhs.m_right = nullptr;
		rhs.m_bal = EH;
	}
	return *this;
}

/**********************************************************************
* Purpose: This is the dtor for BSNode
*
* Precondition: None
*
* Postcondition: Any node created will end up defaulted!
************************************************************************/
template<typename T>
inline BSNode<T>::~BSNode()
{
	m_data = T();
	m_left = nullptr;
	m_right = nullptr;
	m_bal = EH;
}

#endif