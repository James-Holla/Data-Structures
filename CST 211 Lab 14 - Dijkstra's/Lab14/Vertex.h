/*************************************************************
* Author: James Holland
* Filename: Vertex.h
* Date Created: 2/23/26
**************************************************************/
#ifndef VERTEX_H
#define VERTEX_H

#include <stack>
using std::stack;
#include <queue>
using std::queue;
#include <list>
using std::list;
using std::iterator;
#include "Edge.h"

/************************************************************************
* Class: Vertex
*
* Purpose:
*	-> The Vertex class is used as a "list of lists" for the Graph class.
*	   This allows a map of sorts to be created.
*
* Manager functions:
*	Vertex ( )
*		-> Defaults: V m_data = V(), list<Edge<V, E>> m_edges = list<Edge<V, E>>(), bool m_processed = false;
*	Vertex ( V data )
*		-> 1-arg ctor is used to easily initialize Vertex objects, all other data members are set to defaults
*	Vertex ( const Vertex < V, E > & copy )
*	Vertex ( Vertex < V, E > && copy )
*	Vertex < V, E > operator = ( const Vertex < V, E > & rhs )
*	Vertex < V, E > operator = ( Vertex < V, E > && rhs )
*	~Vertex ( )
*		-> Defaults: V m_data = V(), list<Edge<V, E>> m_edges = list<Edge<V, E>>(), bool m_processed = false;
*
* Methods:
*	const bool operator == ( const Vertex < V, E > & rhs ) const
*		-> Comparison operator to allow the STL list class create copies
*		   and do what it needs to in order to work
*	const bool operator != ( const Vertex < V, E > & rhs ) const
*		-> Comparison operator to allow the STL list class create copies
*		   and do what it needs to in order to work
*	bool UnlinkVertices ( V src, V dest, E edge )
*		-> A helper for Graph's DeleteEdge function. Erases the edge specified
*	bool AlreadyCreatedEdge ( V dest, E edge, int weight )
*		-> A checker to ensure the consumer isn't creating a copy of another arc
*	QueuePushEdges ( queue < Vertex < V, E >* >& vertices )
*		-> A helper function for BreadthFirst. Used to push all of the Vertex's neighbors
*	StackPushEdges ( stack < Vertex < V, E >* >& vertices )
*		-> A helper function for DepthFirst. Used to push all of the Vertex's neighbors
*	setData ( V data )
*		-> A setter for m_data
*	addEdge ( E edge, int weight, Vertex < V, E > * dest )
*		-> Used to call the 3-arg ctor inside of Edge
*	setProcessed ( bool processed )
*		-> A setter for m_processed
*	V getData ( ) const
*		-> A getter for m_data
*	bool getProcessed ( ) const
*		-> a getter for m_processed
*	const list<Edge<V, E>>& getEdges ( ) const
*		-> a getter for m_edges
*************************************************************************/
template <typename V, typename E>
class Vertex
{
public:

	Vertex();
	Vertex(V data);
	Vertex(const Vertex<V, E>& copy);
	Vertex(Vertex<V, E>&& copy) noexcept;
	Vertex<V, E>& operator=(const Vertex<V, E>& rhs);
	Vertex<V, E>& operator=(Vertex<V, E>&& rhs) noexcept;
	~Vertex();

	const bool operator==(const Vertex<V, E>& rhs) const;
	const bool operator!=(const Vertex<V, E>& rhs) const;

	bool UnlinkVertices(V src, V dest, E edge);
	bool AlreadyCreatedEdge(V dest, E edge, int weight) const;
	bool AlreadyCreatedEdge(V dest) const;

	void QueuePushEdges(queue<Vertex<V, E>*>& vertices);
	void StackPushEdges(stack<Vertex<V, E>*>& vertices);
	void setData(V data);
	void addEdge(E edge, int weight, Vertex<V, E>* dest);
	void setProcessed(bool processed);
	V getData() const;
	bool getProcessed() const;

