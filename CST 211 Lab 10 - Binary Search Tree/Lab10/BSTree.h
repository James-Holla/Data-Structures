/*************************************************************
* Author: James Holland
* Filename: BSTree.h
* Date Created:  2/2/26
* Modifications: 2/5/26 - Applied Coding Standard
**************************************************************/
#include "BSNode.h"
#include <queue>
#ifndef BSTREE_H
#define BSTREE_H
/************************************************************************
* Class: BSTree
*
* Purpose: This class creates a binary search tree of BSNode<T> objects
*
* Manager functions:
* BSNode ( )
*	-> m_root is set as nullptr
* BSNode ( const BSNode<T>& copy )
*	-> A recursive helper function is called (CopyCtorAndAssignmentHelper)
*	   and the entire tree is copied
* BSNode ( BSNode<T>&& copy ) noexcept
* BSNode<T> & operator = ( const BSNode<T>& rhs )
*	-> A recursive helper function is called (CopyCtorAndAssignmentHelper)
*	   and the entire tree is copied
* BSNode<T> & operator = ( BSNode<T>&& rhs ) noexcept
* ~BSNode ( )
*	-> Purge is called && m_root is set back to nullptr
* 
* Methods:
*	******************* Public Methods *******************
* 
*	-> Insert ( T data ) 
*		-> Holds an if statement regarding if the node will be the root or not.
*		   if it isn't, it will call the private Insert function
*	-> T Delete ( T data )
*		-> Uses two private functions: one for finding the target data and one for the southeast-most node
*		   After finding target, it either deletes it and sets the pointer to nullptr (if target is leaf),
		   otherwise, it calls another recursive function to find the southeast-most node and replace the node
*	-> Purge ( )
*		-> Function that clears the entire tree.
*	-> int Height ( )
*		-> Recursive function that returns the depth of the tree
*	-> InOrder ( void ( *visit ) ( T data ) )
*		-> Calls private helper function InOrder
*	-> PreOrder ( void ( *visit ) ( T data ) )
*		-> Calls private helper function PreOrder
*	-> PostOrder ( void ( *visit ) ( T data ) )
*		-> Calls private helper function PostOrder
*	-> BreadthFirst ( void ( *visit ) ( T data ) )
*		-> Calls private helper function BreadthFirst
*	-> bool isEmpty ( ) const
*		-> Function is purely used for testing, returns if m_root is nullptr
*	-> T getRight ( ) const
*		-> Function is purely used for testing, returns if m_root->m_right->m_data
*	-> getLeft ( ) const
*		-> Function is purely used for testing, returns if m_root->m_left->m_data
* 
*	******************* Private Helper Methods *******************
* 
*	-> InOrder ( BSNode<T>* root , void ( *visit ) ( T data ) )
*		-> Recursive traversal function that reads the tree from "left-to-right"
*	-> PreOrder ( BSNode<T>* root , void ( *visit ) ( T data ) )
*		-> Recursive traversal function that reads the tree from the root, to the left branch, then the right branch
*	-> PostOrder ( BSNode<T>* root , void ( *visit ) ( T data ) )
*		-> Recursive traversal function that reads the tree from the bottom left, to the left branch, then all of the right branch, then root
*	-> BreadthFirst ( BSNode<T>* root , void ( *visit ) ( T data ) )
*		-> Iterative traversal function that reads the tree "left-to-right, top-to-bottom"
*	-> CopyCtorAndAssignmentHelper ( const BSNode<T>* copy )
*		-> Very simple recursive function that traverses the copied tree in such a way that the new tree
*		   will look exactly like it containing the same data
*	-> Insert ( BSNode<T>* root , T data )
*		-> An if-else if-else block that gets called when the node isn't the root. The recursive-nature of
*		   this function allows easy traversal down to the bottom of three where it's expected.
*	-> int Height ( BSNode<T>* root ) const
*		-> A recursive function that creates subtrees down the left and right branches allowing an std::max call to see which side is bigger
*	-> BSNode<T>*& SearchForTarget ( BSNode<T>*& root , const T data ) const
*		-> A recursive function created for the Delete function. In the function, there are 4 if statements that either move the root or return
*		   the target node, OR throw if there is no target node found.
*	-> BSNode<T>*& SouthEastMostNode ( BSNode<T>*& root ) const
*		-> A recursive function created for the Delete and Purge functions. This function calls itself every time it sees a node path until it reaches
*		   the farthest down and right it can possibly go. This guarantees a return of a leaf node.
*
*************************************************************************/
template <typename T>
class BSTree
{
public:
	BSTree();
	BSTree(const BSTree<T>& copy);
	BSTree(BSTree<T>&& copy) noexcept;
	BSTree<T>& operator=(const BSTree<T>& rhs);
	BSTree<T>& operator=(BSTree<T>&& rhs) noexcept;
	~BSTree();

