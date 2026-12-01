/*************************************************************
* Author: James Holland
* Filename: exception.h
* Date Created: 1/8/26
* Modifications: 1/8/26 - Total Functionality
**************************************************************/
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using std::ostream;

/************************************************************************
* Class: Exception
*
* Purpose: This class creates an exception message to throw when a 
*		   consumer tries doing something invalid
*
* Manager functions:
* Exception ( )
* ~Exception ( )
* Exception ( const char* msg ) -> Creates a message with a const char*
* Exception ( const Exception& other )
* Exception ( Exception&& other )
* Exception & operator = ( const Exception& rhs ) -> copy assignment operator
* Exception & operator = ( Exception&& rhs ) -> move assignment operator
*
* Methods:
* getMessage ( ) -> returns m_msg data member (char * return type)
* setMessage ( ) -> initializes m_msg to whatever msg is
* ostream & operator << ( ostream& stream , const Exception& except )
*	-> Allows output stream to use this class w/o S/Getters.
*************************************************************************/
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