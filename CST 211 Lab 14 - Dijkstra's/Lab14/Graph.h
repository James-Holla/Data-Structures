/*************************************************************
* Author: James Holland
* Filename: Graph.h
* Date Created: 2/23/26
**************************************************************/
#ifndef GRAPH_H
#define GRAPH_H
#include "Vertex.h"

/************************************************************************
* Class: Graph
*
* Purpose:
*	-> This is a list of Vertices which holds a list of Edges. This class acts as a "map" of sorts
*
* Manager functions:
*	Graph ( )
*		-> Defaults: list<Vertex<V, E>> m_vertices = list<Vertex<V, E>>()
*	Graph ( const Graph < V, E > & copy )
*	Graph ( Graph < V, E > && copy )
*	Graph < V, E > & operator = ( const Graph < V, E > & rhs )
*	Graph < V, E > & operator = ( Graph < V, E > && rhs )
*	~Graph ( )
*		-> Defaulted to: list<Vertex<V, E>> m_vertices = list<Vertex<V, E>>()
*
* Methods:
*	const Vertex <V, E> & operator [ ] ( const V & index ) const
*		-> const subscript operator, uses key instead of index
*	Vertex <V, E> & operator [ ] ( const V & index )
*		-> subscript operator, uses key instead of index
*	const Vertex <V, E> & operator [ ] ( const int & index ) const
*		-> const subscript operator
*	Vertex <V, E> & operator [ ] ( const int & index )
*		-> subscript operator
*	int getVertexIndex ( V src ) const
*		-> returns the index of the passed in V data (Vertex locator)
*	const bool containsVertex(const V data) const
*		-> returns true if the given V data is inside the graph
*	const bool containsEdge(V src, V dest, E edge, int weight) const
*		-> returns true if the given dataset is inside the vertexes edges
*	const bool containsEdge(V src, V dest) const
*		-> returns true if the given dataset is inside the vertexes edges
*	InsertVertex ( V data )
*		-> Instantiates a new Vertex object
*	DeleteVertex ( V data )
*		-> Removes a Vertex object that was created prior
*	InsertEdge ( V src, V dest, E edge, int weight )
*		-> Creates a link between two Vertices
*	DeleteEdge ( V src, V dest, E edge )
*		-> Removes a link between two Vertices
*	BreadthFirst ( void ( *visit ) ( V data ) )
*		-> A traversal function used to explore all neighbors before proceeding
*	DepthFirst ( void ( *visit ) ( V data ) )
*		-> A traversal function used to go as far down a path as possible before moving on
*	Purge ( )
*		-> Clears out all Edges and Vertices
*	const bool isEmpty ( ) const
*		-> Returns true if the graph has no vertices
*	const int Size ( ) const
*		-> Returns the number of vertices
*	ResetProcessed ( )
*		-> Resets all Vertices to not processed (called after traversal)
*	list < Vertex < V, E > > getVertices ( ) const
*		-> A getter for the list of vertices
*************************************************************************/
template <typename V, typename E>
class Graph
{
public:
	Graph();
	Graph(const Graph<V, E>& copy);
	Graph(Graph<V, E>&& copy) noexcept;
	Graph<V, E>& operator=(const Graph<V, E>& rhs);
	Graph<V, E>& operator=(Graph<V, E>&& rhs) noexcept;
	~Graph();

	const Vertex<V, E>& operator[](const V& index) const;
	Vertex<V, E>& operator[](const V& index);
	const Vertex<V, E>& operator[](const int& index) const;
	Vertex<V, E>& operator[](const int& index);

	int getVertexIndex(V src) const;

	const bool containsVertex(const V data) const;
	const bool containsEdge(V src, V dest, E edge, int weight) const;
	const bool containsEdge(V src, V dest) const;

	void InsertVertex(V data);
	void DeleteVertex(V data);
	void InsertEdge(V src, V dest, E edge, int weight);
	void DeleteEdge(V src, V dest, E edge);

	void BreadthFirst(void(*visit)(V data));
	void DepthFirst(void(*visit)(V data));

