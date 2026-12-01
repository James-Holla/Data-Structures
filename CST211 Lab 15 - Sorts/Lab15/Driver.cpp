/**********************************************************************************
* Author:			James Holland
* Filename:			Driver.cpp
* Date Created:		3/8/26
**********************************************************************************/
/*************************************************************
*
* Lab/Assignment: Lab 15 – Sorts
*
* Overview:
*	This program contains a wide range of sorting algorithms
*
* Input:
*	The input consists of both small and large datasets randomized using srand(time(NULL))
*
* Output:
*	- A list of the sorts outputting "*sort name* Sort Completed\n"
*   - A file titled "Holland-James_Sort_Comparison.txt" that outputs 
*   every thousandth number sorted along with the time elapsed in milliseconds
*
************************************************************/
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#include "Array.h"
using std::cout;
#include <vector>
using std::vector;
#include <chrono>

#include "vec_sort.h" // all vector sorting algorithms
#include "adt_sort.h" // all abstract data type (Lab 1 array) sorting algorithms
#include "nat_sort.h" // all native int array sorting algorithms

void InitializeDatasets(const int& num_elements, vector<int>& vec, Array<int>& adt, int*& nat);
void TotalSortingTime(std::chrono::duration<double, std::milli> duration);

int main()
{
	// OUTPUT FILE IS NAMED => "Holland-James_Sort_Comparison.txt", look for it inside lab 15 folder

	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	// memory leak to test with
	// int* leak = new int;

	const int TIME_PRECISION = 15; // iomanip type shift

	/* SMALL DATASET*/
	const int SLOW_NUM_ELEMENTS = 10'000;
	vector<int> vec_slow_default(SLOW_NUM_ELEMENTS);
	Array<int> adt_slow_default(SLOW_NUM_ELEMENTS);
	int* nat_slow_default = new int[SLOW_NUM_ELEMENTS];
	InitializeDatasets(SLOW_NUM_ELEMENTS, vec_slow_default, adt_slow_default, nat_slow_default);
	
	/* LARGE DATASET */
	const int FAST_NUM_ELEMENTS = 1'000'000;
	vector<int> vec_fast_default(FAST_NUM_ELEMENTS);
	Array<int> adt_fast_default(FAST_NUM_ELEMENTS);
	int* nat_fast_default = new int[FAST_NUM_ELEMENTS];
	InitializeDatasets(FAST_NUM_ELEMENTS, vec_fast_default, adt_fast_default, nat_fast_default);

	vector<int> vec = vec_slow_default;
	Array<int> adt = adt_slow_default;

	int* nat = new int[SLOW_NUM_ELEMENTS];
	for (int i = 0; i < SLOW_NUM_ELEMENTS; ++i)
		nat[i] = nat_slow_default[i];

	/* SORTING ALGORITHM FUNCTION CALLS START HERE */

	/*****************************BRUTE FORCE BUBBLE SORT*****************************/

	/* VECTOR BFB */
	auto start = std::chrono::steady_clock::now();
	vec_sort::bruteForceBubbleSort(vec);
	auto end = std::chrono::steady_clock::now();
	std::chrono::duration<double, std::milli> duration = end - start;
	TotalSortingTime(duration);

	/* ADT BFB */
	start = std::chrono::steady_clock::now();
	adt_sort::bruteForceBubbleSort(adt);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* NAT BFB */
	start = std::chrono::steady_clock::now();
	nat_sort::bruteForceBubbleSort(nat, SLOW_NUM_ELEMENTS);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);
	delete[] nat;

	cout << "Brute Force Bubble Sort Complete\n";
	/*****************************FLAGGED BUBBLE SORT*****************************/

	vec = vec_slow_default;
	adt = adt_slow_default;
	nat = new int[SLOW_NUM_ELEMENTS];
	for (int i = 0; i < SLOW_NUM_ELEMENTS; ++i)
		nat[i] = nat_slow_default[i];

	/* VECTOR FB */
	start = std::chrono::steady_clock::now();
	vec_sort::flaggedBubbleSort(vec);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* ADT FB */
	start = std::chrono::steady_clock::now();
	adt_sort::flaggedBubbleSort(adt);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* NAT FB */
	start = std::chrono::steady_clock::now();
	nat_sort::flaggedBubbleSort(nat, SLOW_NUM_ELEMENTS);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);
	delete[] nat;

	cout << "Flagged Bubble Sort Complete\n";

	/*****************************SELECTION SORT*****************************/
	vec = vec_slow_default;
	adt = adt_slow_default;
	nat = new int[SLOW_NUM_ELEMENTS];
	for (int i = 0; i < SLOW_NUM_ELEMENTS; ++i)
		nat[i] = nat_slow_default[i];

	/* VECTOR */
	start = std::chrono::steady_clock::now();
	vec_sort::selectionSort(vec);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* ADT */
	start = std::chrono::steady_clock::now();
	adt_sort::selectionSort(adt);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* NAT */
	start = std::chrono::steady_clock::now();
	nat_sort::selectionSort(nat, SLOW_NUM_ELEMENTS);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);
	delete[] nat;

	cout << "Selection Sort Complete\n";

	/*****************************INSERTION SORT*****************************/
	vec = vec_slow_default;
	adt = adt_slow_default;
	nat = new int[SLOW_NUM_ELEMENTS];
	for (int i = 0; i < SLOW_NUM_ELEMENTS; ++i)
		nat[i] = nat_slow_default[i];

	/* VECTOR */
	start = std::chrono::steady_clock::now();
	vec_sort::insertionSort(vec);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* ADT */
	start = std::chrono::steady_clock::now();
	adt_sort::insertionSort(adt);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* NAT */
	start = std::chrono::steady_clock::now();
	nat_sort::insertionSort(nat, SLOW_NUM_ELEMENTS);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);
	delete[] nat;

	cout << "Insertion Sort Complete\n";

	/*****************************SHELL SORT*****************************/
	vec = vec_fast_default;
	adt = adt_fast_default;
	nat = new int[FAST_NUM_ELEMENTS];
	for (int i = 0; i < FAST_NUM_ELEMENTS; ++i)
		nat[i] = nat_fast_default[i];

	/* VECTOR */
	start = std::chrono::steady_clock::now();
	vec_sort::shellSort(vec);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* ADT */
	start = std::chrono::steady_clock::now();
	adt_sort::shellSort(adt);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* NAT */
	start = std::chrono::steady_clock::now();
	nat_sort::shellSort(nat, FAST_NUM_ELEMENTS);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);
	delete[] nat;

	cout << "Shell Sort Complete\n";

	/*****************************HEAP SORT*****************************/
	vec = vec_fast_default;
	adt = adt_fast_default;
	nat = new int[FAST_NUM_ELEMENTS];
	for (int i = 0; i < FAST_NUM_ELEMENTS; ++i)
		nat[i] = nat_fast_default[i];

	/* VECTOR */
	start = std::chrono::steady_clock::now();
	vec_sort::heapSort(vec);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* ADT */
	start = std::chrono::steady_clock::now();
	adt_sort::heapSort(adt);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* NAT */
	start = std::chrono::steady_clock::now();
	nat_sort::heapSort(nat, FAST_NUM_ELEMENTS);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);
	delete[] nat;

	cout << "Heap Sort Complete\n";

	/*****************************MERGE SORT*****************************/
	vec = vec_fast_default;
	adt = adt_fast_default;
	nat = new int[FAST_NUM_ELEMENTS];
	for (int i = 0; i < FAST_NUM_ELEMENTS; ++i)
		nat[i] = nat_fast_default[i];

	/* VECTOR */
	start = std::chrono::steady_clock::now();
	vec_sort::mergeSort(vec);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* ADT */
	start = std::chrono::steady_clock::now();
	adt_sort::mergeSort(adt);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* NAT */
	start = std::chrono::steady_clock::now();
	nat_sort::mergeSort(nat, FAST_NUM_ELEMENTS);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);
	delete[] nat;

	cout << "Merge Sort Complete\n";

	/*****************************QUICK SORT*****************************/
	vec = vec_fast_default;
	adt = adt_fast_default;
	nat = new int[FAST_NUM_ELEMENTS];
	for (int i = 0; i < FAST_NUM_ELEMENTS; ++i)
		nat[i] = nat_fast_default[i];

	/* VECTOR */
	start = std::chrono::steady_clock::now();
	vec_sort::quickSort(vec);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* ADT */
	start = std::chrono::steady_clock::now();
	adt_sort::quickSort(adt);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);

	/* NAT */
	start = std::chrono::steady_clock::now();
	nat_sort::quickSort(nat, FAST_NUM_ELEMENTS);
	end = std::chrono::steady_clock::now();
	duration = end - start;
	TotalSortingTime(duration);
	delete[] nat;

	cout << "Quick Sort Complete\n";

	/* SORTING ALGORITHM FUNCTION CALLS END HERE */

	delete[] nat_slow_default;
	delete[] nat_fast_default;
	return 0;
}

void InitializeDatasets(const int& num_elements, vector<int>& vec, Array<int>& adt, int*& nat)
{
	srand(time(NULL));

	for (int i = 0; i < num_elements; ++i)
	{
		int randomNum = rand();
		vec[i] = randomNum;
		adt[i] = randomNum;
		nat[i] = randomNum;
	}
}

void TotalSortingTime(std::chrono::duration<double, std::milli> duration)
{
	ofstream fout("Holland-James_Sort_Comparison.txt", std::ios::app);
	if (fout.is_open())
	{
		fout << "\nTotal Time Elapsed: " << duration.count() << " ms\n";
		fout << "<===========================================================>\n\n";
		fout.close();
	}
	else
	{
		throw std::runtime_error("file not created/found.");
	}
}