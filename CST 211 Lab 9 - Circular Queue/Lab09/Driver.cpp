/**********************************************************************************
* Author:			James Holland
* Filename:			Driver.cpp
* Date Created:		1/24/26
* Modifications:    1/27/26 - Finished up the logic for complex testing
**********************************************************************************/
/*************************************************************
*
* Lab/Assignment: Lab 9 – Circular Queue
*
* Overview:
*	This program contains the data structure called a queue that wraps around our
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
#include "Queue.h"
#include <crtdbg.h>
#include <iostream>
using std::cout;
using std::cin;
using std::string;

typedef bool(*FunctionPointer)(); // I stole this function pointer idea from the test code you gave us

// primitive tests
bool primitive_default_ctor();
bool primitive_one_arg_ctor_neg();
bool primitive_one_arg_ctor_pos();
bool primitive_copy_ctor();
bool primitive_move_ctor();
bool primitive_op_equals();
bool primitive_move_op_equals();
bool primitive_enqueue_empty();
bool primitive_enqueue_some_data();
bool primitive_enqueue_full();
bool primitive_dequeue_empty();
bool primitive_dequeue_some_data();
bool primitive_dequeue_full();
bool primitive_peek_empty();
bool primitive_peek_not_empty();
bool primitive_get_size();
bool primitive_is_empty();
bool primitive_is_full();

// complex tests
bool complex_default_ctor();
bool complex_one_arg_ctor_neg();
bool complex_one_arg_ctor_pos();
bool complex_copy_ctor();
bool complex_move_ctor();
bool complex_op_equals();
bool complex_move_op_equals();
bool complex_enqueue_empty();
bool complex_enqueue_some_data();
bool complex_enqueue_full();
bool complex_dequeue_empty();
bool complex_dequeue_some_data();
bool complex_dequeue_full();
bool complex_peek_empty();
bool complex_peek_not_empty();
bool complex_get_size();
bool complex_is_empty();
bool complex_is_full();

FunctionPointer test_functions[] =
{
	primitive_default_ctor,
	primitive_one_arg_ctor_neg,
	primitive_one_arg_ctor_pos,
	primitive_copy_ctor,
	primitive_move_ctor,
	primitive_op_equals,
	primitive_move_op_equals,
	primitive_enqueue_empty,
	primitive_enqueue_some_data,
	primitive_enqueue_full,
    primitive_dequeue_empty,
    primitive_dequeue_some_data,
    primitive_dequeue_full,
    primitive_peek_empty,
    primitive_peek_not_empty,
    primitive_get_size,
    primitive_is_empty,
    primitive_is_full,

    complex_default_ctor,
	complex_one_arg_ctor_neg,
	complex_one_arg_ctor_pos,
    complex_copy_ctor,
    complex_move_ctor,
    complex_op_equals,
    complex_move_op_equals,
    complex_enqueue_empty,
    complex_enqueue_some_data,
    complex_enqueue_full,
    complex_dequeue_empty,
    complex_dequeue_some_data,
    complex_dequeue_full,
    complex_peek_empty,
    complex_peek_not_empty,
    complex_get_size,
    complex_is_empty,
    complex_is_full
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

bool primitive_default_ctor()
{
	cout << "************************************************ PRIMITIVE (int) ******************************************************\n";
	cout << "primitive_default_ctor ";
	bool passed = true;

	try
	{
		Queue<string> driver;
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool primitive_one_arg_ctor_neg()
{
	cout << "primitive_one_arg_ctor_neg ";
	bool passed = false;

	try
	{
		Queue<string> driver(-4);
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool primitive_one_arg_ctor_pos()
{
	cout << "primitive_one_arg_ctor_pos ";
	bool passed = true;

	try
	{
		Queue<string> driver(5);
		if (driver.getSize() != 5)
			passed = false;
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool primitive_copy_ctor()
{
	cout << "primitive_copy_ctor ";
	bool passed = false;
	Queue<string> copy(10);
	Queue<string> copy_ctord_queue = copy;
	int expectedSize = 10;

	if (copy_ctord_queue.getSize() == expectedSize)
		passed = true;

	return passed;
}

bool primitive_move_ctor()
{
	cout << "primitive_move_ctor ";
	bool passed = false;
	Queue<string> copy(10);
	Queue<string> move_ctord_queue = std::move(copy);
	int expectedSize = 10;
	int defaultSize = 0;

	if (move_ctord_queue.getSize() == expectedSize && copy.getSize() == defaultSize)
		passed = true;

	return passed;
}

bool primitive_op_equals()
{
	cout << "primitive_op_equals ";
	bool passed = false;
	Queue<string> copy(10);
	Queue<string> default_to_copy_assignment_queue;
	default_to_copy_assignment_queue = copy;
	int expectedSize = 10;

	if (default_to_copy_assignment_queue.getSize() == expectedSize)
		passed = true;

	return passed;
}

bool primitive_move_op_equals()
{
	cout << "primitive_move_op_equals ";
	bool passed = false;
	Queue<string> copy(10);
	Queue<string> default_to_move_assignment_queue;
	default_to_move_assignment_queue = std::move(copy);
	int expectedSize = 10;
	int defaultSize = 1;

	if (default_to_move_assignment_queue.getSize() == expectedSize && copy.getSize() == defaultSize)
		passed = true;

	return passed;
}

bool primitive_enqueue_empty()
{
	cout << "primitive_enqueue_empty ";
	bool passed = true;
	try
	{
		Queue<int> driver(5);
		driver.Enqueue(1);
	}
	catch (Exception ex)
	{
		passed = false;
	}
	return passed;
}

bool primitive_enqueue_some_data()
{
	cout << "primitive_enqueue_some_data ";
	bool passed = true;

	try
	{
		Queue<int> driver(5);
		for (int i = 0; i < 3; ++i)
			driver.Enqueue(i);
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool primitive_enqueue_full()
{
	cout << "primitive_enqueue_full ";
	bool passed = false;

	try
	{
		Queue<int> driver(5);
		for (int i = 0; i < 10; ++i)
			driver.Enqueue(i);
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool primitive_dequeue_empty()
{
	cout << "primitive_dequeue_empty ";
	bool passed = false;
	try
	{
		Queue<string> driver(5);
		driver.Dequeue();
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool primitive_dequeue_some_data()
{
	cout << "primitive_dequeue_some_data ";
	bool passed = true;

	try
	{
		Queue<int> driver(5);
		for (int i = 0; i < 3; ++i)
			driver.Enqueue(i);

		driver.Dequeue();
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool primitive_dequeue_full()
{
	cout << "primitive_dequeue_full ";
	bool passed = true;

	try
	{
		Queue<int> driver(5);
		for (int i = 0; i < 5; ++i)
			driver.Enqueue(i);
		for (int i = 0; i < 5; ++i)
		{
			driver.Dequeue();
		}
		for (int i = 0; i < 5; ++i)
			driver.Enqueue(i);
		for (int i = 0; i < 5; ++i)
			driver.Dequeue();
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool primitive_peek_empty()
{
	cout << "primitive_peek_empty ";
	bool passed = false;

	try
	{
		Queue<string> driver(5);
		driver.Peek();
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool primitive_peek_not_empty()
{
	cout << "primitive_peek_not_empty ";
	bool passed = true;

	try
	{
		Queue<int> driver(5);
		driver.Enqueue(1);
		int expectedValue = 1;
		int actualValue = driver.Peek();
		if (expectedValue != actualValue)
			passed = false;
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool primitive_get_size()
{
	cout << "primitive_get_size ";
	bool passed = false;
	Queue<string> driver(5);

	int expectedSize = 5;
	int actualSize = driver.getSize();

	if (expectedSize == actualSize)
		passed = true;

	return passed;
}

bool primitive_is_empty()
{
	cout << "primitive_is_empty ";
	bool passed = false;
	Queue<int> empty(5);
	Queue<int> data_filled(5);
	data_filled.Enqueue(1);
	
	if (empty.isEmpty() && !(data_filled.isEmpty()))
		passed = true;

	return passed;
}

bool primitive_is_full()
{
	cout << "primitive_is_full ";
	bool passed = false;
	Queue<int> empty(5);
	Queue<int> data_filled(5);
	for (int i = 0; i < 5; ++i)
		data_filled.Enqueue(i);

	if (!(empty.isFull()) && data_filled.isFull())
		passed = true;

	return passed;
}

bool complex_default_ctor()
{
	cout << "************************************************ COMPLEX (string) ******************************************************\n";
	cout << "complex_default_ctor ";
	bool passed = true;

	try
	{
		Queue<string> driver;
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool complex_one_arg_ctor_neg()
{
	cout << "complex_one_arg_ctor_neg ";
	bool passed = false;

	try
	{
		Queue<string> driver(-4);
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool complex_one_arg_ctor_pos()
{
	cout << "complex_one_arg_ctor_pos ";
	bool passed = true;

	try
	{
		Queue<string> driver(5);
		if (driver.getSize() != 5)
			passed = false;
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool complex_copy_ctor()
{
	cout << "complex_copy_ctor ";
	bool passed = false;
	Queue<string> copy(10);
	Queue<string> copy_ctord_queue = copy;
	int expectedSize = 10;

	if (copy_ctord_queue.getSize() == expectedSize)
		passed = true;

	return passed;
}

bool complex_move_ctor()
{
	cout << "complex_move_ctor ";
	bool passed = false;
	Queue<string> copy(10);
	Queue<string> move_ctord_queue = std::move(copy);
	int expectedSize = 10;
	int defaultSize = 0;

	if (move_ctord_queue.getSize() == expectedSize && copy.getSize() == defaultSize)
		passed = true;

	return passed;
}

bool complex_op_equals()
{
	cout << "complex_op_equals ";
	bool passed = false;
	Queue<string> copy(10);
	Queue<string> default_to_copy_assignment_queue;
	default_to_copy_assignment_queue = copy;
	int expectedSize = 10;

	if (default_to_copy_assignment_queue.getSize() == expectedSize)
		passed = true;

	return passed;
}

bool complex_move_op_equals()
{
	cout << "complex_move_op_equals ";
	bool passed = false;
	Queue<string> copy(10);
	Queue<string> default_to_move_assignment_queue;
	default_to_move_assignment_queue = std::move(copy);
	int expectedSize = 10;
	int defaultSize = 1;

	if (default_to_move_assignment_queue.getSize() == expectedSize && copy.getSize() == defaultSize)
		passed = true;

	return passed;
}

bool complex_enqueue_empty()
{
	cout << "complex_enqueue_empty ";
	bool passed = true;
	try
	{
		Queue<string> driver(5);
		driver.Enqueue("A");
	}
	catch (Exception ex)
	{
		passed = false;
	}
	return passed;
}

bool complex_enqueue_some_data()
{
	cout << "complex_enqueue_some_data ";
	bool passed = true;

	try
	{
		Queue<string> driver(5);
		for (int i = 0; i < 3; ++i)
			driver.Enqueue("A");
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool complex_enqueue_full()
{
	cout << "complex_enqueue_full ";
	bool passed = false;

	try
	{
		Queue<string> driver(5);
		for (int i = 0; i < 10; ++i)
			driver.Enqueue("A");
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool complex_dequeue_empty()
{
	cout << "complex_dequeue_empty ";
	bool passed = false;
	try
	{
		Queue<string> driver(5);
		driver.Dequeue();
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool complex_dequeue_some_data()
{
	cout << "complex_dequeue_some_data ";
	bool passed = true;

	try
	{
		Queue<string> driver(5);
		for (int i = 0; i < 3; ++i)
			driver.Enqueue("A");

		driver.Dequeue();
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool complex_dequeue_full()
{
	cout << "complex_dequeue_full ";
	bool passed = true;

	try
	{
		Queue<string> driver(5);
		for (int i = 0; i < 5; ++i)
			driver.Enqueue("A");
		for (int i = 0; i < 5; ++i)
			driver.Dequeue();
		for (int i = 0; i < 5; ++i)
			driver.Enqueue("A");
		for (int i = 0; i < 5; ++i)
			driver.Dequeue();
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool complex_peek_empty()
{
	cout << "complex_peek_empty ";
	bool passed = false;

	try
	{
		Queue<string> driver(5);
		driver.Peek();
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool complex_peek_not_empty()
{
	cout << "complex_peek_not_empty ";
	bool passed = true;

	try
	{
		Queue<string> driver(5);
		driver.Enqueue("A");
		string expectedValue = "A";
		string actualValue = driver.Peek();
		if (expectedValue != actualValue)
			passed = false;
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool complex_get_size()
{
	cout << "complex_get_size ";
	bool passed = false;
	Queue<string> driver(5);

	int expectedSize = 5;
	int actualSize = driver.getSize();

	if (expectedSize == actualSize)
		passed = true;

	return passed;
}

bool complex_is_empty()
{
	cout << "complex_is_empty ";
	bool passed = false;
	Queue<string> empty(5);
	Queue<string> data_filled(5);
	data_filled.Enqueue("A");

	if (empty.isEmpty() && !(data_filled.isEmpty()))
		passed = true;

	return passed;
}

bool complex_is_full()
{
	cout << "complex_is_full ";
	bool passed = false;
	Queue<string> empty(5);
	Queue<string> data_filled(5);
	for (int i = 0; i < 5; ++i)
		data_filled.Enqueue("A");

	if (!(empty.isFull()) && data_filled.isFull())
		passed = true;

	return passed;
}