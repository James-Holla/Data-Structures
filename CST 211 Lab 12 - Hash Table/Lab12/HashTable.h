/**********************************************************************************
* Author:			James Holland
* Filename:			HashTable.h
* Date Created:		2/18/26
**********************************************************************************/
#include "Exception.h"
using std::string;
using std::cout;

#include <vector>
using std::vector;

#include <list>
using std::list;
using std::pair;
using std::iterator;

#include <queue>
using std::queue;

/************************************************************************
* Class: HashTable
*
* Purpose: This class creates a templated hash table that uses the
*          following STL data structures:
*          - vector - list - pair - queue (for rehash purposes)
*
* Manager functions:
* HashTable ( )
*	-> m_table = default vector ctor
*	-> m_hash = nullptr
*	-> m_allocated = false
* HashTable ( int size )
*	-> Enables allocation of size for the hashtable
*	-> m_table = m_table.resize(size)
*	-> m_hash = nullptr
*	-> m_allocated = false
* HashTable ( const HashTable <K, V> & copy )
* HashTable ( HashTable <K, V> && copy ) noexcept
* HashTable <K, V> & operator = ( const HashTable <K, V> & rhs )
* HashTable <K, V> & operator = ( HashTable <K, V> && rhs ) noexcept
* ~HashTable ( )
*	-> All values defaulted to defaults defined in default ctor
*
* Methods:
* Insert ( K key, V value )
*	-> Basic method that takes in a key to figure out where in the index to put the given value
* setHash ( int ( *hash ) ( K key ) )
*	-> Function pointer-based setter that decides how keys are worked on
* V operator [ ] ( K key )
*	-> Subscript operator used to access the linked lists' pairs to see/modify a value
* Delete ( K key )
*	-> Basic method that takes in a key to locate the target value inside the table
* Traverse ( void ( *visit ) ( V value )
*	-> void function pointer that visits each linked list (and pair inside the lists) inside the vector
* size_t getSizeOfHashVector ( )
*	-> Test function used to determine the new size of the hash table
* Rehash ( )
*	-> void function that resizes the hash table (&& reorganizes pairs) when lists become too long
*************************************************************************/
#ifndef HASHTABLE_H
#define HASHTABLE_H

template <typename K, typename V>
class HashTable
{
public:
	HashTable();
	HashTable(int size);
	HashTable(const HashTable<K, V>& copy);
	HashTable(HashTable<K, V>&& copy) noexcept;
	HashTable<K, V>& operator=(const HashTable<K, V>& rhs);
	HashTable<K, V>& operator=(HashTable<K, V>&& rhs) noexcept;
	~HashTable();

	void Insert(K key, V value);
	void setHash(int (*hash)(K key));
	V operator[](K key);
	void Delete(K key);
	void Traverse(void (*visit)(V value));
	void Resize(int size);
	size_t getSizeOfHashVector(); // only used in testing
private:
	vector<list<pair<K, V>>> m_table;
	int(*m_hash)(K key);
	void Rehash();
	void ShrinkTo(int size);
};

/**********************************************************************
* Purpose:
*		-> This is the default ctor for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Instantiates a HashTable with default values
************************************************************************/
template<typename K, typename V>
inline HashTable<K, V>::HashTable(): m_table(vector<list<pair<K, V>>>()), m_hash(nullptr)
{
}

/**********************************************************************
* Purpose:
*		-> This is the one-arg ctor for the hash table
*
* Precondition:
*		-> The given resize must be positive
*
* Postcondition:
*		-> Instantiates a HashTable with allocated space
************************************************************************/
template<typename K, typename V>
inline HashTable<K, V>::HashTable(int size): m_table(vector<list<pair<K, V>>>()), m_hash(nullptr)
{
	if (size < 0)
		throw Exception("Error: size must be positive.");
	m_table.resize(size);
}

/**********************************************************************
* Purpose:
*		-> This is the copy ctor for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Instantiates a HashTable from another HashTable
************************************************************************/
template<typename K, typename V>
inline HashTable<K, V>::HashTable(const HashTable<K, V>& copy) : m_table(copy.m_table), m_hash(copy.m_hash)
{
}

/**********************************************************************
* Purpose:
*		-> This is the move ctor for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Instantiates a HashTable from another HashTable
************************************************************************/
template<typename K, typename V>
inline HashTable<K, V>::HashTable(HashTable<K, V>&& copy) noexcept : m_table(std::move(copy.m_table)), m_hash(std::move(copy.m_hash))
{
	copy.m_table = {};
	copy.m_hash = nullptr;
}

/**********************************************************************
* Purpose:
*		-> This is the op = for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Assigns the copied values to the LHS HashTable
************************************************************************/
template<typename K, typename V>
inline HashTable<K, V>& HashTable<K, V>::operator=(const HashTable<K, V>& rhs)
{
	if (this != &rhs)
	{
		m_table = rhs.m_table;
		m_hash = rhs.m_hash;
	}
	return *this;
}

/**********************************************************************
* Purpose:
*		-> This is the move op = for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Assigns the stolen values to the LHS HashTable
************************************************************************/
template<typename K, typename V>
inline HashTable<K, V>& HashTable<K, V>::operator=(HashTable<K, V>&& rhs) noexcept
{
	if (this != &rhs)
	{
		m_table = std::move(rhs.m_table);
		m_hash = std::move(rhs.m_hash);
		rhs.m_table = {};
		rhs.m_hash = nullptr;
	}
	return *this;
}

