/*************************************************************
* Author: James Holland
* Filename: List.h
* Date Created: 1/7/26
* Modifications: 1/7/26 - Basic Functionality
*				 1/8/26 - Removed S/Getters
*		         1/9/26 - Completely Passes All Tests
*				1/24/26 - Replaced pragma once with ifndef
*						- Added 'noexcept' keyword to move's
*						- Implemented const compliancy
*						- Extract function modified to start at the end
*						- Fixed Memory leaks that were inside the assignment operators
**************************************************************/

#include "Node.h"
#ifndef LIST_H
#define LIST_H
/************************************************************************
* Class: List
*
* Purpose: This class creates a templated doubly-linked list with some
*		   basic functionality
*
* Manager functions:
* List ( )
* List ( const List<T>& other )
* List ( List<T>&& other )
* List<T> & operator = ( const List<T>& rhs ) -> copy assignment operator
* List<T> & operator = ( List<T>&& rhs ) -> move assignment operator
* ~List ( )
*
* Methods:
* getHead ( ) -> returns m_head node
* getTail ( ) -> returns m_tail node
* printForwards ( ) -> prints list of nodes
* printBackwards ( ) -> prints list of nodes backwards
* isEmpty ( ) -> returns a boolean to see if the list is empty
* First ( ) -> returns the data inside of m_head
* Last ( ) -> returns the data inside of m_tail
* Prepend ( const T& data ) -> prepends a node to the front of the list
* Append ( const T& data ) -> appends a node to the end of the list
* Purge ( ) -> Clears all nodes
* Extract ( const T& target ) -> Attempts to remove a node with the data
*								 in target
* InsertBefore ( const T& new_data, const T& existing_data )
*	-> Inserts a node before existing_data node
*
* InsertAfter ( const T& new_data, const T& existing_data )
*   -> Inserts a node after existing_data node
*************************************************************************/

template <typename T>
class List
{
public:
	List();
	List(const List<T>& other);
	List(List<T>&& other) noexcept;
	List& operator=(const List<T>& rhs);
	List& operator=(List<T>&& rhs) noexcept;
	~List();

	Node<T>* getHead() const;
	Node<T>* getTail() const;
	void PrintForwards();
	void PrintBackwards();
	bool isEmpty() const;
	const T& First() const;
	const T& Last() const;
	void Prepend(const T& data);
	void Append(const T& data);
	void Purge();
	void Extract(const T& target);
	void InsertAfter(const T& new_data, const T& existing_data);
	void InsertBefore(const T& new_data, const T& existing_data);

private:
	Node<T>* m_head; // pointer to the start of the list
	Node<T>* m_tail; // pointer to the end of the list
};

template<typename T>
inline List<T>::List() : m_head(nullptr), m_tail(nullptr)
{
}

template<typename T>
inline List<T>::List(const List<T>& other) : m_head(nullptr), m_tail(nullptr)
{
	if (other.m_head)
	{
		Node<T>* travel = other.m_head;
		while (travel)
		{
			Append(travel->m_data);
			travel = travel->m_next;
		}
	}
}

template<typename T>
inline List<T>::List(List<T>&& other) noexcept : m_head(other.m_head), m_tail(other.m_tail)
{
	other.m_head = nullptr;
	other.m_tail = nullptr;
}

template<typename T>
inline List<T>& List<T>::operator=(const List<T>& rhs)
{
	if (this != &rhs)
	{
		Purge();

		Node<T>* travel = rhs.m_head;
		while (travel)
		{
			if (travel == rhs.m_head) // if node is head
			{
				Node<T>* newNode = new Node<T>(travel->m_data);
				m_head = newNode;
				m_tail = newNode;
			}
			else // if node is anything but head
			{
				Node<T>* newNode = new Node<T>(travel->m_data);
				newNode->m_prev = m_tail;
				newNode->m_next = nullptr; // newNode is now the caboose of the list
				m_tail->m_next = newNode;
				m_tail = newNode;
			}
			travel = travel->m_next;
		}
	}
	return *this;
}

template<typename T>
inline List<T>& List<T>::operator=(List<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		Purge();
		m_head = rhs.m_head;
		m_tail = rhs.m_tail;
		rhs.m_head = nullptr;
		rhs.m_tail = nullptr;
	}
	return *this;
}