	void Purge();
	const bool isEmpty() const;
	const int Size() const;

	void ResetProcessed();
	list<Vertex<V, E>> getVertices() const;

private:
	list<Vertex<V, E>> m_vertices;
};

/**********************************************************************
* Purpose:
*	-> This is the default ctor for Graph
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Graph is created!
************************************************************************/
template<typename V, typename E>
inline Graph<V, E>::Graph() : m_vertices(list<Vertex<V, E>>())
{
}

/**********************************************************************
* Purpose:
*	-> This is the copy ctor for Graph
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Graph is created based on an old Graph (not stolen)!
************************************************************************/
template<typename V, typename E>
inline Graph<V, E>::Graph(const Graph<V, E>& copy) : m_vertices(copy.m_vertices)
{
}

/**********************************************************************
* Purpose:
*	-> This is the copy ctor for Graph
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Graph is created based on an old Graph (is stolen)!
************************************************************************/
template<typename V, typename E>
inline Graph<V, E>::Graph(Graph<V, E>&& copy) noexcept : m_vertices(std::move(copy.m_vertices))
{
	copy.m_vertices = list<Vertex<V, E>>();
}

/**********************************************************************
* Purpose:
*	-> This is the copy assignment operator for Graph
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> the lhs graph is assigned to the rhs graph values (not stolen)
************************************************************************/
template<typename V, typename E>
inline Graph<V, E>& Graph<V, E>::operator=(const Graph<V, E>& rhs)
{
	if (this != &rhs)
	{
		m_vertices.clear();
		m_vertices = rhs.m_vertices;
	}
	return *this;
}

/**********************************************************************
* Purpose:
*	-> This is the move assignment operator for Graph
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> the lhs graph is assigned to the rhs graph values (is stolen)
************************************************************************/
template<typename V, typename E>
inline Graph<V, E>& Graph<V, E>::operator=(Graph<V, E>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_vertices.clear();
		m_vertices = std::move(rhs.m_vertices);
		rhs.m_vertices = list<Vertex<V, E>>();
	}
	return *this;
}

/**********************************************************************
* Purpose:
*	-> This is the destructor for Graph
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Purge() is called and the list is defaulted
************************************************************************/
template<typename V, typename E>
inline Graph<V, E>::~Graph()
{
	Purge();
	m_vertices = list<Vertex<V, E>>();
}

/**********************************************************************
* Purpose:
*	-> This instantiates Vertex objects
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A new Vertex is added to the list!
************************************************************************/
template<typename V, typename E>
inline void Graph<V, E>::InsertVertex(V data)
{
	m_vertices.push_back(Vertex<V, E>(data));
}

/**********************************************************************
* Purpose:
*	-> This removes Vertex objects from the list
*
* Precondition:
*	-> The Vertex must be inside the list
*
* Postcondition:
*	-> A Vertex object was deleted!
************************************************************************/
template<typename V, typename E>
inline void Graph<V, E>::DeleteVertex(V data)
{
	bool found = false;

	for (auto it = m_vertices.begin(); it != m_vertices.end();)
	{
		if (it->getData() == data)
		{
			found = true;
			it = m_vertices.erase(it);
		}
		else
			++it;
	}

	if (!found)
		throw std::invalid_argument("Given V data was not found\n");
}

/**********************************************************************
* Purpose:
*	-> This connects two Vertex objects
*
* Precondition:
*	-> The Vertices must be inside the list,
*	   the Edge must not have been created prior,
*      src and dest Vertices must be different,
*	   the weight must be positive
*
* Postcondition:
*	-> An Edge/Arc was created!
************************************************************************/
template<typename V, typename E>
inline void Graph<V, E>::InsertEdge(V src, V dest, E edge, int weight)
{
	typename list<Vertex<V, E>>::iterator srcIt = m_vertices.end();
	typename list<Vertex<V, E>>::iterator destIt = m_vertices.end();

	for (auto it = m_vertices.begin(); it != m_vertices.end(); ++it)
	{
		if (it->getData() == src)
			srcIt = it;
		else if (it->getData() == dest)
			destIt = it;
	}

	if (srcIt != m_vertices.end() && destIt != m_vertices.end() && !srcIt->AlreadyCreatedEdge(dest, edge, weight))
	{
		srcIt->addEdge(edge, weight, &*destIt);
		destIt->addEdge(edge, weight, &*srcIt);
	}
	else
		throw invalid_argument("Error retrieving given src/dest OR Error due to the attempt to instantiate an already created arc.");
}