/**********************************************************************
* Purpose:
*		-> This is the dtor for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Defaults all values of the HashTable
************************************************************************/
template<typename K, typename V>
inline HashTable<K, V>::~HashTable()
{
	m_table = {};
	m_hash = nullptr;
}

/**********************************************************************
* Purpose:
*		-> This is the Insert function for the hash table
*
* Precondition:
*		-> The HashTable must have allocated space
*
* Postcondition:
*		-> Inserts a pair (key && value) inside a selected bucket
************************************************************************/
template<typename K, typename V>
inline void HashTable<K, V>::Insert(K key, V value)
{
	if (m_table.capacity() == 0)
		throw Exception("Error: Vector was not allocated");

	int bucket = m_hash(key) % m_table.size();
	cout << "I am going to be inserted inside of bucket #" << bucket << std::endl;
	pair<K, V> newNode(key, value);
	m_table[bucket].push_back(newNode);
}

/**********************************************************************
* Purpose:
*		-> This is the setHash function for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> HashTable now knows what to do with the keys to store them
*		   && the HashTable is rehashed
************************************************************************/
template<typename K, typename V>
inline void HashTable<K, V>::setHash(int(*hash)(K key))
{
	if (!m_hash)
		m_hash = hash;
	else
	{
		m_hash = hash;
		Rehash();
	}
}

/**********************************************************************
* Purpose:
*		-> This is the subscript operator for the hash table
*
* Precondition:
*		-> The given key must be located inside the HashTable
*
* Postcondition:
*		-> The value corresponding to the given key is returned
************************************************************************/
template<typename K, typename V>
inline V HashTable<K, V>::operator[](K key)
{
	int bucket = m_hash(key) % m_table.size();
	cout << "I am located inside of bucket #" << bucket << std::endl;
	for (typename list<pair<K, V>>::iterator i = m_table[bucket].begin(); i != m_table[bucket].end(); ++i)
	{
		if (i->first == key)
			return i->second;
	}

	throw Exception("Error: Key not found in hashtable");
}

/**********************************************************************
* Purpose:
*		-> This is the Delete function for the hash table
*
* Precondition:
*		-> The given key must be located inside the HashTable
*
* Postcondition:
*		-> The value corresponding to the given key is removed from the table
************************************************************************/
template<typename K, typename V>
inline void HashTable<K, V>::Delete(K key)
{
	if (m_table.capacity() == 0 || m_table.size() == 0)
		throw Exception("Error: table is empty.");

	bool found = false;
	int bucket = m_hash(key) % m_table.size();

	for (auto i = m_table[bucket].begin(); i != m_table[bucket].end(); ++i)
	{
		if (i->first == key)
		{
			found = true;
			m_table[bucket].erase(i);
			break;
		}
	}

	if (!found)
		throw Exception("Error: table does not contain key.");
}

/**********************************************************************
* Purpose:
*		-> This is the traverse function for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Each pair is visited from an outside function
************************************************************************/
template<typename K, typename V>
inline void HashTable<K, V>::Traverse(void(*visit)(V value))
{
	typename list<pair<K, V>>::iterator j;
	
	for (int i = 0; i < m_table.size(); ++i)
	{
		for (j = m_table[i].begin(); j != m_table[i].end(); ++j)
		{
			visit(j->second);
		}
	}
}

template<typename K, typename V>
inline void HashTable<K, V>::Resize(int size)
{
	if (size < 0)
		throw Exception("Error: resize must be a positive integer.");

	m_table.resize(size);
	Rehash();
}

/**********************************************************************
* Purpose:
*		-> This is the getSizeOfHashVector function for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> The number of buckets allocated is returned
************************************************************************/
template<typename K, typename V>
inline size_t HashTable<K, V>::getSizeOfHashVector()
{
	return m_table.size();
}

/**********************************************************************
* Purpose:
*		-> This is the (private) Rehash function for the hash table
*
* Precondition:
*		-> None
*
* Postcondition:
*		-> Each pair is pushed into a queue, the hash table is purged,
*          the hash table allocates more space, the queue re-inserts the
*          pairs with the rehashed hash table
************************************************************************/
template<typename K, typename V>
inline void HashTable<K, V>::Rehash()
{
	queue<pair<K, V>> dataHolder;

	// go through entire hash table
	// collect all data and put it inside queue
	for (int i = 0; i < m_table.size(); ++i)
	{
		for (auto j = m_table[i].begin(); j != m_table[i].end(); ++j)
		{
			dataHolder.push(*j); // pushing current data onto queue
		}
	}

	// purge data inside hash table
	for (int i = 0; i < m_table.size(); ++i)
	{
		m_table[i].clear();
	}
	
	// re-insert data with the larger sized array
	while (!dataHolder.empty())
	{
		Insert(dataHolder.front().first, dataHolder.front().second);
		dataHolder.pop();
	}
}

template<typename K, typename V>
inline void HashTable<K, V>::ShrinkTo(int size)
{

}

#endif