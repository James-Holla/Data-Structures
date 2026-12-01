/**********************************************************************************
* Author:			James Holland
* Filename:			Driver.cpp
* Date Created:		2/18/26
**********************************************************************************/
/*************************************************************
*
* Lab/Assignment: Lab 12 – Hash Table
*
* Overview:
*	This program contains the data structure called a hash table
*
* Input:
*	The input consists of a function pointer that contains test code that was
*	written by me.
*
* Output:
*	A list of the functions being called and a sign that says either passed or failed.
*
************************************************************/
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#include "HashTable.h"
using std::endl;
using std::cin;

struct Book
{
	string m_title;
	string m_author;
	int m_pages = 0;
};

int HashFunction(string key)
{
	bool large = false;
	int newKey = atoi(key.c_str());
	while (newKey > 2'100'000'000) // nearing the 32-bit integer limit
	{
		large = true;
		newKey = newKey / 1'000'000'000; // getting rid of a lot of the digit places to place it *more* randomly
	}

	if (large)
		return newKey;

	return atoi(key.c_str());
}

int HashFunction2(string key)
{
	bool large = false;
	int newKey = atoi(key.c_str());
	while (newKey > 2'100'000'000) // nearing the 32-bit integer limit
	{
		large = true;
		newKey = newKey / 500'000'000; // getting rid of a lot of the digit places to place it *more* randomly
	}

	if (large)
		return newKey;

	return atoi(key.c_str()) + 30;
}

void Display(int data)
{
	cout << data << ' ';
}

void Display(Book data)
{
	cout << "\nAuthor(s): " << data.m_author << " |Title: " << data.m_title << " |# of Pages: " << data.m_pages;
}

typedef bool(*FunctionPointer)();

// Primitive
bool p_Default_Ctor();
bool p_One_Arg_Ctor_Neg();
bool p_One_Arg_Ctor_Pos();
bool p_Copy_Ctor();
bool p_Move_Ctor();
bool p_Op_Equals();
bool p_Move_Op_Equals();
bool p_Set_Hash();
bool p_Insert_Empty();
bool p_Insert_With_Space();
bool p_Rehash_Call_Insert();
bool p_Delete_Empty();
bool p_Delete_Data();
bool p_Subscript_Out_of_Range();
bool p_Subscript_Inside_Range();
bool p_Traverse();

// Complex Testing
bool c_Default_Ctor();
bool c_One_Arg_Ctor_Neg();
bool c_One_Arg_Ctor_Pos();
bool c_Copy_Ctor();
bool c_Move_Ctor();
bool c_Op_Equals();
bool c_Move_Op_Equals();
bool c_Set_Hash();
bool c_Insert_Empty();
bool c_Insert_With_Space();
bool c_Rehash_Call_Insert();
bool c_Delete_Empty();
bool c_Delete_Data();
bool c_Subscript_Out_of_Range();
bool c_Subscript_Inside_Range();
bool c_Traverse();


FunctionPointer test_functions[] =
{
	p_Default_Ctor,
	p_One_Arg_Ctor_Neg,
	p_One_Arg_Ctor_Pos,
	p_Copy_Ctor,
	p_Move_Ctor,
	p_Op_Equals,
	p_Move_Op_Equals,
	p_Set_Hash,
	p_Insert_Empty,
	p_Insert_With_Space,
	p_Rehash_Call_Insert,
	p_Delete_Empty,
	p_Delete_Data,
	p_Subscript_Out_of_Range,
	p_Subscript_Inside_Range,
	p_Traverse,
	
	c_Default_Ctor,
	c_One_Arg_Ctor_Neg,
	c_One_Arg_Ctor_Pos,
	c_Copy_Ctor,
	c_Move_Ctor,
	c_Op_Equals,
	c_Move_Op_Equals,
	c_Set_Hash,
	c_Insert_Empty,
	c_Insert_With_Space,
	c_Rehash_Call_Insert,
	c_Delete_Empty,
	c_Delete_Data,
	c_Subscript_Out_of_Range,
	c_Subscript_Inside_Range,
	c_Traverse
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
		HashTable<string, int> hm;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_One_Arg_Ctor_Neg()
{
	cout << "p_One_Arg_Ctor_Neg ";
	bool passed = false;

	try
	{
		HashTable<string, int> hm(-5);
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool p_One_Arg_Ctor_Pos()
{
	cout << "p_One_Arg_Ctor_Pos ";
	bool passed = true;

	try
	{
		HashTable<string, int> hm(5);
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
		HashTable<string, int> hm;
		HashTable<string, int> hmCopy = hm;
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
		HashTable<string, int> hm;
		HashTable<string, int> hmMove = std::move(hm);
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
		HashTable<string, int> hm;
		HashTable<string, int> hmCopy;
		hmCopy = hm;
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
		HashTable<string, int> hm(30);
		HashTable<string, int> hmMove;
		hm.setHash(HashFunction);
		hmMove = std::move(hm);
		hmMove.Insert("1", 5);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Set_Hash()
{
	cout << "p_Set_Hash ";
	bool passed = true;
	HashTable<string, int> hm;

	try
	{
		hm.setHash(HashFunction); // HashFunction can be found at the top of Driver.cpp (this file)
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Insert_Empty()
{
	cout << "p_Insert_Empty ";
	bool passed = false;
	HashTable<string, int> hm;
	hm.setHash(HashFunction);

	try
	{
		hm.Insert("918317433", 500);
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool p_Insert_With_Space()
{
	cout << "p_Insert_With_Space ";
	bool passed = true;
	HashTable<string, int> hm(23);
	hm.setHash(HashFunction);

	try
	{
		hm.Insert("918317433", 500);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Rehash_Call_Insert()
{
	cout << "p_Rehash_Call_Insert ";
	bool passed = false;
	HashTable<string, int> hm(2);
	hm.setHash(HashFunction);

	int currentSize = 2;
	hm.Insert("918317433", 500);
	hm.Insert("53532454", 400);
	hm.Insert("4127895", 300);
	hm.Insert("124124515", 200);
	hm.Insert("15135", 100);
	hm.Insert("32532512", 350);
	hm.Insert("235235", 600);

	hm.setHash(HashFunction2);
	if (hm["235235"] == 600)
		passed = true;

	return passed;
}

bool p_Delete_Empty()
{
	cout << "p_Delete_Empty ";
	bool passed = false;
	HashTable<string, int> hm;

	try
	{
		hm.Delete("123456");
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool p_Delete_Data()
{
	cout << "p_Delete_Data ";
	bool passed = true;
	HashTable<string, int> hm(2);
	hm.setHash(HashFunction);

	try
	{
		hm.Insert("123456", 50);
		hm.Delete("123456");
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool p_Subscript_Out_of_Range()
{
	cout << "p_Subscript_Out_of_Range ";
	bool passed = false;
	HashTable<string, int> hm(2);
	hm.setHash(HashFunction);

	try
	{
		hm.Insert("123456", 50);
		hm["12345"];
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool p_Subscript_Inside_Range()
{
	cout << "p_Subscript_Inside_Range ";
	bool passed = false;
	HashTable<string, int> hm(2);
	hm.setHash(HashFunction);

	hm.Insert("123456", 50);
	int actual = hm["123456"];
	if (actual == 50)
		passed = true;

	return passed;
}

bool p_Traverse()
{
	cout << "p_Traverse ";
	bool passed = true;
	HashTable<string, int> hm(23);
	hm.setHash(HashFunction);

	hm.Insert("123456", 50);
	hm.Insert("123124", 40);
	hm.Insert("14574576", 120);
	hm.Insert("45784", 1450);
	hm.Insert("457457", 5);
	hm.Insert("123445745756", 58593);
	hm.Insert("457457", 875628);
	hm.Insert("8785463", 4572);
	hm.Insert("754732", 5739);
	hm.Insert("236265373", 17225691);

	hm.Traverse(Display);
	return passed;
}

bool c_Default_Ctor()
{
	cout << "************************************ COMPLEX (struct::Book) ************************************\n";
	cout << "c_Default_Ctor ";
	bool passed = true;

	try
	{
		HashTable<string, Book> hm;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_One_Arg_Ctor_Neg()
{
	cout << "c_One_Arg_Ctor_Neg ";
	bool passed = false;

	try
	{
		HashTable<string, Book> hm(-5);
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool c_One_Arg_Ctor_Pos()
{
	cout << "c_One_Arg_Ctor_Pos ";
	bool passed = true;

	try
	{
		HashTable<string, Book> hm(5);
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
		HashTable<string, Book> hm;
		HashTable<string, Book> hmCopy = hm;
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
		HashTable<string, Book> hm;
		HashTable<string, Book> hmMove = std::move(hm);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Op_Equals()
{
	cout << "c_Op_Equals ";
	bool passed = true;

	try
	{
		HashTable<string, Book> hm;
		HashTable<string, Book> hmCopy;
		hmCopy = hm;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Move_Op_Equals()
{
	cout << "c_Move_Op_Equals ";
	bool passed = true;

	try
	{
		HashTable<string, Book> hm;
		HashTable<string, Book> hmMove;
		hmMove = std::move(hm);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Set_Hash()
{
	cout << "c_Set_Hash ";
	bool passed = true;
	HashTable<string, Book> hm;

	try
	{
		hm.setHash(HashFunction); // HashFunction can be found at the top of Driver.cpp (this file)
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Insert_Empty()
{
	cout << "c_Insert_Empty ";
	bool passed = false;
	HashTable<string, Book> hm;
	hm.setHash(HashFunction);
	Book test = { "Cracking 101", "James D Holland", 213 };
	try
	{
		hm.Insert("918317433", test);
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool c_Insert_With_Space()
{
	cout << "c_Insert_With_Space ";
	bool passed = true;
	HashTable<string, Book> hm(23);
	hm.setHash(HashFunction);
	Book test = { "Cracking 101", "James D Holland", 213 };
	try
	{
		hm.Insert("918317433", test);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Rehash_Call_Insert()
{
	cout << "c_Rehash_Call_Insert ";
	bool passed = false;
	HashTable<string, Book> hm(2);
	hm.setHash(HashFunction);
	Book test = { "Cracking 101", "James D Holland", 213 };
	Book test1 = { "Harry Potter", "Harry Potter Author", 876 };
	Book test2 = { "Atomic Habits", "Mike 'the Evil' Jones", 13 };
	Book test3 = { "Foids", "Prince", 983 };
	Book test4 = { "How Don Toliver pulled Kali Uchis", "O.J. Simpson", 3 };
	Book test5 = { "Diary of a Wimpy Kid", "Greg Heffley", 253 };
	Book test6 = { "Cracking 102", "Don Toliver", 563 };

	hm.Insert("918317433", test);
	hm.Insert("53532454", test1);
	hm.Insert("4127895", test2);
	hm.Insert("124124515", test3);
	hm.Insert("15135", test4);
	hm.Insert("32532512", test5);
	hm.Insert("235235", test6);
	hm.setHash(HashFunction2);

	if (_stricmp(hm["235235"].m_author.c_str(), test6.m_author.c_str()) == 0)
		passed = true;

	return passed;
}

bool c_Delete_Empty()
{
	cout << "c_Delete_Empty ";
	bool passed = false;
	HashTable<string, Book> hm;

	try
	{
		hm.Delete("123456");
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool c_Delete_Data()
{
	cout << "c_Delete_Data ";
	bool passed = true;
	HashTable<string, Book> hm(2);
	hm.setHash(HashFunction);
	Book test = { "How Don Toliver pulled Kali Uchis", "O.J. Simpson", 3 };
	try
	{
		hm.Insert("123456", test);
		hm.Delete("123456");
	}
	catch (Exception ex)
	{
		passed = false;
	}

	return passed;
}

bool c_Subscript_Out_of_Range()
{
	cout << "c_Subscript_Out_of_Range ";
	bool passed = false;
	HashTable<string, Book> hm(2);
	hm.setHash(HashFunction);
	Book test = { "How Don Toliver pulled Kali Uchis", "O.J. Simpson", 3 };
	try
	{
		hm.Insert("123456", test);
		hm["12345"];
	}
	catch (Exception ex)
	{
		passed = true;
	}

	return passed;
}

bool c_Subscript_Inside_Range()
{
	cout << "c_Subscript_Inside_Range ";
	bool passed = false;
	HashTable<string, Book> hm(2);
	hm.setHash(HashFunction);
	Book test = { "Foids", "Prince", 983 };
	hm.Insert("123456", test);
	Book actual = hm["123456"];
	if (actual.m_author == "Prince")
		passed = true;

	return passed;
}

bool c_Traverse()
{
	cout << "\nTRAVERSAL\n";
	bool passed = true;
	HashTable<string, Book> hm(23);
	hm.setHash(HashFunction);
	Book test = { "Cracking 101", "James D Holland", 213 };
	Book test1 = { "Harry Potter", "Harry Potter Author", 876 };
	Book test2 = { "Atomic Habits", "Mike 'the Evil' Jones", 13 };
	Book test3 = { "Foids", "Prince", 983 };
	Book test4 = { "How Don Toliver pulled Kali Uchis", "O.J. Simpson", 3 };
	Book test5 = { "Diary of a Wimpy Kid", "Greg Heffley", 253 };
	Book test6 = { "Cracking 102", "Don Toliver", 563 };

	hm.Insert("123456", test);
	hm.Insert("123124", test1);
	hm.Insert("14574576", test2);
	hm.Insert("45784", test3);
	hm.Insert("457457", test4);
	hm.Insert("123445745756", test5);
	hm.Insert("457457", test6);

	hm.Traverse(Display);
	cout << endl;
	cout << "\nc_Traverse ";
	return passed;
}