template<typename T>
inline List<T>::~List()
{
	Purge();
	m_head = nullptr;
	m_tail = nullptr;
}

/**********************************************************************
* Purpose: This function returns m_head data member
*
* Precondition: None
*
* Postcondition: returns m_head
************************************************************************/
template<typename T>
inline Node<T>* List<T>::getHead() const
{
	return m_head;
}

/**********************************************************************
* Purpose: This function returns m_tail data member
*
* Precondition: None
*
* Postcondition: returns m_tail
************************************************************************/
template<typename T>
inline Node<T>* List<T>::getTail() const
{
	return m_tail;
}

/**********************************************************************
* Purpose: This function console outputs the data in the list sequentially
*
* Precondition: None
*
* Postcondition: CMD outputs at least "nullptr"  on the screen
************************************************************************/
template<typename T>
inline void List<T>::PrintForwards()
{
	Node<T>* travel = m_head;
	cout << "Forwards: ";
	while (travel)
	{
		cout << "[" << travel->m_data << "]->";
		travel = travel->m_next;
	}
	cout << "nullptr";
}

/**********************************************************************
* Purpose: This function console outputs the data in the list backwards
*
* Precondition: None
*
* Postcondition: CMD outputs at least "nullptr"  on the screen
************************************************************************/
template<typename T>
inline void List<T>::PrintBackwards()
{
	Node<T>* travel = m_tail;
	cout << "Backwards: ";
	while (travel)
	{
		cout << "[" << travel->m_data << "]->";
		travel = travel->m_prev;
	}
	cout << "nullptr";
}

/**********************************************************************
* Purpose: This function returns a boolean dependant on if m_head is nullptr
*
* Precondition: m_head must be initialized to nullptr OR a node
*
* Postcondition: returns true or false
************************************************************************/
template<typename T>
inline bool List<T>::isEmpty() const
{
	return m_head == nullptr;
}

/**********************************************************************
* Purpose: This function returns the data stored at m_head
*
* Precondition: The list must NOT be empty
*
* Postcondition: Returns a const T& of m_head's m_data
************************************************************************/
template<typename T>
inline const T& List<T>::First() const
{
	if (isEmpty())
		throw Exception("Error: Empty List");
	return m_head->m_data;
}

/**********************************************************************
* Purpose: This function returns the data stored at m_tail
*
* Precondition: The list must NOT be empty
*
* Postcondition: Returns a const T& of m_tail's m_data
************************************************************************/
template<typename T>
inline const T& List<T>::Last() const
{
	if (isEmpty())
		throw Exception("Error: Empty List");

	return m_tail->m_data;
}

/**********************************************************************
* Purpose: This function instantiates a new node object and moves it to m_head
*
* Precondition: T data must be valid
*
* Postcondition: Expands list and m_head is now the new node
************************************************************************/
template<typename T>
inline void List<T>::Prepend(const T& data)
{
	Node<T>* newNode = new Node<T>(data);
	newNode->m_next = m_head;
	if (!m_head)
	{
		newNode->m_prev = nullptr;
		m_tail = newNode;
	}
	else
		m_head->m_prev = newNode;

	m_head = newNode;
}

/**********************************************************************
* Purpose: This function instantiates a new node object and moves it to m_tail
*
* Precondition: T data must be valid
*
* Postcondition: Expands list and m_tail is now the new node
************************************************************************/
template<typename T>
inline void List<T>::Append(const T& data)
{
	Node<T>* newNode = new Node<T>(data);
	if (isEmpty())
	{
		m_head = newNode;
		m_tail = newNode;
	}
	else
	{
		newNode->m_prev = m_tail; // [oldNode](m_tail)-><-[newNode]
		m_tail->m_next = newNode; // [oldNode](m_tail)->[newNode]
		m_tail = newNode;         // [oldNode]-><-[newNode](m_tail)
		newNode->m_next = nullptr;// [oldNode]-><-[newNode](m_tail)->nullptr
	}
}

/**********************************************************************
* Purpose: This function clears all nodes in the list
*
* Precondition: None
*
* Postcondition: List is now entirely empty with nulled pointers
************************************************************************/
template<typename T>
inline void List<T>::Purge()
{
	if (m_head) // if there's data
	{
		Node<T>* travel = m_head;
		Node<T>* trail = nullptr;
		while (travel)
		{
			trail = travel;
			travel = travel->m_next;
			delete trail;
			m_head = travel;
		}
		m_tail = nullptr;
	}
}

