/*************************************************************
* Author: James Holland
* Filename: Edge.h
* Date Created: 2/23/26
**************************************************************/
#ifndef EDGE_H
#define EDGE_H
#include <iostream>
using std::invalid_argument;

template <typename V, typename E>
class Vertex;

/************************************************************************
* Class: Edge
*
* Purpose:
*	-> This is a helper class for the goal of creating a graph, but is used
*      largely as Vertexes helper since it only interacts with the Vertex class.
*
* Manager functions:
*	Edge ( )
*		-> Default values: E m_data = E(), int m_weight = 0, Vertex<V, E>* m_destination = nullptr
*	Edge ( E data, int weight, Vertex < V, E > * destination )
*		-> Three-arg ctor used to allow ease of use for the Vertex class. The weight passed in must be positive
*	Edge ( const Edge < V, E > & copy )
*	Edge ( Edge < V, E > && copy )
*	Edge < V, E > & operator = ( const Edge < V, E > & rhs )
*	Edge < V, E > & operator = ( Edge < V, E > && rhs )
*	~Edge ( )
*		-> Default values: E m_data = E(), int m_weight = 0, Vertex<V, E>* m_destination = nullptr
*
* Methods:
*	const bool operator == ( const Edge <V, E> & rhs )
*		-> Comparison operator to allow the STL list class create copies
*		   and do what it needs to in order to work
*	const bool operator != ( const Edge <V, E> & rhs )
*		-> Comparison operator to allow the STL list class create copies
*		   and do what it needs to in order to work
*	Vertex<V, E> * getDestination ( ) const
*		->getter for m_destination
*	int getWeight ( ) const
*		-> getter for m_weight
*	E getData ( ) const
*		-> getter for m_data
*
*************************************************************************/
template <typename V, typename E>
class Edge
{
	friend class Vertex<V, E>;

public:
	Edge();
	Edge(E data, int weight, Vertex<V, E>* dest);
	Edge(const Edge<V, E>& copy);
	Edge(Edge<V, E>&& copy) noexcept;
	const bool operator==(const Edge<V, E>& rhs) const;
	const bool operator!=(const Edge<V, E>& rhs) const;
	Edge<V, E>& operator=(const Edge<V, E>& rhs);
	Edge<V, E>& operator=(Edge<V, E>&& rhs) noexcept;
	~Edge();

	Vertex<V, E>* getDestination() const;
	int getWeight() const;
	E getData() const;
private:
	E m_data;
	int m_weight;
	Vertex<V, E>* m_destination;
};

/**********************************************************************
* Purpose:
*	-> This is the default ctor for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new arc is created for the graph class!
************************************************************************/
template<typename V, typename E>
inline Edge<V, E>::Edge() : m_data(E()), m_destination(nullptr), m_weight(0)
{
}

/**********************************************************************
* Purpose:
*	-> This is the three-arg ctor for Edge
*
* Precondition:
*	-> int weight must be positive
*
* Postcondition:
*	-> A new initialized arc is created for the graph class!
************************************************************************/
template<typename V, typename E>
inline Edge<V, E>::Edge(E data, int weight, Vertex<V, E>* dest) : m_data(data), m_weight(weight), m_destination(dest)
{
	if (weight < 0)
		throw invalid_argument("Weight must be positive\n");
}

/**********************************************************************
* Purpose:
*	-> This is the copy ctor for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Edge object is created from an already created Edge!
************************************************************************/
template<typename V, typename E>
inline Edge<V, E>::Edge(const Edge<V, E>& copy) : m_data(copy.m_data), m_destination(copy.m_destination), m_weight(copy.m_weight)
{
}

/**********************************************************************
* Purpose:
*	-> This is the move ctor for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Edge object is created from an already created Edge!
************************************************************************/
template<typename V, typename E>
inline Edge<V, E>::Edge(Edge<V, E>&& copy) noexcept : m_data(copy.m_data), m_destination(copy.m_destination), m_weight(copy.m_weight)
{
	copy.m_data = E();
	copy.m_destination = nullptr;
	copy.m_weight = 0;
}

/**********************************************************************
* Purpose:
*	-> This is the copy assignment operator for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> An edge object is assigned to the right-hand side's values!
************************************************************************/
template<typename V, typename E>
inline Edge<V, E>& Edge<V, E>::operator=(const Edge<V, E>& rhs)
{
	if (this != &rhs)
	{
		m_data = rhs.m_data;
		m_destination = rhs.m_destination;
		m_weight = rhs.m_weight;
	}
	return *this;
}

/**********************************************************************
* Purpose:
*	-> This is the move assignment operator for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> An edge object is assigned (and steals) the right-hand side's values!
************************************************************************/
template<typename V, typename E>
inline Edge<V, E>& Edge<V, E>::operator=(Edge<V, E>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_data = rhs.m_data;
		m_destination = rhs.m_destination;
		m_weight = rhs.m_weight;
		rhs.m_data = E();
		rhs.m_destination = nullptr;
		rhs.m_weight = 0;
	}
	return *this;
}

/**********************************************************************
* Purpose:
*	-> This is the destructor for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> All data members are defaulted!
************************************************************************/
template<typename V, typename E>
inline Edge<V, E>::~Edge()
{
	m_data = E();
	m_destination = nullptr;
	m_weight = 0;
}

/**********************************************************************
* Purpose:
*	-> This is the == comparison operator for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> The lhs and rhs are compared!
************************************************************************/
template<typename V, typename E>
inline const bool Edge<V, E>::operator==(const Edge<V, E>& rhs) const
{
	return m_data == rhs.m_data && m_destination == rhs.m_destination && m_weight == rhs.m_weight;
}

/**********************************************************************
* Purpose:
*	-> This is the != comparison operator for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> The lhs and rhs are compared!
************************************************************************/
template<typename V, typename E>
inline const bool Edge<V, E>::operator!=(const Edge<V, E>& rhs) const
{
	return m_data != rhs.m_data || m_destination != rhs.m_destination || m_weight != rhs.m_weight;
}

/**********************************************************************
* Purpose:
*	-> This is the destination getter for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Returns m_destination
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>* Edge<V, E>::getDestination() const
{
	return m_destination;
}

/**********************************************************************
* Purpose:
*	-> This is the weight getter for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Returns m_weight
************************************************************************/
template<typename V, typename E>
inline int Edge<V, E>::getWeight() const
{
	return m_weight;
}

/**********************************************************************
* Purpose:
*	-> This is the data getter for Edge
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Returns m_data
************************************************************************/
template<typename V, typename E>
inline E Edge<V, E>::getData() const
{
	return m_data;
}

#endif