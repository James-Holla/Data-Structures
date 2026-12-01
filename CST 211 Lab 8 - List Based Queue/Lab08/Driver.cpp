/**********************************************************************************
* Author:			James Holland
* Filename:			Driver.cpp
* Date Created:		1/24/26
**********************************************************************************/
/*************************************************************
*
* Lab/Assignment: Lab 8 – Linked List Based Queue
*
* Overview:
*	This program contains the data structure called a queue that wraps around our
*	second lab (A templated doubly linked list)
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
#include "Queue.h"
#include <crtdbg.h>
#include <iostream>
using std::cout;
using std::cin;
using std::string;

typedef bool(*FunctionPointer)(); // I stole this function pointer idea from the test code you gave us

// primitive tests
bool primitiveDefaultCtor();
bool primitiveCopyCtor();
bool primitiveMoveCtor();
bool primitiveOpEquals();
bool primitiveMoveOpEquals();
bool primitiveEnqueue();
bool primitiveDequeueEmpty();
bool primitiveDequeueWithData();
bool primitivePeekEmpty();
bool primitivePeekWithData();
bool primitiveGetNumElements();

// complex tests
bool complexDefaultCtor();
bool complexCopyCtor();
bool complexMoveCtor();
bool complexOpEquals();
bool complexMoveOpEquals();
bool complexEnqueue();
bool complexDequeueEmpty();
bool complexDequeueWithData();
bool complexPeekEmpty();
bool complexPeekWithData();
bool complexGetNumElements();

// continual modification of stack (tests primitive && complex separately)
bool stressTest();

FunctionPointer test_functions[] =
{
	primitiveDefaultCtor,
	primitiveCopyCtor,
	primitiveMoveCtor,
	primitiveOpEquals,
	primitiveMoveOpEquals,
	primitiveEnqueue,
	primitiveDequeueEmpty,
	primitiveDequeueWithData,
	primitivePeekEmpty,
	primitivePeekWithData,
	primitiveGetNumElements,
	complexDefaultCtor,
	complexCopyCtor,
	complexMoveCtor,
	complexOpEquals,
	complexMoveOpEquals,
	complexEnqueue,
	complexDequeueEmpty,
	complexDequeueWithData,
	complexPeekEmpty,
	complexPeekWithData,
	complexGetNumElements,
	stressTest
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

bool primitiveDefaultCtor()
{
	cout << "********************************** PRIMITIVE (int) **********************************\n";
	cout << "primitiveDefaultCtor ";
	bool passed = false;
	Queue<int> driver;
	int expectedElements = 0;
	int actualElements = driver.getNumElements();

	if (expectedElements == actualElements)
		passed = true;

	return passed;
}

bool primitiveCopyCtor()
{
	cout << "primitiveCopyCtor ";
	bool passed = false;
	Queue<int> copy;
	for (int i = 0; i < 10; ++i)
		copy.Enqueue(i);
	Queue<int> copier = copy;

	if (copier.getNumElements() == copy.getNumElements())
		passed = true;

	return passed;
}

bool primitiveMoveCtor()
{
	cout << "primitiveMoveCtor ";
	bool passed = false;
	Queue<int> copy;
	for (int i = 0; i < 10; ++i)
		copy.Enqueue(i);
	Queue<int> copier = std::move(copy);

	if (copier.getNumElements() == 10)
		passed = true;

	return passed;
}

bool primitiveOpEquals()
{
	cout << "primitiveOpEquals ";
	bool passed = false;
	Queue<int> copy;
	for (int i = 0; i < 10; ++i)
		copy.Enqueue(i);
	Queue<int> copier;
	copier = copy;

	if (copier.getNumElements() == copy.getNumElements())
		passed = true;

	return passed;
}

bool primitiveMoveOpEquals()
{
	cout << "primitiveMoveOpEquals ";
	bool passed = false;
	Queue<int> copy;
	for (int i = 0; i < 10; ++i)
		copy.Enqueue(i);
	Queue<int> copier;
	copier = std::move(copy);

	if (copier.getNumElements() == 10 && copy.getNumElements() == 0)
		passed = true;

	return passed;
}

bool primitiveEnqueue()
{
	cout << "primitiveEnqueue ";
	bool passed = true;

	try
	{
		Queue<int> driver;
		for (int i = 0; i < 10; ++i)
			driver.Enqueue(i);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitiveDequeueEmpty()
{
	cout << "primitiveDequeueEmpty ";
	bool passed = false;
	Queue<int> driver;
	
	try
	{
		driver.Dequeue();
	}
	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool primitiveDequeueWithData()
{
	cout << "primitiveDequeueWithData ";
	bool passed = true;
	Queue<int> driver;
	for (int i = 0; i < 10; ++i)
		driver.Enqueue(i);

	try
	{
		driver.Dequeue();
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool primitivePeekEmpty()
{
	cout << "primitivePeekEmpty ";
	bool passed = false;
	Queue<int> driver;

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

bool primitivePeekWithData()
{
	cout << "primitivePeekWithData ";
	bool passed = true;
	Queue<int> driver;
	driver.Enqueue(1);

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

bool primitiveGetNumElements()
{
	cout << "primitiveGetNumElements ";
	bool passed = false;
	Queue<int> driver;
	driver.Enqueue(1);
	int expectedNum = 1;
	int actualNum = driver.getNumElements();
	
	if (expectedNum == actualNum)
		passed = true;

	return passed;
}

bool complexDefaultCtor()
{
	cout << "********************************** COMPLEX (std::string) **********************************\n";
	cout << "complexDefaultCtor ";
	bool passed = false;
	Queue<string> driver;
	int expectedElements = 0;
	int actualElements = driver.getNumElements();

	if (expectedElements == actualElements)
		passed = true;

	return passed;
}

bool complexCopyCtor()
{
	cout << "complexCopyCtor ";
	bool passed = false;
	Queue<string> copy;
	for (int i = 0; i < 10; ++i)
		copy.Enqueue("A");
	Queue<string> copier = copy;

	if (copier.getNumElements() == copy.getNumElements())
		passed = true;

	return passed;
}

bool complexMoveCtor()
{
	cout << "complexMoveCtor ";
	bool passed = false;
	Queue<string> copy;
	for (int i = 0; i < 10; ++i)
		copy.Enqueue("A");
	Queue<string> copier = std::move(copy);

	if (copier.getNumElements() == 10 && copy.getNumElements() == 0)
		passed = true;

	return passed;
}

bool complexOpEquals()
{
	cout << "complexOpEquals ";
	bool passed = false;
	Queue<string> copy;
	for (int i = 0; i < 10; ++i)
		copy.Enqueue("A");
	Queue<string> copier;
	copier = copy;

	if (copier.getNumElements() == copy.getNumElements())
		passed = true;

	return passed;
}

bool complexMoveOpEquals()
{
	cout << "complexMoveOpEquals ";
	bool passed = false;
	Queue<string> copy;
	for (int i = 0; i < 10; ++i)
		copy.Enqueue("A");
	Queue<string> copier;
	copier = std::move(copy);

	if (copier.getNumElements() == 10 && copy.getNumElements() == 0)
		passed = true;

	return passed;
}

bool complexEnqueue()
{
	cout << "complexEnqueue ";
	bool passed = true;

	try
	{
		Queue<string> driver;
		for (int i = 0; i < 10; ++i)
			driver.Enqueue("A");
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexDequeueEmpty()
{
	cout << "complexDequeueEmpty ";
	bool passed = false;
	Queue<string> driver;

	try
	{
		driver.Dequeue();
	}
	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool complexDequeueWithData()
{
	cout << "complexDequeueWithData ";
	bool passed = true;
	Queue<string> driver;
	for (int i = 0; i < 10; ++i)
		driver.Enqueue("A");

	try
	{
		driver.Dequeue();
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool complexPeekEmpty()
{
	cout << "complexPeekEmpty ";
	bool passed = false;
	Queue<string> driver;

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

bool complexPeekWithData()
{
	cout << "complexPeekWithData ";
	bool passed = true;
	Queue<string> driver;
	driver.Enqueue("A");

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

bool complexGetNumElements()
{
	cout << "complexGetNumElements ";
	bool passed = false;
	Queue<string> driver;
	driver.Enqueue("A");
	int expectedNum = 1;
	int actualNum = driver.getNumElements();

	if (expectedNum == actualNum)
		passed = true;

	return passed;
}

bool stressTest()
{
	cout << "stressTest ";
	bool passed = true;
	Queue<int> primitive;
	Queue<string> complex;
	for (int i = 0; i < 1000; ++i)
		primitive.Enqueue(i);
	for (int i = 0; i < 1000; ++i)
		primitive.Dequeue();
	for (int i = 0; i < 1000; ++i)
	{
		primitive.Enqueue(i);
		primitive.Peek();
		primitive.isEmpty();
		primitive.getNumElements();
	}

	for (int i = 0; i < 1000; ++i)
		complex.Enqueue("A");
	for (int i = 0; i < 1000; ++i)
		complex.Dequeue();
	for (int i = 0; i < 1000; ++i)
	{
		complex.Enqueue("BABA");
		complex.Peek();
		complex.isEmpty();
		complex.getNumElements();
	}

	return passed;
}
