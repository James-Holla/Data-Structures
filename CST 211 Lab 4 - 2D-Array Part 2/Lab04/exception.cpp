/*************************************************************
* Author: James Holland
* Filename: exception.cpp
* Date Created: 1/8/26
* Modification: 1/12/26 - Replaced all strcpy functions with strcpy_s to practice safer functions.
*				1/13/26 - Added a delete[] m_msg in the 1-arg ctor as suggested by a TA
**************************************************************/
#include "exception.h"

Exception::Exception() : m_msg(nullptr)
{
}

Exception::~Exception()
{
	delete[] m_msg;
}

/**********************************************************************
* Purpose:
*		-> This function is a one-arg ctor with a const char* parameter
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Instantiates a node with const char* msg
************************************************************************/
Exception::Exception(const char* msg) : m_msg(nullptr)
{
	if (msg)
	{
		delete[] m_msg;
		m_msg = new char[strlen(msg) + 1];
		strcpy_s(m_msg, strlen(msg) + 1, msg);
	}
}

Exception::Exception(const Exception& copy) : m_msg(nullptr)
{
	if (copy.m_msg)
	{
		m_msg = new char[strlen(copy.m_msg) + 1];
		strcpy_s(m_msg, strlen(copy.m_msg) + 1, copy.m_msg);
	}
}

Exception::Exception(Exception&& copy) noexcept : m_msg(copy.m_msg)
{
	copy.m_msg = nullptr;
}

Exception& Exception::operator=(const Exception& rhs)
{
	if (this != &rhs)
	{
		delete[] m_msg;

		if (!rhs.m_msg)
			m_msg = nullptr;

		else
		{
			m_msg = new char[strlen(rhs.m_msg) + 1];
			strcpy_s(m_msg, strlen(rhs.m_msg) + 1, rhs.m_msg);
		}
	}

	return *this;
}

Exception& Exception::operator=(Exception&& rhs) noexcept
{
	if (this != &rhs)
	{
		delete[] m_msg;

		if (rhs.m_msg)
		{
			m_msg = rhs.m_msg;
			rhs.m_msg = nullptr;
		}

		else
		{
			m_msg = nullptr;
		}
	}

	return *this;
}

/**********************************************************************
* Purpose:
*		-> This function returns m_msg data member (const char *)
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> returns m_msg
************************************************************************/
const char* Exception::getMessage()
{
	return m_msg;
}

/**********************************************************************
* Purpose:
*		-> This function sets m_msg data member with parameter msg (const char *)
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> sets m_msg = msg
************************************************************************/
void Exception::setMessage(const char* msg)
{
	if (msg)
	{
		delete[] m_msg;
		m_msg = new char[strlen(msg) + 1];
		strcpy_s(m_msg, strlen(msg) + 1, msg);
	}

	else
	{
		m_msg = nullptr;
	}
}

/**********************************************************************
* Purpose:
*		-> This function returns an output of m_msg data member
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> returns stream << except.m_msg
************************************************************************/
ostream& operator<<(ostream& stream, const Exception& except)
{
	return stream << except.m_msg;
}