/**********************************************************************
* Purpose: This function removes a node based on the data inside the node
*
* Precondition: The List must not be empty and the target must be in the list
*
* Postcondition: Removes a node with the selected data
************************************************************************/
template<typename T>
inline void List<T>::Extract(const T& target)
{
	if (isEmpty())
	{
		throw Exception("Error: List is Empty. There is no 'target' to delete.");
	}
	bool found = false;
	Node<T>* travel = m_head;
	while (!found && travel)
	{
		if (travel->m_data == target)
			found = true;
		else
			travel = travel->m_next;
	}
	if (!found)
		throw Exception("Error: Target was not found in list.");

	else if (m_head == m_tail) // if one obj in list
	{
		m_tail = nullptr;
		m_head = nullptr;
	}
	else
	{
		if (travel == m_head) // if obj is head
		{
			travel->m_next->m_prev = nullptr;
			m_head = travel->m_next;
		}
		else if (travel == m_tail) // if obj is tail
		{
			travel->m_prev->m_next = nullptr;
			m_tail = travel->m_prev;
		}
		else // if obj is in the middle
		{
			travel->m_prev->m_next = travel->m_next;
			travel->m_next->m_prev = travel->m_prev;
		}
	}
	delete travel;
}

/**********************************************************************
* Purpose: This function instantiates a node *after* selected node
*
* Precondition: The List must not be empty and the target must be in the list
*
* Postcondition: Inserts a new node *after* selected node
************************************************************************/
template<typename T>
inline void List<T>::InsertAfter(const T& new_data, const T& existing_data)
{
	if (isEmpty())
	{
		throw Exception("Error: List is Empty. There is no 'existing_data' to search for.");
	}

	bool found = false;
	Node<T>* head = m_head;
	while (head != nullptr && !found)
	{
		if (head->m_data == existing_data)
			found = true;
		else
			head = head->m_next;
	}
	if (!found)
		throw Exception("Error: Target was not found in List.");

	else if (found && !head->m_next) // case where data is tail      
		Append(new_data);

	else // data isn't tail  
	{
		Node<T>* newNode = new Node<T>(new_data); // [oldNode] [newNode]        
		Node<T>* next = head->m_next; // [oldNode]->(ptr)->[oldNode's next]           
		next->m_prev = newNode; // [oldNode] [newNode]<-[oldNode's next]        
		newNode->m_next = next; // [oldNode] [newNode]-><-[oldNode's next]            
		newNode->m_prev = head; // [oldNode] <-[newNode]-><-[oldNode's next]          
		head->m_next = newNode; // [oldNode]-><-[newNode]-><-[oldNode's next]   
	}
}

/**********************************************************************
* Purpose: This function instantiates a node *before* selected node
*
* Precondition: The List must not be empty and the target must be in the list
*
* Postcondition: Inserts a new node *before* selected node
************************************************************************/
template<typename T>
inline void List<T>::InsertBefore(const T& new_data, const T& existing_data)
{
	if (isEmpty())
	{
		throw Exception("Error: List is Empty. There is no 'existing_data' to search for.");
	}
	else
	{
		bool found = false;
		Node<T>* head = m_head;
		while (head && !found)
		{
			if (head->m_data == existing_data)
				found = true;
			else
				head = head->m_next;
		}
		if (found && !head->m_prev) // data is head
		{
			Prepend(new_data);
		}
		else if (found) // data is not head
		{
			Node<T>* newNode = new Node<T>(new_data); // [oldNode] [newNode]
			Node<T>* trail = head->m_prev; // [prevNode]-><-[oldNode] [newNode]
			trail->m_next = newNode; // [prevNode]->[newNode] (ptr to prevNode)<-[oldNode]
			newNode->m_prev = trail; // [prevNode]-><-[newNode] (ptr to prevNode)<-[oldNode]
			newNode->m_next = head; // [prevNode]-><-[newNode]-> (ptr to prevNode)<-[oldNode]
			head->m_prev = newNode; // [prevNode]-><-[newNode]-><-[oldNode]
		}
		else
		{
			throw Exception("Error: data was not found in List. Not adding new data.");
		}
	}
}
#endif