	void Insert(T data);
	T Delete(T data);

	void Purge();
	int Height() const;
	void InOrder(void (*visit)(T data));
	void PreOrder(void (*visit)(T data));
	void PostOrder(void (*visit)(T data));
	void BreadthFirst(void (*visit)(T data));

	bool isEmpty() const; // only used for testing
	T getRight() const; // only used for testing
	T getLeft() const; // only used for testing
private:
	BSNode<T>* m_root;

	void InOrder(BSNode<T>* root, void (*visit)(T data));
	void PreOrder(BSNode<T>* root, void (*visit)(T data));
	void PostOrder(BSNode<T>* root, void (*visit)(T data));
	void BreadthFirst(BSNode<T>* root, void (*visit)(T data));
	void CopyCtorAndAssignmentHelper(const BSNode<T>* copy);
	void Insert(BSNode<T>*& root, T data);
	int Height(BSNode<T>* root) const;
	BSNode<T>*& SearchForTarget(BSNode<T>*& root, const T data) const;
	BSNode<T>*& SouthEastMostNode(BSNode<T>*& root) const;
};

/**********************************************************************
* Purpose: This is the default ctor for BSTree
*
* Precondition: None
*
* Postcondition: A new Tree is constructed with default data (m_root == nullptr)
************************************************************************/
template<typename T>
inline BSTree<T>::BSTree(): m_root(nullptr)
{
}

/**********************************************************************
* Purpose: This is the copy ctor for BSTree
*
* Precondition: None
*
* Postcondition: A new BSTree is constructed using the data from another BSTree
************************************************************************/
template<typename T>
inline BSTree<T>::BSTree(const BSTree<T>& copy): m_root(nullptr)
{
	if (copy.m_root) // if the copy is nullptr, we won't need the function overhead ( O(1) grind )
		CopyCtorAndAssignmentHelper(copy.m_root);
}

/**********************************************************************
* Purpose: This is the move ctor for BSTree
*
* Precondition: None
*
* Postcondition: A new BSTree is constructed using the data from another BSTree 
*                (steals m_roots address and nulls out copy.m_root)
************************************************************************/
template<typename T>
inline BSTree<T>::BSTree(BSTree<T>&& copy) noexcept: m_root(std::move(copy.m_root))
{
	copy.m_root = nullptr;
}

/**********************************************************************
* Purpose: This is the op equals for BSTree
*
* Precondition: None
*
* Postcondition: An instantiated BSTree is assigned a copy of another BSTree 
*                (Creating a deep copy)
************************************************************************/
template<typename T>
inline BSTree<T>& BSTree<T>::operator=(const BSTree<T>& rhs)
{
	if (this != &rhs)
	{
		Purge();
		if (rhs.m_root)
			CopyCtorAndAssignmentHelper(rhs.m_root);
	}
	return *this;
}

/**********************************************************************
* Purpose: This is the CopyCtorAndAssignmentHelper function
*
* Precondition: None
*
* Postcondition: This function recursively creates a whole
*			     other BSTree BSNode-by-BSNode to force a deep copy
************************************************************************/
template<typename T>
inline void BSTree<T>::CopyCtorAndAssignmentHelper(const BSNode<T>* copy)
{
	if (copy)
	{
		Insert(copy->m_data);
		
		if (copy->m_left)
			CopyCtorAndAssignmentHelper(copy->m_left);
		if (copy->m_right)
			CopyCtorAndAssignmentHelper(copy->m_right);
	}
}

/**********************************************************************
* Purpose: This is the move op equals for BSTree
*
* Precondition: None
*
* Postcondition: An instantiated BSTree is assigned a copy of another BSTree
*                (steals m_roots address and nulls out copy.m_root)
************************************************************************/
template<typename T>
inline BSTree<T>& BSTree<T>::operator=(BSTree<T>&& rhs) noexcept
{
	if (this != &rhs)
	{
		Purge();
		m_root = std::move(rhs.m_root);
		rhs.m_root = nullptr;
	}
	return *this;
}

/**********************************************************************
* Purpose: This is the dtor for BSTree
*
* Precondition: None
*
* Postcondition: The purge function is called and m_root is defaulted!
************************************************************************/
template<typename T>
inline BSTree<T>::~BSTree()
{
	Purge();
	m_root = nullptr;
}

