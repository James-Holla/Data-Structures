/*************************************************************
* Author: James Holland
* Filename: BSTree.h
* Date Created:  2/2/26
* Modifications: 2/5/26 - Applied Coding Standard
*				 2/17/26 - Modified Tree to be an AVL
**************************************************************/
#include "BSNode.h"
#include <queue>
#ifndef BSTREE_H
#define BSTREE_H

/************************************************************************
* Class: BSTree
*
* Purpose: This class creates an AVL binary search tree of BSNode<T> objects
*
* Manager functions:
* BSNode ( )
*	-> m_root is set as nullptr
* BSNode ( const BSNode<T>& copy )
*	-> A recursive helper function is called (CopyTree) and the entire tree is copied
* BSNode ( BSNode<T>&& copy ) noexcept
* BSNode<T> & operator = ( const BSNode<T>& rhs )
*	-> A recursive helper function is called (CopyTree) and the entire tree is copied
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
*	-> Delete ( T data )
*		-> Calls private AVLDelete Function
*	-> Purge ( )
*		-> Calls private Purge Function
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
*	-> CopyTree ( const BSNode<T>* copy )
*		-> Very simple recursive function that traverses the copied tree in such a way that the new tree
*		   will look exactly like it containing the same data
*	-> BSNode<T>*& AVLInsert ( BSNode<T>*& root , BSNode<T>*& newPtr , bool& taller )
*		-> A private insertion function that uses switch cases based on the current balance of each node (recursively traverses tree until we insert the data)
*	-> int Height ( BSNode<T>* root ) const
*		-> A recursive function that creates subtrees down the left and right branches allowing an std::max call to see which side is bigger
* 
*	BSNode<T>*& AVLDelete(BSNode<T>*& root, T deleteKey, bool& shorter, bool& success);
*		-> Recursive delete function that forces the tree to self-balance while looking for the target node
*	BSNode<T>*& DeleteRightBalance(BSNode<T>*& root, bool& shorter);
*		-> Gets called during a deletion to ensure the tree is balanced after the deletion of the node
*	BSNode<T>*& DeleteLeftBalance(BSNode<T>*& root, bool& shorter);
*		-> Gets called during a deletion to ensure the tree is balanced after the deletion of the node
*	BSNode<T>*& LeftBalance(BSNode<T>*& root, bool& taller); // when the root is left-heavy
*		-> Gets called during an insertion to ensure the tree is balanced after the insertion of the new node
*	BSNode<T>*& RightBalance(BSNode<T>*& root, bool& taller); // when the root is right-heavy
*		-> Gets called during an insertion to ensure the tree is balanced after the insertion of the new node
*	BSNode<T>*& RotateLeft(BSNode<T>*& root);
*		-> A function where you use a temporary node pointer to shuffle the nodes around to balance the tree 
*	BSNode<T>*& RotateRight(BSNode<T>*& root);
*		-> A function where you use a temporary node pointer to shuffle the nodes around to balance the tree 
*   Purge(BSNode<T>* root);
*		-> Recursively travels down the tree and deletes from leaf node all the way to root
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
	void Delete(T data);
	void Purge();
	int Height() const;
	void InOrder(void (*visit)(T data));
	void PreOrder(void (*visit)(T data));
	void PostOrder(void (*visit)(T data));
	void BreadthFirst(void (*visit)(T data));

private:
	BSNode<T>* m_root;

	void InOrder(BSNode<T>* root, void (*visit)(T data));
	void PreOrder(BSNode<T>* root, void (*visit)(T data));
	void PostOrder(BSNode<T>* root, void (*visit)(T data));
	void BreadthFirst(BSNode<T>* root, void (*visit)(T data));
	void CopyTree(const BSNode<T>* copy);
	int Height(BSNode<T>* root) const;


	BSNode<T>*& AVLInsert(BSNode<T>*& root, BSNode<T>*& newPtr, bool& taller);
	BSNode<T>*& AVLDelete(BSNode<T>*& root, T deleteKey, bool& shorter, bool& success);

	BSNode<T>*& DeleteRightBalance(BSNode<T>*& root, bool& shorter);
	BSNode<T>*& DeleteLeftBalance(BSNode<T>*& root, bool& shorter);

	BSNode<T>*& LeftBalance(BSNode<T>*& root, bool& taller); // when the root is left-heavy
	BSNode<T>*& RightBalance(BSNode<T>*& root, bool& taller); // when the root is right-heavy

	BSNode<T>*& RotateLeft(BSNode<T>*& root);
	BSNode<T>*& RotateRight(BSNode<T>*& root);

	void Purge(BSNode<T>* root);
};

/**********************************************************************
* Purpose: This is the default ctor for BSTree
*
* Precondition: None
*
* Postcondition: A new Tree is constructed with default data (m_root == nullptr)
************************************************************************/
template<typename T>
inline BSTree<T>::BSTree() : m_root(nullptr)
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
inline BSTree<T>::BSTree(const BSTree<T>& copy) : m_root(nullptr)
{
	if (copy.m_root) // if the copy is nullptr, we won't need the function overhead ( O(1) grind )
		CopyTree(copy.m_root);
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
inline BSTree<T>::BSTree(BSTree<T>&& copy) noexcept : m_root(std::move(copy.m_root))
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
			CopyTree(rhs.m_root);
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
inline void BSTree<T>::CopyTree(const BSNode<T>* copy)
{
	if (copy)
	{
		Insert(copy->m_data);

		if (copy->m_left)
			CopyTree(copy->m_left);
		if (copy->m_right)
			CopyTree(copy->m_right);
	}
}

/**********************************************************************
* Purpose: This is the Insertion function for the AVL BS Tree
*
* Precondition: None
*
* Postcondition: A new node is inserted at a leaf node and the tree is balanced
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::AVLInsert(BSNode<T>*& root, BSNode<T>*& newPtr, bool& taller)
{
	if (!root)
	{
		root = newPtr;
		taller = true;
		return root;
	}

	if (newPtr->m_data < root->m_data)
	{
		root->m_left = AVLInsert(root->m_left, newPtr, taller);
		if (taller)
		{
			switch (root->m_bal)
			{
			case BSNode<T>::Balance::LH:
			{
				root = LeftBalance(root, taller);
				break;
			}
			case BSNode<T>::Balance::EH:
			{
				root->m_bal = BSNode<T>::Balance::LH;
				break;
			}
			case BSNode<T>::Balance::RH:
			{
				root->m_bal = BSNode<T>::Balance::EH;
				taller = false;
				break;
			}
			}
		}
	}

	else
	{
		root->m_right = AVLInsert(root->m_right, newPtr, taller);
		if (taller)
		{
			switch (root->m_bal)
			{
			case BSNode<T>::Balance::LH:
			{
				root->m_bal = BSNode<T>::Balance::EH;
				taller = false;
				break;
			}
			case BSNode<T>::Balance::EH:
			{
				root->m_bal = BSNode<T>::Balance::RH;
				break;
			}
			case BSNode<T>::Balance::RH:
			{
				root = RightBalance(root, taller);
				break;
			}
			}
		}
	}

	return root;
}

/**********************************************************************
* Purpose: This is the Delete function for the AVL BS Tree
*
* Precondition: The selected data must be in the tree
*
* Postcondition: A target node is found and deleted && the tree is balanced
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::AVLDelete(BSNode<T>*& root, T deleteKey, bool& shorter, bool& success)
{
	if (!root)
	{
		shorter = false;
		success = false;
		throw Exception("Did not find selected data.");
	}
	if (deleteKey < root->m_data)
	{
		root->m_left = AVLDelete(root->m_left, deleteKey, shorter, success);
		if (shorter)
			root = DeleteRightBalance(root, shorter);
	}
	else if (deleteKey > root->m_data)
	{
		root->m_right = AVLDelete(root->m_right, deleteKey, shorter, success);
		if (shorter)
			root = DeleteLeftBalance(root, shorter);
	}
	else
	{
		BSNode<T>* deleteNode = root;
		if (!deleteNode->m_right)
		{
			BSNode<T>* newRoot = root->m_left;
			success = true;
			shorter = true;
			delete deleteNode;
			return newRoot;
		}
		else if (!deleteNode->m_left)
		{
			BSNode<T>* newRoot = root->m_right;
			success = true;
			shorter = true;
			delete deleteNode;
			return newRoot;
		}
		else
		{
			BSNode<T>* exchPtr = root->m_left;
			while (exchPtr->m_right)
				exchPtr = exchPtr->m_right;
			root->m_data = exchPtr->m_data;
			root->m_left = AVLDelete(root->m_left, exchPtr->m_data, shorter, success);
			if (shorter)
				root = DeleteRightBalance(root, shorter);
		}
	}
	return root;
}

/**********************************************************************
* Purpose: This is the right subtree balance function whenever there's a delete
*
* Precondition: None
*
* Postcondition: The right subtree is balanced!
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::DeleteRightBalance(BSNode<T>*& root, bool& shorter)
{
	BSNode<T>* rightTree;
	BSNode<T>* leftTree;

	switch (root->m_bal)
	{
	case BSNode<T>::Balance::LH:
	{
		root->m_bal = BSNode<T>::Balance::EH;
		break;
	}
	case BSNode<T>::Balance::EH:
	{
		root->m_bal = BSNode<T>::Balance::RH;
		shorter = false;
		break;
	}
	case BSNode<T>::Balance::RH:
	{
		rightTree = root->m_right;
		if (rightTree->m_bal == BSNode<T>::Balance::LH)
		{
			leftTree = rightTree->m_left;
			switch (leftTree->m_bal)
			{
			case BSNode<T>::Balance::LH:
			{
				rightTree->m_bal = BSNode<T>::Balance::RH;
				root->m_bal = BSNode<T>::Balance::EH;
				break;
			}
			case BSNode<T>::Balance::EH:
			{
				root->m_bal = BSNode<T>::Balance::EH;
				rightTree->m_bal = BSNode<T>::Balance::EH;
				break;
			}
			case BSNode<T>::Balance::RH:
			{
				root->m_bal = BSNode<T>::Balance::LH;
				rightTree->m_bal = BSNode<T>::Balance::EH;
				break;
			}
			}
			leftTree->m_bal = BSNode<T>::Balance::EH;
			root->m_right = RotateRight(rightTree);
			root = RotateLeft(root);
		}

		else
		{
			switch (rightTree->m_bal)
			{
			case BSNode<T>::Balance::LH:
			{
				throw Exception("Error: You should never see this error (DeleteRightBalance)\n");
			}
			case BSNode<T>::Balance::EH:
			{
				root->m_bal = BSNode<T>::Balance::RH;
				rightTree->m_bal = BSNode<T>::Balance::LH;
				shorter = false;
				break;
			}
			case BSNode<T>::Balance::RH:
			{
				root->m_bal = BSNode<T>::Balance::EH;
				rightTree->m_bal = BSNode<T>::Balance::EH;
				break;
			}
			root = RotateLeft(root);
			}
		}
	}
	}
	return root;
}

/**********************************************************************
* Purpose: This is the left subtree balance function whenever there's a delete
*
* Precondition: None
*
* Postcondition: The left subtree is balanced!
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::DeleteLeftBalance(BSNode<T>*& root, bool& shorter)
{
	BSNode<T>* rightTree;
	BSNode<T>* leftTree;

	switch (root->m_bal)
	{
	case BSNode<T>::Balance::LH:
	{
		leftTree = root->m_left;
		if (leftTree->m_bal == BSNode<T>::Balance::RH)
		{
			rightTree = leftTree->m_right;
			switch (rightTree->m_bal)
			{
			case BSNode<T>::Balance::LH:
			{
				leftTree->m_bal = BSNode<T>::Balance::RH;
				root->m_bal = BSNode<T>::Balance::EH;
				break;
			}
			case BSNode<T>::Balance::EH:
			{
				root->m_bal = BSNode<T>::Balance::EH;
				leftTree->m_bal = BSNode<T>::Balance::EH;
				break;
			}
			case BSNode<T>::Balance::RH:
			{
				root->m_bal = BSNode<T>::Balance::LH;
				leftTree->m_bal = BSNode<T>::Balance::EH;
				break;
			}
			}
			rightTree->m_bal = BSNode<T>::Balance::EH;
			root->m_left = RotateLeft(leftTree);
			root = RotateRight(root);
		}

		else
		{
			switch (leftTree->m_bal)
			{
			case BSNode<T>::Balance::LH:
			{
				root->m_bal = BSNode<T>::Balance::EH;
				leftTree->m_bal = BSNode<T>::Balance::EH;
				break;
			}
			case BSNode<T>::Balance::EH:
			{
				root->m_bal = BSNode<T>::Balance::RH;
				leftTree->m_bal = BSNode<T>::Balance::LH;
				shorter = false;
				break;
			}
			case BSNode<T>::Balance::RH:
			{
				throw Exception("Error: You should never see this error (DeleteLeftBalance)\n");
			}
			root = RotateRight(root);
			}
		}
		break;
	}
	case BSNode<T>::Balance::EH:
	{
		root->m_bal = BSNode<T>::Balance::LH;
		shorter = false;
		break;
	}
	case BSNode<T>::Balance::RH:
	{
		root->m_bal = BSNode<T>::Balance::EH;
		break;
	}
	}
	return root;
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
* Postcondition: A node is created and referenced in the AVLInsert function!
************************************************************************/
template<typename T>
inline void BSTree<T>::Insert(T data)
{
	BSNode<T>* newPtr = new BSNode<T>(data);
	bool taller = false;
	AVLInsert(m_root, newPtr, taller);
}

/**********************************************************************
* Purpose: This is the Delete function
*
* Precondition: None
*
* Postcondition: AVLDelete function is called!
************************************************************************/
template<typename T>
inline void BSTree<T>::Delete(T data)
{
	bool shorter = false;
	bool success = false;
	AVLDelete(m_root, data, shorter, success);
}

/**********************************************************************
* Purpose: This is the insertions left subtree balance function
*
* Precondition: None
*
* Postcondition: The left subtree is balanced after the new node is inserted!
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::LeftBalance(BSNode<T>*& root, bool& taller)
{
	BSNode<T>* rightTree;
	BSNode<T>* leftTree;
	leftTree = root->m_left;
	switch (leftTree->m_bal)
	{
	case BSNode<T>::Balance::LH:
	{
		root->m_bal = BSNode<T>::Balance::EH;
		leftTree->m_bal = BSNode<T>::Balance::EH;
		root = RotateRight(root);
		taller = false;
		break;
	}
	case BSNode<T>::Balance::EH:
	{
		throw Exception("Error: You shouldn't be seeing this (Even Height in LeftBalance(BSNode<T>*& root, bool& taller))\n");
	}
	case BSNode<T>::Balance::RH:
	{
		rightTree = leftTree->m_right;
		switch (rightTree->m_bal)
		{
		case BSNode<T>::Balance::LH:
		{
			root->m_bal = BSNode<T>::Balance::RH;
			leftTree->m_bal = BSNode<T>::Balance::EH;
			break;
		}
		case BSNode<T>::Balance::EH:
		{
			root->m_bal = BSNode<T>::Balance::EH;
			leftTree->m_bal = BSNode<T>::Balance::EH;
			break;
		}
		case BSNode<T>::Balance::RH:
		{
			root->m_bal = BSNode<T>::Balance::EH;
			leftTree->m_bal = BSNode<T>::Balance::LH;
			break;
		}
		} // switch rightTree->bal
		rightTree->m_bal = BSNode<T>::Balance::EH;
		root->m_left = RotateLeft(leftTree);
		root = RotateRight(root);
		taller = false;
	}
	}
	return root;
}

/**********************************************************************
* Purpose: This is the insertions right subtree balance function
*
* Precondition: None
*
* Postcondition: The right subtree is balanced after the new node is inserted!
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::RightBalance(BSNode<T>*& root, bool& taller)
{
	BSNode<T>* leftTree;
	BSNode<T>* rightTree;
	rightTree = root->m_right;
	switch (rightTree->m_bal)
	{
	case BSNode<T>::Balance::LH:
	{ // double rotation
		leftTree = rightTree->m_left;
		switch (leftTree->m_bal)
		{
		case BSNode<T>::Balance::LH:
		{
			root->m_bal = BSNode<T>::Balance::RH;
			rightTree->m_bal = BSNode<T>::Balance::EH;
			break;
		}
		case BSNode<T>::Balance::EH:
		{
			root->m_bal = BSNode<T>::Balance::EH;
			rightTree->m_bal = BSNode<T>::Balance::EH;
			break;
		}
		case BSNode<T>::Balance::RH:
		{
			root->m_bal = BSNode<T>::Balance::EH;
			rightTree->m_bal = BSNode<T>::Balance::LH;
			break;
		}
		}
		leftTree->m_bal = BSNode<T>::Balance::EH;
		root->m_right = RotateRight(rightTree);
		root = RotateLeft(root);
		taller = false;
		break;
	}
	case BSNode<T>::Balance::EH:
	{
		break;
	}
	case BSNode<T>::Balance::RH:
	{ // single rotation
		root->m_bal = BSNode<T>::Balance::EH;
		rightTree->m_bal = BSNode<T>::Balance::EH;
		root = RotateLeft(root);
		taller = false;
		break;
	}
	}
	return root;
}

/**********************************************************************
* Purpose: This is the left rotation function
*
* Precondition: None
*
* Postcondition: The given node has been rotated to the right and is balanced!
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::RotateLeft(BSNode<T>*& root)
{
	BSNode<T>* tempPtr = root->m_right;
	root->m_right = tempPtr->m_left;
	tempPtr->m_left = root;
	return tempPtr;
}

/**********************************************************************
* Purpose: This is the right rotation function
*
* Precondition: None
*
* Postcondition: The given node has been rotated to the left and is balanced!
************************************************************************/
template<typename T>
inline BSNode<T>*& BSTree<T>::RotateRight(BSNode<T>*& root)
{
	BSNode<T>* tempPtr = root->m_left;
	root->m_left = tempPtr->m_right;
	tempPtr->m_right = root;
	return tempPtr;
}

/**********************************************************************
* Purpose: This is the private purge function
*
* Precondition: None
*
* Postcondition: The tree is recursively deleted from leaf nodes all the way to the root
************************************************************************/
template<typename T>
inline void BSTree<T>::Purge(BSNode<T>* root)
{
	if (root)
	{
		Purge(root->m_left);
		Purge(root->m_right);
		delete root;
	}
}

/**********************************************************************
* Purpose: This is the Purge function
*
* Precondition: None
*
* Postcondition: This function calls the private purge function
************************************************************************/
template<typename T>
inline void BSTree<T>::Purge()
{
	Purge(m_root);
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