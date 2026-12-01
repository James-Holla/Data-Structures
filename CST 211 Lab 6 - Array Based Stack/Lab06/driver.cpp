/**********************************************************************************
* Author:			James Holland
* Filename:			driver.cpp
* Date Created:		1/24/26
**********************************************************************************/
/*************************************************************
*
* Lab/Assignment: Lab 6 – Array Stack
*
* Overview: 
*	This program contains the data structure called a stack that wraps around our
*	first lab (A templated 1D-Array)
*
* Input:
*	The input consists of a function pointer that contains test code that was
*	written by me. It tests (hopefully) all the edge-cases the templated stack code
*	may contain.
* 
* Output:
*	A list of the functions being called and a sign that says either passed or failed.
* 
************************************************************/
#define _CRTDBG_MAP_ALLOC
#include "Stack.h"
#include <crtdbg.h>
#include <iostream>
using std::cout;
using std::cin;
using std::string;

typedef bool(*FunctionPointer)(); // I stole this function pointer idea from the test code you gave us

// Primitive Tests
bool primitiveDefaultCtor();
bool primitiveCopyCtor();
bool primitiveMoveCtor();
bool primitiveOpEquals();
bool primitiveMoveOpEquals();
bool primitiveIsEmptyTrueCase();
bool primitiveIsEmptyFalseCase();
bool primitiveIsFullTrueCase();
bool primitiveIsFullFalseCase();
bool primitiveGetSize();
bool primitiveGetNumElements();
bool primitivePeekBadCase();
bool primitivePeekGoodCase();
bool primitivePushEmptyCase();
bool primitivePushWithSomeDataCase();
bool primitivePushFullCase();
bool primitivePopEmpty();
bool primitivePopWithData();
bool primitiveSetSizeNeg();
bool primitiveSetSize();
bool primitiveSetSizeToLessThanAllocatedData();

// Complex Tests
bool complexDefaultCtor();
bool complexCopyCtor();
bool complexMoveCtor();
bool complexOpEquals();
bool complexMoveOpEquals();
bool complexIsEmptyTrueCase();
bool complexIsEmptyFalseCase();
bool complexIsFullTrueCase();
bool complexIsFullFalseCase();
bool complexGetSize();
bool complexGetNumElements();
bool complexPeekBadCase();
bool complexPeekGoodCase();
bool complexPushEmptyCase();
bool complexPushWithSomeDataCase();
bool complexPushFullCase();
bool complexPopEmpty();
bool complexPopWithData();
bool complexSetSizeNeg();
bool complexSetSize();
bool complexSetSizeToLessThanAllocatedData();

// continual modification of stack (tests primitive && complex separately)
bool stressTest();

FunctionPointer test_functions[] =
{
	primitiveDefaultCtor,
	primitiveCopyCtor,
	primitiveMoveCtor,
	primitiveOpEquals,
	primitiveMoveOpEquals,
	primitiveIsEmptyTrueCase,
	primitiveIsEmptyFalseCase,
	primitiveIsFullTrueCase,
	primitiveIsFullFalseCase,
	primitiveGetSize,
	primitiveGetNumElements,
	primitivePeekBadCase,
	primitivePeekGoodCase,
	primitivePushEmptyCase,
	primitivePushWithSomeDataCase,
	primitivePushFullCase,
	primitivePopEmpty,
	primitivePopWithData,
	primitiveSetSizeNeg,
	primitiveSetSize,
	primitiveSetSizeToLessThanAllocatedData,
	complexDefaultCtor,
	complexCopyCtor,
	complexMoveCtor,
	complexOpEquals,
	complexMoveOpEquals,
	complexIsEmptyTrueCase,
	complexIsEmptyFalseCase,
	complexIsFullTrueCase,
	complexIsFullFalseCase,
	complexGetSize,
	complexGetNumElements,
	complexPeekBadCase,
	complexPeekGoodCase,
	complexPushEmptyCase,
	complexPushWithSomeDataCase,
	complexPushFullCase,
	complexPopEmpty,
	complexPopWithData,
	complexSetSizeNeg,
	complexSetSize,
	complexSetSizeToLessThanAllocatedData,
	stressTest
};

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	bool tests_passed;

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