/**********************************************************************
* Purpose:
*	-> This severes two connected Vertex objects
*
* Precondition:
*	-> The Vertices must be inside the list and the Edge must exist
*
* Postcondition:
*	-> An Edge/Arc was removed!
************************************************************************/
template<typename V, typename E>
inline void Graph<V, E>::DeleteEdge(V src, V dest, E edge)
{
	bool found = false;

	for (auto it = m_vertices.begin(); it != m_vertices.end(); ++it)
		if (it->getData() == src)
			found = it->UnlinkVertices(src, dest, edge);

	if (!found)
		throw std::invalid_argument("Given edge was not found\n");
}

/**********************************************************************
* Purpose:
*	-> This traverses the Graph by visiting all neighbors before moving on.
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A breadth-first traverse has occurred!
************************************************************************/
template<typename V, typename E>
inline void Graph<V, E>::BreadthFirst(void(*visit)(V data))
{
	queue<Vertex<V, E>*> vertices;

	for (auto it = m_vertices.begin(); it != m_vertices.end(); ++it)
	{
		if (!it->getProcessed())
		{
			it->setProcessed(true);
			vertices.push(&*it);
		}

		while (!vertices.empty())
		{
			Vertex<V, E>* visitor = vertices.front();
			vertices.pop();
			visit(visitor->getData());
			visitor->QueuePushEdges(vertices);
		}
	}
	ResetProcessed();
}

/**********************************************************************
* Purpose:
*	-> This traverses the Graph by going as far down a path as possible
*	   before moving on.
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> A depth-first traverse has occurred!
************************************************************************/
template<typename V, typename E>
inline void Graph<V, E>::DepthFirst(void(*visit)(V data))
{
	stack<Vertex<V, E>*> vertices;
	for (auto it = m_vertices.begin(); it != m_vertices.end(); ++it)
	{
		if (!it->getProcessed())
		{
			it->setProcessed(true);
			vertices.push(&*it);
		}

		while (!vertices.empty())
		{
			Vertex<V, E>* visitor = vertices.top();
			vertices.pop();
			visit(visitor->getData());
			visitor->StackPushEdges(vertices);
		}
	}
	ResetProcessed();
}

/**********************************************************************
* Purpose:
*	-> This clears all vertices inside the graph
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> The graph is empty!
************************************************************************/
template<typename V, typename E>
inline void Graph<V, E>::Purge()
{
	m_vertices.clear();
}

/**********************************************************************
* Purpose:
*	-> This checks to see if the m_vertices list is empty
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Returns true or false!
************************************************************************/
template<typename V, typename E>
inline const bool Graph<V, E>::isEmpty() const
{
	return m_vertices.empty();
}

template<typename V, typename E>
inline const int Graph<V, E>::Size() const
{
	return m_vertices.size();
}

/**********************************************************************
* Purpose:
*	-> A getter that returns the list of Vertex objects
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Returns m_vertices!
************************************************************************/
template<typename V, typename E>
inline list<Vertex<V, E>> Graph<V, E>::getVertices() const
{
	return m_vertices;
}

/**********************************************************************
* Purpose:
*	-> A boolean that returns true if it contains a specific Vertex object
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Returns true or false!
************************************************************************/
template<typename V, typename E>
inline const bool Graph<V, E>::containsVertex(const V data) const
{
	bool contains = false;

	for (auto it = m_vertices.begin(); it != m_vertices.end(); ++it)
		if (it->getData() == data)
			contains = true;

	return contains;
}

