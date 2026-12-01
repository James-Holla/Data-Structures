/*************************************************************
* Author: James Holland
* Filename: Driver.cpp
* Date Created: 2/10/26
**************************************************************/
/*************************************************************
*
* Lab/Assignment: Lab 11 – AVL Tree
*
* Overview:
* This program delves into a templated AVL binary search tree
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

#include <random>
using std::srand;
using std::rand;

#include <crtdbg.h>

typedef bool(*FunctionPointer)();

// Primitive
bool p_Slides_Tree_Insert(); // Quick AVL-test to ensure binary tree is actually self balancing
bool p_Default_Ctor();
bool p_Copy_Ctor();
bool p_Move_Ctor();
bool p_Op_Equals();
bool p_Move_Op_Equals();
bool p_Insert_Test_Root();
bool p_Insert_Test_LeftLeft_Rotation();
bool p_Insert_Test_RightRight_Rotation();
bool p_Insert_Test_LeftRight_Rotation();
bool p_Insert_Test_RightLeft_Rotation();
bool p_Remove_No_Data();
bool p_Remove_Data();
bool p_InOrder_Traversal();
bool p_PreOrder_Traversal();
bool p_PostOrder_Traversal();
bool p_BreadthFirst_Traversal();

// Complex Testing
bool c_Default_Ctor();
bool c_Copy_Ctor();
bool c_Move_Ctor();
bool c_Oc_Equals();
bool c_Move_Oc_Equals();
bool c_Insert_Test_Root();
bool c_Insert_Test_LeftLeft_Rotation();
bool c_Insert_Test_RightRight_Rotation();
bool c_Insert_Test_LeftRight_Rotation();
bool c_Insert_Test_RightLeft_Rotation();
bool c_Remove_No_Data();
bool c_Remove_Data();
bool c_InOrder_Traversal();
bool c_PreOrder_Traversal();
bool c_PostOrder_Traversal();
bool c_BreadthFirst_Traversal();

// Functions for traversal
void Display(int data);
void Display(string data);

FunctionPointer test_functions[] =
{
	p_Slides_Tree_Insert,
	p_Default_Ctor,
	p_Copy_Ctor,
	p_Move_Ctor,
	p_Op_Equals,
	p_Move_Op_Equals,
	p_Insert_Test_Root,
	p_Insert_Test_LeftLeft_Rotation,
	p_Insert_Test_RightRight_Rotation,
	p_Insert_Test_LeftRight_Rotation,
	p_Insert_Test_RightLeft_Rotation,
	p_Remove_No_Data,
	p_Remove_Data,
	p_InOrder_Traversal,
	p_PreOrder_Traversal,
	p_PostOrder_Traversal,
	p_BreadthFirst_Traversal,

	c_Default_Ctor,
	c_Copy_Ctor,
	c_Move_Ctor,
	c_Oc_Equals,
	c_Move_Oc_Equals,
	c_Insert_Test_Root,
	c_Insert_Test_LeftLeft_Rotation,
	c_Insert_Test_RightRight_Rotation,
	c_Insert_Test_LeftRight_Rotation,
	c_Insert_Test_RightLeft_Rotation,
	c_Remove_No_Data,
	c_Remove_Data,
	c_InOrder_Traversal,
	c_PreOrder_Traversal,
	c_PostOrder_Traversal,
	c_BreadthFirst_Traversal,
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

bool p_Slides_Tree_Insert()
{
	BSTree<int> avl;
	avl.Insert(8);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(9);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(10);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(2);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(1);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(5);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(3);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(6);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(4);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(7);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	avl.Insert(11);
	avl.BreadthFirst(Display);
	std::cout << std::endl;
	cout << "*********************************** PRIMITIVE (int) ***********************************\n";
	cout << "p_Slides_Tree_Insert ";
	return true;
}

bool p_Default_Ctor()
{
	cout << "p_Default_Ctor ";
	bool passed = true;

	try
	{
		BSTree<int> avt;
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
	bool passed = true;
	try
	{
		BSTree<int> avt;
		BSTree<int> copy = avt;
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_Move_Ctor()
{
	cout << "p_Move_Ctor ";
	bool passed = true;
	try
	{
		BSTree<int> avt;
		BSTree<int> copy = std::move(avt);
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_Op_Equals()
{
	cout << "p_Op_Equals ";
	bool passed = true;

	try
	{
		BSTree<int> avt;
		BSTree<int> copy;
		avt = copy;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Move_Op_Equals()
{
	cout << "p_Move_Op_Equals ";
	bool passed = true;

	try
	{
		BSTree<int> avt;
		BSTree<int> copy;
		avt = std::move(copy);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Insert_Test_Root()
{
	cout << "p_Insert_Test_Root ";
	bool passed = true;
	BSTree<int> avl;
	try
	{
		avl.Insert(1);
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_Insert_Test_LeftLeft_Rotation()
{
	cout << "p_Insert_Test_LeftLeft_Rotation ";
	bool passed = true;
	BSTree<int> avl;
	try
	{
		avl.Insert(1);
		avl.Insert(0);
		avl.Insert(-1);
		avl.BreadthFirst(Display); // display should be 0 -1 1 for BFS
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_Insert_Test_RightRight_Rotation()
{
	cout << "p_Insert_Test_RightRight_Rotation ";
	bool passed = true;
	BSTree<int> avl;
	try
	{
		avl.Insert(1);
		avl.Insert(2);
		avl.Insert(3);
		avl.BreadthFirst(Display); // display should be 2 1 3 for BFS
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_Insert_Test_LeftRight_Rotation()
{
	cout << "p_Insert_Test_LeftRight_Rotation ";
	bool passed = true;
	BSTree<int> avl;
	try
	{
		avl.Insert(5);
		avl.Insert(3);
		avl.Insert(4);
		avl.BreadthFirst(Display); // display should be 4 3 5 for BFS
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_Insert_Test_RightLeft_Rotation()
{
	cout << "p_Insert_Test_RightLeft_Rotation ";
	bool passed = true;
	BSTree<int> avl;
	try
	{
		avl.Insert(5);
		avl.Insert(7);
		avl.Insert(6);
		avl.BreadthFirst(Display); // should be 6 5 7 for BFS
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_Remove_No_Data()
{
	cout << "p_Remove_No_Data ";
	bool passed = false;
	BSTree<int> avl;
	try
	{
		avl.Delete(1);
	}
	catch (...)
	{
		passed = true;
	}
	return passed;
}

bool p_Remove_Data()
{
	cout << "p_Remove_Data ";
	bool passed = true;
	BSTree<int> avl;
	try
	{
		avl.Insert(25);
		avl.Insert(20);
		avl.Insert(30);
		avl.Insert(1);
		avl.Delete(1);
		avl.BreadthFirst(Display); // shouldn't show a 1
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool p_InOrder_Traversal()
{
	cout << "p_InOrder_Traversal (display): ";
	bool passed = true;
	BSTree<int> avt;
	avt.Insert(30);
	avt.Insert(20);
	avt.Insert(15);
	avt.Insert(10);
	avt.Insert(25);
	avt.Insert(35);
	avt.Insert(40);
	avt.Insert(50);
	try
	{
		avt.InOrder(Display);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_PreOrder_Traversal()
{
	cout << "p_PreOrder_Traversal (display): ";
	bool passed = true;
	BSTree<int> avt;
	avt.Insert(30);
	avt.Insert(20);
	avt.Insert(15);
	avt.Insert(10);
	avt.Insert(25);
	avt.Insert(35);
	avt.Insert(40);
	avt.Insert(50);
	try
	{
		avt.PreOrder(Display);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_PostOrder_Traversal()
{
	cout << "p_PostOrder_Traversal (display): ";
	bool passed = true;
	BSTree<int> avt;
	avt.Insert(30);
	avt.Insert(20);
	avt.Insert(15);
	avt.Insert(10);
	avt.Insert(25);
	avt.Insert(35);
	avt.Insert(40);
	avt.Insert(50);
	try
	{
		avt.PostOrder(Display);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_BreadthFirst_Traversal()
{
	cout << "p_BreadthFirst_Traversal (display): ";
	bool passed = true;
	BSTree<int> avt;
	avt.Insert(30);
	avt.Insert(20);
	avt.Insert(15);
	avt.Insert(10);
	avt.Insert(25);
	avt.Insert(35);
	avt.Insert(40);
	avt.Insert(50);
	try
	{
		avt.BreadthFirst(Display);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}
/***********************************************************************************************************/
bool c_Default_Ctor()
{
	cout << "*********************************** COMPLEX (std::string) ***********************************\n";
	cout << "c_Default_Ctor ";
	bool passed = true;

	try
	{
		BSTree<string> avt;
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
	bool passed = true;
	try
	{
		BSTree<string> avt;
		BSTree<string> copy = avt;
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool c_Move_Ctor()
{
	cout << "c_Move_Ctor ";
	bool passed = true;
	try
	{
		BSTree<string> avt;
		BSTree<string> copy = std::move(avt);
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool c_Oc_Equals()
{
	cout << "c_Oc_Equals ";
	bool passed = true;

	try
	{
		BSTree<string> avt;
		BSTree<string> copy;
		avt = copy;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Move_Oc_Equals()
{
	cout << "c_Move_Oc_Equals ";
	bool passed = true;

	try
	{
		BSTree<string> avt;
		BSTree<string> copy;
		avt = std::move(copy);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Insert_Test_Root()
{
	cout << "c_Insert_Test_Root ";
	bool passed = true;
	BSTree<string> avl;
	try
	{
		avl.Insert("A");
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool c_Insert_Test_LeftLeft_Rotation()
{
	cout << "c_Insert_Test_LeftLeft_Rotation ";
	bool passed = true;
	BSTree<string> avl;
	try
	{
		avl.Insert("C");
		avl.Insert("B");
		avl.Insert("A");
		avl.BreadthFirst(Display); // display should be B A C for BFS
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool c_Insert_Test_RightRight_Rotation()
{
	cout << "c_Insert_Test_RightRight_Rotation ";
	bool passed = true;
	BSTree<string> avl;
	try
	{
		avl.Insert("A");
		avl.Insert("B");
		avl.Insert("C");
		avl.BreadthFirst(Display); // display should be B A C for BFS
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool c_Insert_Test_LeftRight_Rotation()
{
	cout << "c_Insert_Test_LeftRight_Rotation ";
	bool passed = true;
	BSTree<string> avl;
	try
	{
		avl.Insert("C");
		avl.Insert("A");
		avl.Insert("B");
		avl.BreadthFirst(Display); // display should be B A C for BFS
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool c_Insert_Test_RightLeft_Rotation()
{
	cout << "c_Insert_Test_RightLeft_Rotation ";
	bool passed = true;
	BSTree<string> avl;
	try
	{
		avl.Insert("A");
		avl.Insert("C");
		avl.Insert("B");
		avl.BreadthFirst(Display); // display should be B A C for BFS
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool c_Remove_No_Data()
{
	cout << "c_Remove_No_Data ";
	bool passed = false;
	BSTree<string> avl;
	try
	{
		avl.Delete("A");
	}
	catch (...)
	{
		passed = true;
	}
	return passed;
}

bool c_Remove_Data()
{
	cout << "c_Remove_Data ";
	bool passed = true;
	BSTree<string> avl;
	try
	{
		avl.Insert("G");
		avl.Insert("A");
		avl.Insert("R");
		avl.Insert("Y");
		avl.Delete("Y");
		avl.BreadthFirst(Display); // shouldn't show a Y
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool c_InOrder_Traversal()
{
	cout << "c_InOrder_Traversal (display): ";
	bool passed = true;
	BSTree<string> avt;
	avt.Insert("A");
	avt.Insert("B");
	avt.Insert("C");
	avt.Insert("D");
	avt.Insert("E");
	avt.Insert("E");
	avt.Insert("F");
	avt.Insert("G");
	try
	{
		avt.InOrder(Display);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_PreOrder_Traversal()
{
	cout << "c_PreOrder_Traversal (display): ";
	bool passed = true;
	BSTree<string> avt;
	avt.Insert("A");
	avt.Insert("B");
	avt.Insert("C");
	avt.Insert("D");
	avt.Insert("E");
	avt.Insert("E");
	avt.Insert("F");
	avt.Insert("G");
	try
	{
		avt.PreOrder(Display);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_PostOrder_Traversal()
{
	cout << "c_PostOrder_Traversal (display): ";
	bool passed = true;
	BSTree<string> avt;
	avt.Insert("A");
	avt.Insert("B");
	avt.Insert("C");
	avt.Insert("D");
	avt.Insert("E");
	avt.Insert("E");
	avt.Insert("F");
	avt.Insert("G");
	try
	{
		avt.PostOrder(Display);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_BreadthFirst_Traversal()
{
	cout << "c_BreadthFirst_Traversal (display): ";
	bool passed = true;
	BSTree<string> avt;
	avt.Insert("A");
	avt.Insert("B");
	avt.Insert("C");
	avt.Insert("D");
	avt.Insert("E");
	avt.Insert("E");
	avt.Insert("F");
	avt.Insert("G");
	try
	{
		avt.BreadthFirst(Display);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}
/***********************************************************************************************************/
void Display(int data)
{
	std::cout << data << ' ';
}

void Display(string data)
{
	std::cout << data << ' ';
}