/*************************************************************
* Author: James Holland
* Filename: Driver.cpp
* Date Created: 2/2/26
**************************************************************/
/*************************************************************
*
* Lab/Assignment: Lab 10 – Binary Search Tree
*
* Overview:
* This program delves into a templated binary search tree
*
* Input:
* The input consists of a multitude of stress-tests & edge-cases
* to ensure the binary search tree is functional and does what it is supposed to.
*
* Output:
* The output of this program is around 40 tests saying either:
* passed || ***failed***
* with the test functions name prepended to the pass/fail text
*
************************************************************/
#define _CRTDBG_MAP_ALLOC
#include "BSTree.h"
using std::cout;
using std::cin;
using std::string;
#include <crtdbg.h>
#include <vector>
using std::vector;
#include <random>
using std::srand;
using std::rand;

typedef bool(*FunctionPointer)();

// Primitive
bool p_Default_Ctor();
bool p_Copy_Ctor();
bool p_Move_Ctor();
bool p_Op_Equals();
bool p_Move_Op_Equals();
bool p_Insert_Root();
bool p_Insert_Child_Greater_Than();
bool p_Insert_Child_Less_Than();
bool p_Delete_Empty();
bool p_Delete_Root();
bool p_Delete_Child();
bool p_Purge_Empty();
bool p_Purge_Data();
bool p_Height_Empty();
bool p_Height_Data();
bool p_InOrder_Traversal();
bool p_PreOrder_Traversal();
bool p_PostOrder_Traversal();
bool p_BreadthFirst_Traversal();

// Complex Testing
bool c_Default_Ctor();
bool c_Copy_Ctor();
bool c_Move_Ctor();
bool c_Op_Equals();
bool c_Move_Op_Equals();
bool c_Insert_Root();
bool c_Insert_Child_Greater_Than();
bool c_Insert_Child_Less_Than();
bool c_Delete_Empty();
bool c_Delete_Root();
bool c_Delete_Child();
bool c_Purge_Empty();
bool c_Purge_Data();
bool c_Height_Empty();
bool c_Height_Data();
bool c_InOrder_Traversal();
bool c_PreOrder_Traversal();
bool c_PostOrder_Traversal();
bool c_BreadthFirst_Traversal();
// Stress Tests
bool Stress_Test();

// Functions for traversal
void DisplayTest(int data);
void DisplayTest(string data);

FunctionPointer test_functions[] =
{
	p_Default_Ctor,
	p_Copy_Ctor,
	p_Move_Ctor,
	p_Op_Equals,
	p_Move_Op_Equals,
	p_Insert_Root,
	p_Insert_Child_Greater_Than,
	p_Insert_Child_Less_Than,
	p_Delete_Empty,
	p_Delete_Root,
	p_Delete_Child,
	p_Purge_Empty,
	p_Purge_Data,
	p_Height_Empty,
	p_Height_Data,
	p_InOrder_Traversal,
	p_PreOrder_Traversal,
	p_PostOrder_Traversal,
	p_BreadthFirst_Traversal,
	
	c_Default_Ctor,
	c_Copy_Ctor,
	c_Move_Ctor,
	c_Op_Equals,
	c_Move_Op_Equals,
	c_Insert_Root,
	c_Insert_Child_Greater_Than,
	c_Insert_Child_Less_Than,
	c_Delete_Empty,
	c_Delete_Root,
	c_Delete_Child,
	c_Purge_Empty,
	c_Purge_Data,
	c_Height_Empty,
	c_Height_Data,
	c_InOrder_Traversal,
	c_PreOrder_Traversal,
	c_PostOrder_Traversal,
	c_BreadthFirst_Traversal,

	Stress_Test
};

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	// memory leak to test with
	// int* leak = new int;

	for (FunctionPointer func : test_functions)
	{
		if (func())
		{
			cout << "Passed\n";
		}
		else
		{
			cout << "**** Failed ****\n";
		}
	}

	cout << "\nPress Any Key to Exit";
	cin.get();

	return 0;
}