	const list<Edge<V, E>>& getEdges() const;
private:
	V m_data;
	list<Edge<V, E>> m_edges;
	bool m_processed;
};

/**********************************************************************
* Purpose:
*	-> This is the default ctor for Vertex
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Vertex is created for the graph class!
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>::Vertex() : m_data(V()), m_edges(list<Edge<V, E>>()), m_processed(false)
{
}

/**********************************************************************
* Purpose:
*	-> This is the one-arg ctor for Vertex
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Vertex is created for the graph class!
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>::Vertex(V data) : m_data(data), m_edges(list<Edge<V, E>>()), m_processed(false)
{
}

/**********************************************************************
* Purpose:
*	-> This is the copy ctor for Vertex
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Vertex object is created from an already created Vertex!
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>::Vertex(const Vertex<V, E>& copy) : m_data(copy.m_data), m_edges(copy.m_edges), m_processed(copy.m_processed)
{
}

/**********************************************************************
* Purpose:
*	-> This is the move ctor for Vertex
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Edge object is created from an already created Vertex!
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>::Vertex(Vertex<V, E>&& copy) noexcept : m_data(copy.m_data), m_edges(std::move(copy.m_edges)), m_processed(copy.m_processed)
{
	copy.m_data = V();
	copy.m_edges = list<Edge<V, E>>();
	copy.m_processed = false;
}

/**********************************************************************
* Purpose:
*	-> This is the copy assignment operator for Vertex
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A Vertex object is assigned to the right-hand side's values!
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>& Vertex<V, E>::operator=(const Vertex<V, E>& rhs)
{
	if (this != &rhs)
	{
		m_edges.clear();
		m_data = rhs.m_data;
		m_edges = rhs.m_edges;
		m_processed = rhs.m_processed;
	}
	return *this;
}

/**********************************************************************
* Purpose:
*	-> This is the move assignment operator for Vertex
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A Vertex object is assigned (and steals) the right-hand side's values!
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>& Vertex<V, E>::operator=(Vertex<V, E>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_edges.clear();
		m_data = rhs.m_data;
		m_edges = std::move(rhs.m_edges);
		m_processed = rhs.m_processed;
		rhs.m_data = V();
		rhs.m_edges = list<Edge<V, E>>();
		rhs.m_processed = false;
	}
	return *this;
}

/**********************************************************************
* Purpose:
*	-> This is the destructor for Vertex
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> All data members are defaulted!
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>::~Vertex()
{
	m_data = V();
	m_edges = list<Edge<V, E>>();
	m_processed = false;
}

/**********************************************************************
* Purpose:
*	-> This is the == comparison operator for Vertex
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> The lhs and rhs are compared!
************************************************************************/
template<typename V, typename E>
inline const bool Vertex<V, E>::operator==(const Vertex<V, E>& rhs) const
{
	return m_data == rhs.m_data && m_edges == rhs.m_edges && m_processed == rhs.m_processed;
}

/**********************************************************************
* Purpose:
*	-> This is the != comparison operator for Vertex
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> The lhs and rhs are compared!
************************************************************************/
template<typename V, typename E>
inline const bool Vertex<V, E>::operator!=(const Vertex<V, E>& rhs) const
{
	return m_data != rhs.m_data || m_edges != rhs.m_edges || m_processed != rhs.m_processed;
}

/**********************************************************************
* Purpose:
*	-> This is the UnlinkVertices for Vertex, Called when deleting arcs.
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> The given arc is deleted and a boolean is returned based on if it happens
************************************************************************/
template<typename V, typename E>
inline bool Vertex<V, E>::UnlinkVertices(V src, V dest, E edge)
{
	bool found = false;

	for (auto it = m_edges.begin(); it != m_edges.end();)
	{
		if (it->m_destination->getData() == dest)
		{
			found = true;
			it = m_edges.erase(it);
		}
		else
			++it;
	}

	return found;
}

