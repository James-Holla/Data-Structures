/**********************************************************************************
* Author:			James Holland
* Filename:			exception.h
* Date Created:		1/5/26
* Modifications:	1/5/26 - Implemented class definition
*					1/6/26 - Fixed the setter/getter capitalization error
*
**********************************************************************************/
#define _CRT_SECURE_NO_WARNINGS
#define _CRTDBG_MAP_ALLOC
#pragma once
#include <crtdbg.h>
#include <iostream>
using std::cout;
using std::move;
using std::endl;
using std::ostream;

/*********************************************************************************
* Class: Exception
*
* Purpose: This class creates an exception handler for the Array class
*
* Manager functions:
* Exception ( )
* ~Exception( )
* Exception ( const char* msg ); -> This ctor sets m_msg to msg
* Exception ( const Exception& copy ); -> copy ctor
* Exception ( Exception&& copy ) noexcept; -> move ctor
* Exception & operator = (const Exception& rhs ); -> op =
* Exception & operator = (Exception&& rhs ) noexcept; -> move op =
*
* Methods:
* getMessage ( ) -> returns dereferenced message
* setMessage ( const char * msg ) -> sets dereferenced message
* operator << ( ostream & stream, const Exception & except) -> allows ostream mgmt
**********************************************************************************/

class Exception
{
public:
	Exception();
	~Exception();
	Exception(const char* msg);
	Exception(const Exception& copy);
	Exception(Exception&& copy) noexcept;
	Exception& operator=(const Exception& rhs);
	Exception& operator=(Exception&& rhs) noexcept;
	const char* getMessage();
	void setMessage(const char* msg);
	friend ostream& operator<<(ostream& stream, const Exception& except);

private:
	char* m_msg;
};