bool p_Default_Ctor()
{
	cout << "************************************ PRIMITIVE (int) ************************************\n";
	cout << "p_Default_Ctor ";

	bool passed = true;
	try
	{
		BSTree<int> bst;
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_Copy_Ctor()
{
	cout << "p_Copy_Ctor ";
	bool passed = false;
	BSTree<int> bst;
	bst.Insert(1);
	bst.Insert(15);
	bst.Insert(0);
	BSTree<int> copy = bst;
	
	int right = bst.getRight();
	int expectedRight = 15;
	int left = bst.getLeft();
	int expectedLeft = 0;
	if (left == expectedLeft && right == expectedRight)
		passed = true;

	return passed;
}

bool p_Move_Ctor()
{
	cout << "p_Move_Ctor ";
	bool passed = false;
	BSTree<int> bst;
	bst.Insert(0);
	bst.Insert(-1);
	bst.Insert(1);
	BSTree<int> move = std::move(bst);
	int left = move.getLeft();
	int right = move.getRight();
	int expectedLeft = -1;
	int expectedRight = 1;
	if (left == expectedLeft && right == expectedRight)
		passed = true;

	return passed;
}

bool p_Op_Equals()
{
	cout << "p_Op_Equals ";
	bool passed = false;
	BSTree<int> bst;
	BSTree<int> copy;

	bst.Insert(20);
	bst.Insert(15);
	bst.Insert(25);
	bst.Insert(10);
	bst.Insert(16);
	bst.Insert(30);
	bst.Insert(23);
	/*
	*			 _20_
	*		   /      \
	*		  15       25
	*		 /  \     /  \
	*      10    16 23    30		
	*/
	copy = bst;
	if (copy.getLeft() == bst.getLeft())
		passed = true;

	return passed;
}

bool p_Move_Op_Equals()
{
	cout << "p_Move_Op_Equals ";
	bool passed = false;
	BSTree<int> bst;
	BSTree<int> move;
	bst.Insert(20);
	bst.Insert(15);
	bst.Insert(25);
	bst.Insert(10);
	bst.Insert(16);
	bst.Insert(30);
	bst.Insert(23);

	/*
	*			 _20_
	*		   /      \
	*		  15       25
	*		 /  \     /  \
	*      10    16 23    30
	*/

	bool hadData = !bst.isEmpty();
	move = std::move(bst);
	if (move.getLeft() == 15 && hadData)
		passed = true;

	return passed;
}

bool p_Insert_Root()
{
	cout << "p_Insert_Root ";
	bool passed = true;
	BSTree<int> bst;

	try
	{
		bst.Insert(20);
	}
	catch (...)
	{
		passed = false;
	}

	/*
	*			 _20_
	*/
	return passed;
}

bool p_Insert_Child_Greater_Than()
{
	cout << "p_Insert_Child_Greater_Than ";
	bool passed = false;
	BSTree<int> bst;

	bst.Insert(20);
	bst.Insert(25);
	/*
	*			 _20_
	*		   /      \
	*      nullptr    25
	*/
	if (bst.getRight() == 25)
		passed = true;

	return passed;
}

bool p_Insert_Child_Less_Than()
{
	cout << "p_Insert_Child_Less_Than ";
	bool passed = false;
	BSTree<int> bst;

	bst.Insert(20);
	bst.Insert(15);
	/*
	*			 _20_
	*		   /      \
	*         15    nullptr
	*/
	if (bst.getLeft() == 15)
		passed = true;
	return passed;
}

bool p_Delete_Empty()
{
	cout << "p_Delete_Empty ";
	bool passed = false;
	BSTree<int> bst;
	try
	{
		bst.Delete(0);
	}
	catch (...)
	{
		passed = true;
	}
	return passed;
}

bool p_Delete_Root()
{
	cout << "p_Delete_Root ";
	bool passed = false;
	BSTree<int> bst;
	bst.Insert(0);

	try
	{
		bst.Delete(0);
	}
	catch (...)
	{
		passed = false;
	}

	if (bst.isEmpty())
		passed = true;

	return passed;
}

bool p_Delete_Child()
{
	cout << "p_Delete_Child ";
	bool passed = false;
	BSTree<int> bst;
	bst.Insert(0);
	bst.Insert(1);
	bst.Delete(1);

	try
	{
		bst.getRight();
	}
	catch (...)
	{
		passed = true;
	}

	

	return passed;
}

bool p_Purge_Empty()
{
	cout << "p_Purge_Empty ";
	bool passed = false;
	BSTree<int> bst;
	try
	{
		bst.Purge();
		passed = true;
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_Purge_Data()
{
	cout << "p_Purge_Data ";
	bool passed = false;
	BSTree<int> bst;
	bst.Insert(20);
	bst.Insert(15);
	bst.Insert(25);
	bst.Insert(10);
	bst.Insert(16);
	bst.Insert(30);
	bst.Insert(23);
	/*
	*			 _20_
	*		   /      \
	*		  15       25
	*		 /  \     /  \
	*      10    16 23    30
	*/
	bst.Purge();

	if (bst.isEmpty())
		passed = true;

	return passed;
}

bool p_Height_Empty()
{
	cout << "p_Height_Empty ";
	bool passed = false;
	BSTree<int> bst;
	int actual = bst.Height();
	int expected = -1;

	if (actual == expected)
		passed = true;
	
	return passed;
}

bool p_Height_Data()
{
	cout << "p_Height_Data ";
	bool passed = false;
	BSTree<int> bst;
	bst.Insert(20);
	bst.Insert(15);
	bst.Insert(25);
	bst.Insert(10);
	bst.Insert(16);
	bst.Insert(30);
	bst.Insert(23);
	int actual = bst.Height();
	int expected = 2;
	
	if (actual == expected)
		passed = true;

	return passed;
}

bool p_InOrder_Traversal()
{
	cout << "p_InOrder_Traversal ";
	bool passed = true;
	BSTree<int> bst;
	bst.Insert(20);
	bst.Insert(15);
	bst.Insert(25);
	bst.Insert(10);
	bst.Insert(16);
	bst.Insert(30);
	bst.Insert(23);
	bst.InOrder(DisplayTest);
	/*
	*			 _20_
	*		   /      \
	*		  15       25
	*		 /  \     /  \
	*      10    16 23    30
	* In order output is: 10 - 15 - 16 - 20 - 23 - 25 - 30
	*/
	return passed;
}

bool p_PreOrder_Traversal()
{
	cout << "p_PreOrder_Traversal ";
	bool passed = true;
	BSTree<int> bst;
	bst.Insert(20);
	bst.Insert(15);
	bst.Insert(25);
	bst.Insert(10);
	bst.Insert(16);
	bst.Insert(30);
	bst.Insert(23);
	bst.PreOrder(DisplayTest);
	/*
	*			 _20_
	*		   /      \
	*		  15       25
	*		 /  \     /  \
	*      10    16 23    30
	* Pre order output is: 20 - 15 - 10 - 16 - 25 - 23 - 30
	*/
	return passed;
}

bool p_PostOrder_Traversal()
{
	cout << "p_PostOrder_Traversal ";
	bool passed = true;
	BSTree<int> bst;
	bst.Insert(20);
	bst.Insert(15);
	bst.Insert(25);
	bst.Insert(10);
	bst.Insert(16);
	bst.Insert(30);
	bst.Insert(23);
	bst.PostOrder(DisplayTest);
	/*
	*			 _20_
	*		   /      \
	*		  15       25
	*		 /  \     /  \
	*      10    16 23    30
	* Post order output is: 10 - 16 - 15 - 23 - 30 - 25 - 20
	*/
	return passed;
}

bool p_BreadthFirst_Traversal()
{
	cout << "p_BreadthFirst_Traversal ";
	bool passed = true;
	BSTree<int> bst;
	bst.Insert(20);
	bst.Insert(15);
	bst.Insert(25);
	bst.Insert(10);
	bst.Insert(16);
	bst.Insert(30);
	bst.Insert(23);
	bst.BreadthFirst(DisplayTest);
	/*
	*			 _20_
	*		   /      \
	*		  15       25
	*		 /  \     /  \
	*      10    16 23    30
	* Breadth-First output is: 20 - 15 - 25 - 10 - 16 - 23 - 30
	*/
	return passed;
}
/************************************************************************************************************************/
bool c_Default_Ctor()
{
	cout << "************************************ COMPLEX (std::string) ************************************\n";
	cout << "c_Default_Ctor ";

	bool passed = true;
	try
	{
		BSTree<string> bst;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Copy_Ctor()
{
	cout << "c_Copy_Ctor ";
	bool passed = false;
	BSTree<string> bst;
	bst.Insert("B");
	bst.Insert("C");
	bst.Insert("A");
	BSTree<string> copy = bst;

	string right = bst.getRight();
	string expectedRight = "C";
	string left = bst.getLeft();
	string expectedLeft = "A";
	if (left == expectedLeft && right == expectedRight)
		passed = true;

	return passed;
}

bool c_Move_Ctor()
{
	cout << "c_Move_Ctor ";
	bool passed = false;
	BSTree<string> bst;
	bst.Insert("B");
	bst.Insert("A");
	bst.Insert("C");
	BSTree<string> move = std::move(bst);
	string left = move.getLeft();
	string right = move.getRight();
	string expectedLeft = "A";
	string expectedRight = "C";
	if (left == expectedLeft && right == expectedRight)
		passed = true;

	return passed;
}

bool c_Op_Equals()
{
	cout << "c_Op_Equals ";
	bool passed = false;
	BSTree<string> bst;
	BSTree<string> copy;

	bst.Insert("G"); // root
	bst.Insert("F"); // left parent
	bst.Insert("H"); // right parent
	bst.Insert("A"); // left leaf left parent
	bst.Insert("B"); // right leaf left parent
	bst.Insert("J"); // right leaf right parent
	bst.Insert("I"); // left leaf left parent
	/*
	*			 G
	*		   /   \
	*		  F     H
	*		 / \   / \
	*       A   * *   J
	*      / \       / \
	*     *   B     I   *
	*/
	copy = bst;
	if (copy.getLeft() == bst.getLeft())
		passed = true;

	return passed;
}

bool c_Move_Op_Equals()
{
	cout << "c_Move_Op_Equals ";
	bool passed = false;
	BSTree<string> bst;
	BSTree<string> move;

	bst.Insert("G");
	bst.Insert("F");
	bst.Insert("H");
	bst.Insert("A");
	bst.Insert("B");
	bst.Insert("J");
	bst.Insert("I");
	/*
	*			 G
	*		   /   \
	*		  F     H
	*		 / \   / \
	*       A   * *   J
	*      / \       / \
	*     *   B     I   *
	*/
	bool hadData = !bst.isEmpty();
	move = std::move(bst);
	if (move.getLeft() == "F" && hadData)
		passed = true;

	return passed;
}

bool c_Insert_Root()
{
	cout << "c_Insert_Root ";
	bool passed = true;
	BSTree<string> bst;

	try
	{
		bst.Insert("A");
	}
	catch (...)
	{
		passed = false;
	}

	/*
	*			 A
	*/
	return passed;
}

bool c_Insert_Child_Greater_Than()
{
	cout << "c_Insert_Child_Greater_Than ";
	bool passed = false;
	BSTree<string> bst;

	bst.Insert("A");
	bst.Insert("B");
	/*
	*			 A
	*		   /   \
	*		  *     B
	*/
	if (bst.getRight() == "B")
		passed = true;

	return passed;
}

bool c_Insert_Child_Less_Than()
{
	cout << "c_Insert_Child_Less_Than ";
	bool passed = false;
	BSTree<string> bst;

	bst.Insert("B");
	bst.Insert("A");
	/*
	*			 B
	*		   /   \
	*		  A     *
	*/
	if (bst.getLeft() == "A")
		passed = true;
	return passed;
}

bool c_Delete_Empty()
{
	cout << "c_Delete_Empty ";
	bool passed = false;
	BSTree<string> bst;
	try
	{
		bst.Delete("A");
	}
	catch (...)
	{
		passed = true;
	}
	return passed;
}

bool c_Delete_Root()
{
	cout << "c_Delete_Root ";
	bool passed = false;
	BSTree<string> bst;
	bst.Insert("A");

	try
	{
		bst.Delete("A");
	}
	catch (...)
	{
		passed = false;
	}

	if (bst.isEmpty())
		passed = true;

	return passed;
}

bool c_Delete_Child()
{
	cout << "c_Delete_Child ";
	bool passed = false;
	BSTree<string> bst;
	bst.Insert("A");
	bst.Insert("B");
	bst.Delete("B");

	try
	{
		bst.getRight();
	}
	catch (...)
	{
		passed = true;
	}



	return passed;
}

bool c_Purge_Empty()
{
	cout << "c_Purge_Empty ";
	bool passed = false;
	BSTree<string> bst;
	try
	{
		bst.Purge();
		passed = true;
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool c_Purge_Data()
{
	cout << "c_Purge_Data ";
	bool passed = false;
	BSTree<string> bst;
	bst.Insert("G");
	bst.Insert("F");
	bst.Insert("H");
	bst.Insert("A");
	bst.Insert("B");
	bst.Insert("J");
	bst.Insert("I");
	/*
	*			 G
	*		   /   \
	*		  F     H
	*		 / \   / \
	*       A   * *   J
	*      / \       / \
	*     *   B     I   *
	*/
	bst.Purge();

	if (bst.isEmpty())
		passed = true;

	return passed;
}

bool c_Height_Empty()
{
	cout << "c_Height_Empty ";
	bool passed = false;
	BSTree<string> bst;
	int actual = bst.Height();
	int expected = -1;

	if (actual == expected)
		passed = true;

	return passed;
}

bool c_Height_Data()
{
	cout << "c_Height_Data ";
	bool passed = false;
	BSTree<string> bst;
	bst.Insert("N");
	bst.Insert("O");
	bst.Insert("M");
	bst.Insert("K");
	bst.Insert("L");
	bst.Insert("Q");
	bst.Insert("P");
	/*
	*			 N
	*		   /   \
	*		  M     O
	*		 / \   / \
	*       K   * *   Q
	*      / \       / \
	*     *   L     P   *
	*/
	int actual = bst.Height();
	int expected = 3;
	if (actual == expected)
		passed = true;

	return passed;
}

bool c_InOrder_Traversal()
{
	cout << "c_InOrder_Traversal ";
	bool passed = true;
	BSTree<string> bst;
	bst.Insert("G");
	bst.Insert("F");
	bst.Insert("H");
	bst.Insert("A");
	bst.Insert("B");
	bst.Insert("J");
	bst.Insert("I");
	/*
	*			 G
	*		   /   \
	*		  F     H
	*		 / \   / \
	*       A   * *   J
	*	   / \       / \
	*	  *   B     I   *
	*/
	bst.InOrder(DisplayTest);

	return passed;
}

bool c_PreOrder_Traversal()
{
	cout << "c_PreOrder_Traversal ";
	bool passed = true;
	BSTree<string> bst;
	bst.Insert("G");
	bst.Insert("F");
	bst.Insert("H");
	bst.Insert("A");
	bst.Insert("B");
	bst.Insert("J");
	bst.Insert("I");
	/*
	*			 G
	*		   /   \
	*		  F     H
	*		 / \   / \
	*       A   * *   J
	*	   / \       / \
	*	  *   B     I   *
	*/
	bst.PreOrder(DisplayTest);
	return passed;
}

bool c_PostOrder_Traversal()
{
	cout << "c_PostOrder_Traversal ";
	bool passed = true;
	BSTree<string> bst;
	bst.Insert("G");
	bst.Insert("F");
	bst.Insert("H");
	bst.Insert("A");
	bst.Insert("B");
	bst.Insert("J");
	bst.Insert("I");
	/*
	*			 G
	*		   /   \
	*		  F     H
	*		 / \   / \
	*       A   * *   J
	*	   / \       / \
	*	  *   B     I   *
	*/
	bst.PostOrder(DisplayTest);
	return passed;
}

bool c_BreadthFirst_Traversal()
{
	cout << "c_BreadthFirst_Traversal ";
	bool passed = true;
	BSTree<string> bst;
	bst.Insert("G");
	bst.Insert("F");
	bst.Insert("H");
	bst.Insert("A");
	bst.Insert("B");
	bst.Insert("J");
	bst.Insert("I");
	/*
	*			 G
	*		   /   \
	*		  F     H
	*		 / \   / \
	*       A   * *   J
	*	   / \       / \
	*	  *   B     I   *
	*/
	bst.BreadthFirst(DisplayTest);
	return passed;
}
/****************************************************************************************************************************/

void DisplayTest(int data)
{
	cout << data << ' ';
}

void DisplayTest(string data)
{
	cout << data << ' ';
}

bool Stress_Test()
{
	cout << "************************************ STRESS TEST (char && std::vector<std::string>) ************************************\n";
	cout << "Stress_Test ";
	bool passed = false;
	bool primPassed = true;
	bool compPassed = true;
	try
	{
		BSTree<char> bst_char;
		BSTree<vector<string>> bst_vector_of_strings;
		vector<string> temp = { "Chud", "An foid" };

		try
		{
			bst_char.Delete('g');
			primPassed = false;
		}
		catch (...)
		{
			bool primPassed = true;
		}
		try
		{
			bst_vector_of_strings.Delete(temp);
			compPassed = false;
		}
		catch (...)
		{
			compPassed = true;
		}

		srand(time_t(NULL));

		for (int i = 0; i < 1000; ++i)
		{
			bst_char.Insert(char(rand));
		}
		bst_char.Purge();

		for (int i = 0; i < 1000; ++i)
		{
			bst_vector_of_strings.Insert(temp);
		}
		bst_vector_of_strings.Purge();

	}
	catch (...)
	{
		passed = false;
	}

	if (primPassed && compPassed)
		passed = true;

	return passed;
}