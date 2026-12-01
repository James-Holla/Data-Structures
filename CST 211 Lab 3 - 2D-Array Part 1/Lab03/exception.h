/*************************************************************
* Author: James Holland
* Filename: exception.h
* Date Created: 1/8/26
* Modification: 1/12/26 - Removed _CRT_SECURE_NO_WARNINGS function and started complying with the safer functions
*						- Removed #pragma once and replaced it with the correct #ifndef
**************************************************************/
//#define _CRT_SECURE_NO_WARNINGS
#ifndef EXCEPTION_H
#define EXCEPTION_H
#include <iostream>
using std::ostream;
using std::cout;
using std::move;
using std::endl;

/************************************************************************
* Class: Exception
*
* Purpose: This class creates an exception message to throw when a
*		   consumer tries doing something invalid
*
* Manager functions:
* Exception ( )
* ~Exception ( )
* Exception ( const char* msg ) 
*		-> Creates a message with a const char*
* Exception ( const Exception& other )
* Exception ( Exception&& other )
* Exception & operator = ( const Exception& rhs ) 
* Exception & operator = ( Exception&& rhs ) 
*
* Methods:
* getMessage ( ) 
*		-> returns m_msg data member (char * return type)
* setMessage ( ) 
*		-> initializes m_msg to whatever msg is
* ostream & operator << ( ostream& stream , const Exception& except )
*		-> Allows output stream to use this class w/o S/Getters.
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
	char* m_msg; // private data member used to initialize exception descriptions
};

#endif