bool primitiveDefaultCtor()
{
	cout << "**************************************** PRIMITIVE (int) ****************************************" << endl;
	cout << "primitiveDefaultCtor ";
	bool passed = false;
	Stack<int> driver;
	int zero = 0;
	int allocated = 1;

	if (driver.getNumElements() == zero && driver.getSize() == allocated)
		passed = true;

	return passed;
}

bool primitiveCopyCtor()
{
	cout << "primitiveCopyCtor ";

	bool passed = false;
	Stack<int> copy;
	copy.setSize(1);
	copy.Push(1);
	Stack<int> driver = copy;

	try
	{
		if (driver.Peek() == copy.Peek())
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitiveMoveCtor()
{
	cout << "primitiveMoveCtor ";

	bool passed = false;
	Stack<int> move;
	int expected = 9;
	move.setSize(10);
	for (int i = 0; i < 10; ++i)
		move.Push(i);

	Stack<int> driver = std::move(move);

	try
	{
		int actual = driver.Peek();
		if (actual == expected && driver.getNumElements() == 10)
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitiveOpEquals()
{
	cout << "primitiveOpEquals ";
	bool passed = false;

	Stack<int> driver;
	driver.setSize(10);
	for (int i = 0; i < 10; ++i)
		driver.Push(i);
	Stack<int> copy;

	copy = driver;
	
	try
	{
		if (copy.Peek() == driver.Peek())
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitiveMoveOpEquals()
{
	cout << "primitiveMoveOpEquals ";
	bool passed = false;

	Stack<int> driver;
	driver.setSize(10);
	for (int i = 0; i < 10; ++i)
		driver.Push(i);
	Stack<int> copy;

	copy = std::move(driver);

	try
	{
		if (copy.Peek() == 9)
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitiveIsEmptyTrueCase()
{
	cout << "primitiveIsEmptyTrueCase ";
	bool passed = false;
	Stack<int> driver;

	if (driver.isEmpty())
		passed = true;

	return passed;
}

bool primitiveIsEmptyFalseCase()
{
	cout << "primitiveIsEmptyFalseCase ";
	bool passed = false;
	Stack<int> driver;
	driver.setSize(5);
	for (int i = 0; i < 5; ++i)
		driver.Push(i);

	if (!(driver.isEmpty()))
		passed = true;

	return passed;
}

bool primitiveIsFullTrueCase()
{
	cout << "primitiveIsFullTrueCase ";
	bool passed = false;

	Stack<int> driver;
	driver.setSize(1);
	driver.Push(1);

	if (driver.isFull())
		passed = true;

	return passed;
}

bool primitiveIsFullFalseCase()
{
	cout << "primitiveIsFullFalseCase ";
	bool passed = false;

	Stack<int> driver;
	driver.setSize(1);

	if (!(driver.isFull()))
		passed = true;

	return passed;
}

bool primitiveGetSize()
{
	cout << "primitiveGetSize ";
	bool passed = false;
	Stack<int> driver;
	driver.setSize(5);
	for (int i = 0; i < 5; ++i)
		driver.Push(i);

	int expectedSize = 5;
	int actualSize = driver.getSize();

	if (expectedSize == actualSize)
		passed = true;

	return passed;
}

bool primitiveGetNumElements()
{
	cout << "primitiveGetNumElements ";
	bool passed = false;
	Stack<int> driver;
	driver.setSize(5);
	for (int i = 0; i < 3; ++i)
		driver.Push(i);

	int expectedNumElements = 3;
	int actualNumElements = driver.getNumElements();
	if (expectedNumElements == actualNumElements)
		passed = true;

	return passed;
}

bool primitivePeekBadCase()
{
	cout << "primitivePeekBadCase ";
	bool passed = false;
	Stack<int> driver;
	try
	{
		driver.Peek();
	}
	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool primitivePeekGoodCase()
{
	cout << "primitivePeekGoodCase ";
	bool passed = true;
	Stack<int> driver;
	driver.setSize(1);
	driver.Push(0);
	try
	{
		driver.Peek();
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitivePushEmptyCase()
{
	cout << "primitivePushEmptyCase ";
	bool passed = false;
	Stack<int> nothing;

	try
	{
		nothing.Push(1);
	}
	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool primitivePushWithSomeDataCase()
{
	cout << "primitivePushWithSomeDataCase ";
	bool passed = true;
	Stack<int> driver;
	driver.setSize(5);
	for (int i = 0; i < 3; ++i)
		driver.Push(i);
	try
	{
		driver.Push(3);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitivePushFullCase()
{
	cout << "primitivePushFullCase ";
	bool passed = false;
	Stack<int> driver;
	driver.setSize(5);
	for (int i = 0; i < 5; ++i)
		driver.Push(i);
	try
	{
		driver.Push(25);
	}

	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool primitivePopEmpty()
{
	cout << "primitivePopEmpty ";
	bool passed = false;
	Stack<int> driver;

	try
	{
		driver.Pop();
	}
	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool primitivePopWithData()
{
	cout << "primitivePopWithData ";
	bool passed = false;
	Stack<int> driver;
	driver.setSize(5);
	for (int i = 0; i < 5; ++i)
		driver.Push(i);
	try
	{
		
		int expected_return = 4;
		int actual = driver.Pop();
		int expected_new_top = 3;
		int actual_new_top = driver.Peek();
		if (expected_return == actual && expected_new_top == actual_new_top)
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitiveSetSizeNeg()
{
	cout << "primitiveSetSizeNeg ";
	bool passed = false;
	Stack<int> driver;

	try
	{
		driver.setSize(-1);
	}
	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool primitiveSetSize()
{
	cout << "primitiveSetSize ";
	bool passed = true;
	Stack<int> driver;

	try
	{
		driver.setSize(50);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitiveSetSizeToLessThanAllocatedData()
{
	cout << "primitiveSetSizeToLessThanAllocatedData ";
	bool passed = true;
	Stack<int> driver;
	driver.setSize(100);
	for (int i = 0; i < 100; ++i)
		driver.Push(i);
	try
	{
		driver.setSize(50);
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool complexDefaultCtor()
{
	cout << "**************************************** COMPLEX (std::string) ****************************************" << endl;
	cout << "complexDefaultCtor ";
	bool passed = false;
	Stack<string> driver;
	int zero = 0;
	int allocated = 1;

	if (driver.getNumElements() == zero && driver.getSize() == allocated)
		passed = true;

	return passed;
}

bool complexCopyCtor()
{
	cout << "complexCopyCtor ";

	bool passed = false;
	Stack<string> copy;
	copy.setSize(1);
	copy.Push("A");
	Stack<string> driver = copy;

	try
	{
		if (driver.Peek() == copy.Peek())
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexMoveCtor()
{
	cout << "complexMoveCtor ";

	bool passed = false;
	Stack<string> move;
	string expected = "B";
	move.setSize(10);
	for (int i = 0; i < 9; ++i)
		move.Push("A");
	move.Push("B");

	Stack<string> driver(std::move(move));


	try
	{
		string actual = driver.Peek();
		if (actual == expected && driver.getNumElements() == 10 && move.isEmpty() && move.getNumElements() == 0)
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexOpEquals()
{
	cout << "complexOpEquals ";
	bool passed = false;

	Stack<string> driver;
	driver.setSize(10);
	for (int i = 0; i < 9; ++i)
		driver.Push("A");
	driver.Push("B");
	Stack<string> copy;

	copy = driver;

	try
	{
		if (copy.Peek() == driver.Peek())
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexMoveOpEquals()
{
	cout << "complexMoveOpEquals ";
	bool passed = false;

	Stack<string> driver;
	driver.setSize(10);
	for (int i = 0; i < 9; ++i)
		driver.Push("A");
	driver.Push("B");
	Stack<string> copy;

	copy = std::move(driver);

	try
	{
		if (copy.Peek() == "B")
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexIsEmptyTrueCase()
{
	cout << "complexIsEmptyTrueCase ";
	bool passed = false;
	Stack<string> driver;

	if (driver.isEmpty())
		passed = true;

	return passed;
}

bool complexIsEmptyFalseCase()
{
	cout << "complexIsEmptyFalseCase ";
	bool passed = false;
	Stack<string> driver;
	driver.setSize(5);
	for (int i = 0; i < 4; ++i)
		driver.Push("A");
	driver.Push("B");

	if (!(driver.isEmpty()))
		passed = true;

	return passed;
}

bool complexIsFullTrueCase()
{
	cout << "complexIsFullTrueCase ";
	bool passed = false;

	Stack<string> driver;
	driver.setSize(1);
	driver.Push("A");

	if (driver.isFull())
		passed = true;

	return passed;
}

bool complexIsFullFalseCase()
{
	cout << "complexIsFullFalseCase ";
	bool passed = false;

	Stack<string> driver;
	driver.setSize(1);

	if (!(driver.isFull()))
		passed = true;

	return passed;
}

bool complexGetSize()
{
	cout << "complexGetSize ";
	bool passed = false;
	Stack<string> driver;
	driver.setSize(5);
	for (int i = 0; i < 4; ++i)
		driver.Push("A");
	driver.Push("B");

	int expectedSize = 5;
	int actualSize = driver.getSize();

	if (expectedSize == actualSize)
		passed = true;

	return passed;
}

bool complexGetNumElements()
{
	cout << "complexGetNumElements ";
	bool passed = false;
	Stack<string> driver;
	driver.setSize(5);
	for (int i = 0; i < 3; ++i)
		driver.Push("A");

	int expectedNumElements = 3;
	int actualNumElements = driver.getNumElements();
	if (expectedNumElements == actualNumElements)
		passed = true;

	return passed;
}

bool complexPeekBadCase()
{
	cout << "complexPeekBadCase ";
	bool passed = false;
	Stack<string> driver;

	try
	{
		driver.Peek();
	}

	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool complexPeekGoodCase()
{
	cout << "complexPeekGoodCase ";
	bool passed = true;
	Stack<string> driver;
	driver.setSize(1);
	driver.Push("A");
	try
	{
		driver.Peek();
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexPushEmptyCase()
{
	cout << "complexPushEmptyCase ";
	bool passed = false;
	Stack<string> nothing;

	try
	{
		nothing.Push("A");
	}
	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool complexPushWithSomeDataCase()
{
	cout << "complexPushWithSomeDataCase ";
	bool passed = true;
	Stack<string> driver;
	driver.setSize(5);
	for (int i = 0; i < 4; ++i)
		driver.Push("A");

	try
	{
		driver.Push("B");
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexPushFullCase()
{
	cout << "complexPushFullCase ";
	bool passed = false;
	Stack<string> driver;
	driver.setSize(5);
	for (int i = 0; i < 4; ++i)
		driver.Push("A");
	driver.Push("B");

	try
	{
		driver.Push("This should throw");
	}

	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool complexPopEmpty()
{
	cout << "complexPopEmpty ";
	bool passed = false;
	Stack<string> driver;

	try
	{
		driver.Pop();
	}
	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool complexPopWithData()
{
	cout << "complexPopWithData ";
	bool passed = false;
	Stack<string> driver;
	driver.setSize(5);
	for (int i = 0; i < 4; ++i)
		driver.Push("A");
	driver.Push("B");

	try
	{

		string expected_return = "B";
		string actual = driver.Pop();
		string expected_new_top = "A";
		string actual_new_top = driver.Peek();
		if (expected_return == actual && expected_new_top == actual_new_top)
			passed = true;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexSetSizeNeg()
{
	cout << "complexSetSizeNeg ";
	bool passed = false;
	Stack<string> driver;

	try
	{
		driver.setSize(-1);
	}
	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool complexSetSize()
{
	cout << "complexSetSize ";
	bool passed = true;
	Stack<string> driver;

	try
	{
		driver.setSize(50);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexSetSizeToLessThanAllocatedData()
{
	cout << "complexSetSizeToLessThanAllocatedData ";
	bool passed = true;
	Stack<string> driver;
	driver.setSize(100);
	for (int i = 0; i < 100; ++i)
		driver.Push("A");
	try
	{
		driver.setSize(50);
	}
	catch (...)
	{
		passed = false;
	}
	return passed;
}

bool stressTest()
{
	cout << "stressTest ";
	bool passed = true;
	Stack<int> driver;
	driver.setSize(1000);
	try
	{
		for (int i = 0; i < 1000; ++i)
			driver.Push(i);
		for (int i = 0; i < 1000; ++i)
			driver.Pop();
		for (int i = 0; i < 500; ++i)
			driver.Push(i);
	}
	catch (...)
	{
		passed = false;
	}

	Stack<string> complexDriver;
	complexDriver.setSize(1000);
	try
	{
		for (int i = 0; i < 1000; ++i)
			complexDriver.Push("A");
		for (int i = 0; i < 1000; ++i)
			complexDriver.Pop();
		for (int i = 0; i < 500; ++i)
			complexDriver.Push("B");
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}