/**********************************************************************
* Purpose: This is the public Insert function
*
* Precondition: None
*
* Postcondition: Either a root node is instantiated or the private
*				 helper is called
************************************************************************/
template<typename T>
inline void BSTree<T>::Insert(T data)
{
	if (m_root)
		Insert(m_root, data);
	else
		m_root = new BSNode<T>(data);
}

/**********************************************************************
* Purpose: This is the private Insert function
*
* Precondition: None
*
* Postcondition: The if-else if-else block forces the root parameter
*				 to travel down the tree until it points at a nullptr
*				 and it creates a new node in the correct spot
************************************************************************/
template<typename T>
inline void BSTree<T>::Insert(BSNode<T>*& root, T data)
{
	if (!root) // leaf node KACHING (cash register noise)
		root = new BSNode<T>(data);
	else if (root->m_data > data) // if data is less than
		Insert(root->m_left, data);
	else // if data is greater than or equal to
		Insert(root->m_right, data);
}

/**********************************************************************
* Purpose: This is the Delete function
*
* Precondition: None
*
* Postcondition: The first function called searches for the target given'
*				 by the parameter. After found, we determine whether the
*				 node is a leaf node or a parent of any other nodes.
*				 If it is a parent, we call another function that replaces the data
*				 of the target node with the southeast-most node.
************************************************************************/
template<typename T>
inline T BSTree<T>::Delete(T data)
{
	BSNode<T>*& target = SearchForTarget(m_root, data);
 
	if (!target->m_left && !target->m_right) // target is a leaf node
	{
		T deleted = target->m_data;
		delete target;
		target = nullptr;
		return deleted;
	}

	else // target isn't a leaf node
	{
		T deleted = target->m_data;

		BSNode<T>*& replacement = SouthEastMostNode(m_root);
		target->m_data = replacement->m_data;

		delete replacement;
		replacement = nullptr;

		return deleted;
	}
}

/**********************************************************************
* Purpose: This is the private SearchForTarget function
*
* Precondition: The data given MUST be inside the tree
*
* Postcondition: This recursively calls itself every time it sees a node
*				 and when it does (hopefully) find the data, it returns that
*				 node by pointer-reference
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::SearchForTarget(BSNode<T>*& root, const T data) const
{
	if (!root)
		throw Exception("Error: Couldn't find target.");
	else if (root->m_data < data)
		return SearchForTarget(root->m_right, data);
	else if (root->m_data > data)
		return SearchForTarget(root->m_left, data);
	else // current root is target
		return root;
}

/**********************************************************************
* Purpose: This is the private SouthEastMostNode function
*
* Precondition: None
*
* Postcondition: This recursively calls itself until it can't move left or right
*				 (forcing the node to return itself if it's the bottom-right)
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::SouthEastMostNode(BSNode<T>*& root) const
{
	if (root->m_right)
		SouthEastMostNode(root->m_right);
	else if (root->m_left)
		SouthEastMostNode(root->m_left);
	else
		return root;
}

/**********************************************************************
* Purpose: This is the Purge function
*
* Precondition: None
*
* Postcondition: This function calls SouthEastMostNode until m_root is deleted
*				 (Clears the entire tree of all data and nodes)
************************************************************************/
template<typename T>
inline void BSTree<T>::Purge()
{
	while (m_root)
	{
		BSNode<T>*& travel = SouthEastMostNode(m_root);
		delete travel;
		travel = nullptr;
	}
}

/**********************************************************************
* Purpose: This is the public Height function
*
* Precondition: None
*
* Postcondition: This function calls the private Height function
************************************************************************/
template<typename T>
inline int BSTree<T>::Height() const
{
	return Height(m_root);
}

/**********************************************************************
* Purpose: This is the private Height function
*
* Precondition: None
*
* Postcondition: This function recursively calls itself, initializing the left
*				 and right integers (height of the subtrees) until it can't anymore.
*				 After it finishes, it returns the max of the two subtrees and adds 1
************************************************************************/
template<typename T>
inline int BSTree<T>::Height(BSNode<T>* root) const
{
	if (!root)
		return -1;
	else
	{
		int left = Height(root->m_left);
		int right = Height(root->m_right);
		return std::max(left, right) + 1;
	}
}

/**********************************************************************
* Purpose: This is the public InOrder function
*
* Precondition: None
*
* Postcondition: This function calls the private InOrder function
************************************************************************/
template<typename T>
inline void BSTree<T>::InOrder(void(*visit)(T data))
{
	InOrder(m_root, visit);
}