/**********************************************************************
* Purpose:
*	-> This is the AlreadyCreatedEdge function used as a checker for a repeated
*      arc construction
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Returns whether there's a copy or not!
************************************************************************/
template<typename V, typename E>
inline bool Vertex<V, E>::AlreadyCreatedEdge(V dest, E edge, int weight) const
{
	bool instantiated = false;
	for (auto it = m_edges.begin(); it != m_edges.end(); ++it)
	{
		if (it->m_data == edge && it->m_weight == weight && it->m_destination->m_data == dest)
			instantiated = true;
	}
	return instantiated;
}

template<typename V, typename E>
inline bool Vertex<V, E>::AlreadyCreatedEdge(V dest) const
{
	bool instantiated = false;

	for (auto it = m_edges.begin(); it != m_edges.end(); ++it)
		if (it->m_destination->m_data == dest)
			instantiated = true;

	return instantiated;
}

/**********************************************************************
* Purpose:
*	-> This is the QueuePushEdges function. It is a helper for the BFS Graph function.
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Pushes all of the given neighbors into the queue
************************************************************************/
template<typename V, typename E>
inline void Vertex<V, E>::QueuePushEdges(queue<Vertex<V, E>*>& vertices)
{
	for (auto it = m_edges.begin(); it != m_edges.end(); ++it)
	{
		Vertex<V, E>* neighbor = it->m_destination;
		if (!neighbor->getProcessed())
		{
			vertices.push(neighbor);
			neighbor->setProcessed(true);
		}
	}
}

/**********************************************************************
* Purpose:
*	-> This is the QueuePushEdges function. It is a helper for the DFS Graph function.
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Pushes all of the given neighbors onto the stack
************************************************************************/
template<typename V, typename E>
inline void Vertex<V, E>::StackPushEdges(stack<Vertex<V, E>*>& vertices)
{
	for (auto it = m_edges.begin(); it != m_edges.end(); ++it)
	{
		Vertex<V, E>* neighbor = it->m_destination;
		if (!neighbor->getProcessed())
		{
			vertices.push(neighbor);
			neighbor->setProcessed(true);
		}
	}
}

/**********************************************************************
* Purpose:
*	-> This is the setData function. It is a setter for m_data
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> m_data is reassigned!
************************************************************************/
template<typename V, typename E>
inline void Vertex<V, E>::setData(V data)
{
	m_data = data;
}

/**********************************************************************
* Purpose:
*	-> This is the addEdge function. It is used to create new arcs
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Edge's 3-arg ctor is called and gets added to the list of edges
************************************************************************/
template<typename V, typename E>
inline void Vertex<V, E>::addEdge(E edge, int weight, Vertex<V, E>* dest)
{
	Edge<V, E> buffer(edge, weight, dest);
	m_edges.push_back(buffer);
}

/**********************************************************************
* Purpose:
*	-> This is the setProcessed function. It is a setter for m_processed
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Reassigned m_processed to true or false
************************************************************************/
template<typename V, typename E>
inline void Vertex<V, E>::setProcessed(bool processed)
{
	m_processed = processed;
}

/**********************************************************************
* Purpose:
*	-> This is the getData function. It is a getter for m_data
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> m_data gets returned
************************************************************************/
template<typename V, typename E>
inline V Vertex<V, E>::getData() const
{
	return m_data;
}

/**********************************************************************
* Purpose:
*	-> This is the getProcessed function. It is a getter for m_processed
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> m_processed gets returned
************************************************************************/
template<typename V, typename E>
inline bool Vertex<V, E>::getProcessed() const
{
	return m_processed;
}

/**********************************************************************
* Purpose:
*	-> This is the getEdges function. It is a getter for m_edges
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> m_edges gets returned
************************************************************************/
template<typename V, typename E>
inline const list<Edge<V, E>>& Vertex<V, E>::getEdges() const
{
	return m_edges;
}

#endif