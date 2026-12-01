/**********************************************************************************
* Author:			James Holland
* Filename:			exception.cpp
* Date Created:		1/5/26
* Modifications:	1/5/26 - Implemented exception class function definitions
*					1/6/26 - Fixed the setter/getter capitalization error
*							 Fixed/implemented ostream functionality
*
**********************************************************************************/
#include "exception.h"

Exception::Exception(): m_msg(nullptr)
{
}

Exception::~Exception()
{
	delete[] m_msg;
	m_msg = nullptr;
}

Exception::Exception(const char* msg)
{
	if (msg) 
	{
		m_msg = new char[strlen(msg) + 1];
		strcpy(m_msg, msg);
		m_msg[strlen(msg)] = '\0';
	}
	else 
	{
		m_msg = nullptr;
	}
}

Exception::Exception(const Exception& copy)
{
	if (copy.m_msg) 
	{
		m_msg = new char[strlen(copy.m_msg) + 1];
		strcpy(m_msg, copy.m_msg);
		m_msg[strlen(copy.m_msg)] = '\0';
	}
	else 
	{
		m_msg = nullptr;
	}
}

Exception::Exception(Exception&& copy) noexcept: m_msg(copy.m_msg)
{
	copy.m_msg = nullptr;
}

Exception& Exception::operator=(const Exception& rhs)
{
	if (this != &rhs) 
	{
		delete[] m_msg;
		if (rhs.m_msg) 
		{
			m_msg = new char[strlen(rhs.m_msg) + 1];
			strcpy(m_msg, rhs.m_msg);
			m_msg[strlen(rhs.m_msg)] = '\0';
		}
		else 
		{
			m_msg = nullptr;
		}
	}
	return *this;
}

Exception& Exception::operator=(Exception&& rhs) noexcept
{
	if (this != &rhs) 
	{
		delete[] m_msg;
		m_msg = rhs.m_msg;
		rhs.m_msg = nullptr;
	}
	return *this;
}

/**********************************************************************
* Purpose: This function returns the message initialized to m_msg
*
* Precondition:
*				m_msg must not be nullptr
*
* Postcondition:
*			    returns m_msg
*
************************************************************************/
const char* Exception::getMessage()
{
	return m_msg;
}

/**********************************************************************
* Purpose: This function sets the message initialized to m_msg
*
* Precondition:
*				msg must not be nullptr
*
* Postcondition:
*			    sets m_msg = msg (initializing m_msg to something more
*								  significant)
*
************************************************************************/
void Exception::setMessage(const char* msg)
{
	if (msg) 
	{
		m_msg = new char[strlen(msg) + 1];
		strcpy(m_msg, msg);
		m_msg[strlen(msg)] = '\0';
	}
	else
	{
		m_msg = nullptr;
	}
}

/**********************************************************************
* Purpose: This function allows ostream utilization
*
* Precondition:
*				no precondition
*
* Postcondition:
*			    outputs except.m_msg to the stream
*				(*usually* means it will console output the error)
*
************************************************************************/
ostream& operator<<(ostream& stream, const Exception& except)
{
	return stream << except.m_msg;
}