/**********************************************************************
* Purpose: This is the public PreOrder function
*
* Precondition: None
*
* Postcondition: This function calls the private PreOrder function
************************************************************************/
template<typename T>
inline void BSTree<T>::PreOrder(void(*visit)(T data))
{
	PreOrder(m_root, visit);
}

/**********************************************************************
* Purpose: This is the public PostOrder function
*
* Precondition: None
*
* Postcondition: This function calls the private PostOrder function
************************************************************************/
template<typename T>
inline void BSTree<T>::PostOrder(void(*visit)(T data))
{
	PostOrder(m_root, visit);
}

/**********************************************************************
* Purpose: This is the public BreadthFirst function
*
* Precondition: None
*
* Postcondition: This function calls the private BreadthFirst function
************************************************************************/
template<typename T>
inline void BSTree<T>::BreadthFirst(void(*visit)(T data))
{
	BreadthFirst(m_root, visit);
}

/**********************************************************************
* Purpose: This is the isEmpty function
*
* Precondition: None
*
* Postcondition: This function returns whether m_root is nullptr or not
************************************************************************/
template<typename T>
inline bool BSTree<T>::isEmpty() const
{
	return m_root == nullptr;
}

/**********************************************************************
* Purpose: This is the getRight function
*
* Precondition: There MUST be data inside of m_root && m_roots right ptr
*
* Postcondition: This function returns the data to the right of m_root
************************************************************************/
template<typename T>
inline T BSTree<T>::getRight() const
{
	if (!m_root->m_right)
		throw Exception("No data on right.");
	return m_root->m_right->m_data;
}

/**********************************************************************
* Purpose: This is the getLeft function
*
* Precondition: There MUST be data inside of m_root && m_roots left ptr
*
* Postcondition: This function returns the data to the left of m_root
************************************************************************/
template<typename T>
inline T BSTree<T>::getLeft() const
{
	if (!m_root->m_left)
		throw Exception("No data on left.");
	return m_root->m_left->m_data;
}

/**********************************************************************
* Purpose: This is the private InOrder function
*
* Precondition: None
*
* Postcondition: This function recursively calls itself where it visits
*				 the left, then itself, then the right.
************************************************************************/
template<typename T>
inline void BSTree<T>::InOrder(BSNode<T>* root, void(*visit)(T data))
{
	if (root->m_left)
		InOrder(root->m_left, visit);
	if (root)
		visit(root->m_data);
	if (root->m_right)
		InOrder(root->m_right, visit);
}

/**********************************************************************
* Purpose: This is the private PreOrder function
*
* Precondition: None
*
* Postcondition: This function recursively calls itself where it visits
*				 itself, then the left, then the right.
************************************************************************/
template<typename T>
inline void BSTree<T>::PreOrder(BSNode<T>* root, void(*visit)(T data))
{
	if (root)
		visit(root->m_data);
	if (root->m_left)
		PreOrder(root->m_left, visit);
	if (root->m_right)
		PreOrder(root->m_right, visit);
}

/**********************************************************************
* Purpose: This is the private PostOrder function
*
* Precondition: None
*
* Postcondition: This function recursively calls itself where it visits
*				 the left, then the right, then itself.
************************************************************************/
template<typename T>
inline void BSTree<T>::PostOrder(BSNode<T>* root, void(*visit)(T data))
{
	if (root->m_left)
		PostOrder(root->m_left, visit);
	if (root->m_right)
		PostOrder(root->m_right, visit);
	if (root)
		visit(root->m_data);
}

/**********************************************************************
* Purpose: This is the private BreadthFirst function
*
* Precondition: None (it's advised to call this when at least the root has data)
*
* Postcondition: This function uses a queue to store pointers
*				 to the nodes inside of the BSTree. The buffer holds the 
*				 dequeued node, visits it, then proceeds to enqueue its 
*				 children (if any). This proceeds until the queue is empty
************************************************************************/
template<typename T>
inline void BSTree<T>::BreadthFirst(BSNode<T>* root, void(*visit)(T data))
{
	std::queue<BSNode<T>*> nodeHolder;

	if (root)
		nodeHolder.push(root);

	while (!nodeHolder.empty())
	{
		BSNode<T>* buffer = nodeHolder.front();
		nodeHolder.pop();
		visit(buffer->m_data);
		if (buffer->m_left)
			nodeHolder.push(buffer->m_left);
		if (buffer->m_right)
			nodeHolder.push(buffer->m_right);
	}
}

#endif