/**********************************************************************
* Purpose:
*	-> A boolean that returns true if it contains a specific Edge object
*	   (connection between two Vertex objects)
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Returns true or false!
************************************************************************/
template<typename V, typename E>
inline const bool Graph<V, E>::containsEdge(V src, V dest, E edge, int weight) const
{
	bool contains = false;
	for (auto it = m_vertices.begin(); it != m_vertices.end(); ++it)
	{
		if (it->getData() == src)
			contains = it->AlreadyCreatedEdge(dest, edge, weight);
	}
	return contains;
}

/**********************************************************************
* Purpose:
*	-> A boolean that returns true if it contains a specific Edge object
*	   (connection between two Vertex objects)
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> Returns true or false!
************************************************************************/
template<typename V, typename E>
inline const bool Graph<V, E>::containsEdge(V src, V dest) const
{
	bool contains = false;
	for (auto it = m_vertices.begin(); it != m_vertices.end(); ++it)
	{
		if (it->getData() == src)
			contains = it->AlreadyCreatedEdge(dest);
	}
	return contains;
}

/**********************************************************************
* Purpose:
*	-> Looks for the location of a given vertex
*
* Precondition:
*	-> The passed in V data must be inside the graph
*
* Postcondition:
*	-> Returns an int corresponding to the index of a Vertex!
************************************************************************/
template<typename V, typename E>
inline int Graph<V, E>::getVertexIndex(V src) const
{
	int index = 0;
	bool found = false;

	for (auto it = m_vertices.begin(); it != m_vertices.end(); ++it)
	{
		if (it->getData() == src)
			return index;
		else
			++index;
	}

	throw std::invalid_argument("Data wasn't found");
}

/**********************************************************************
* Purpose:
*	-> A subscript operator for Graph
*
* Precondition:
*	-> index must be positive and within the number of elements m_vertices has.
*
* Postcondition:
*	-> Returns the vertex located at the indicated index!
************************************************************************/
template<typename V, typename E>
inline const Vertex<V, E>& Graph<V, E>::operator[](const V& index) const
{
	for (const auto& vertex : m_vertices)
		if (vertex.getData() == index)
			return vertex;

	throw std::invalid_argument("index not found");
}

/**********************************************************************
* Purpose:
*	-> Non-const subscript operator that takes in a key
*
* Precondition:
*	-> The passed in V data must be inside the graph
*
* Postcondition:
*	-> Returns a ref to the object passed in
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>& Graph<V, E>::operator[](const V& index)
{
	for (auto& vertex : m_vertices)
		if (vertex.getData() == index)
			return vertex;

	throw std::invalid_argument("index not found");
}

/**********************************************************************
* Purpose:
*	-> const subscript operator that takes in an int
*
* Precondition:
*	-> The passed in index must be within range of m_vertices
*
* Postcondition:
*	-> Returns a ref to the object passed in
************************************************************************/
template<typename V, typename E>
inline const Vertex<V, E>& Graph<V, E>::operator[](const int& index) const
{
	auto it = m_vertices.begin();
	int count = 0;
	while (it != m_vertices.end() && count != index)
	{
		++it;
		++count;
	}
	return *it;
}

/**********************************************************************
* Purpose:
*	-> non-const subscript operator that takes in an int
*
* Precondition:
*	-> The passed in index must be within range of m_vertices
*
* Postcondition:
*	-> Returns a ref to the object passed in
************************************************************************/
template<typename V, typename E>
inline Vertex<V, E>& Graph<V, E>::operator[](const int& index)
{
	auto it = m_vertices.begin();
	int count = 0;
	while (it != m_vertices.end() && count != index)
	{
		++it;
		++count;
	}
	return *it;
}

/**********************************************************************
* Purpose:
*	-> Resets all vertices inside m_vertices to not processed
*
* Precondition:
*	-> None
*
* Postcondition:
*	-> You can traverse the Graph again!
************************************************************************/
template<typename V, typename E>
inline void Graph<V, E>::ResetProcessed()
{
	for (typename list<Vertex<V, E>>::iterator iter = m_vertices.begin(); iter != m_vertices.end(); ++iter)
	{
		iter->setProcessed(false);
	}
}

#endif