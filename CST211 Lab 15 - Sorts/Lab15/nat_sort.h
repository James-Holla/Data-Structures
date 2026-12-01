/**********************************************************************************
* Author:			James Holland
* Filename:			Driver.cpp
* Date Created:		3/8/26
**********************************************************************************/
#ifndef NAT_SORT_H
#define NAT_SORT_H
#include <iostream>
using std::string;
#include <fstream>
using std::ofstream;

namespace nat_sort
{
	void bruteForceBubbleSort(int*& arr, const int& num_elements);
	void flaggedBubbleSort(int*& arr, const int& num_elements);
	void selectionSort(int*& arr, const int& num_elements);
	void insertionSort(int*& arr, const int& num_elements);
	void shellSort(int*& arr, const int& num_elements);
	void heapSort(int*& arr, const int& num_elements);
	void MoveDown(int*& arr, int first, int last);
	void mergeSort(int*& arr, const int& num_elements);
	void mergeSort(int*& arr, int*& temp, int left_index, int right_index);
	void merge(int*& arr, int*& temp, int left, int right, int right_end);
	void quickSort(int*& arr, const int& num_elements);
	void quickSort(int*& arr, int first, int last);


	void SortSignatureToFile(string& cur_sort);
	void WriteToFile(int*& sorted_arr, const int& numElements);
}

#endif