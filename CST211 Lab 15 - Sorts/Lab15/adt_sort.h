/**********************************************************************************
* Author:			James Holland
* Filename:			Driver.cpp
* Date Created:		3/8/26
**********************************************************************************/
#ifndef ADT_SORT_H
#define ADT_SORT_H

#include <iostream>
using std::string;
#include <fstream>
using std::ofstream;
#include "array.h"

namespace adt_sort
{
	void bruteForceBubbleSort(Array<int>& arr);
	void flaggedBubbleSort(Array<int>& arr);
	void selectionSort(Array<int>& arr);
	void insertionSort(Array<int>& arr);
	void shellSort(Array<int>& arr);
	void heapSort(Array<int>& arr);
	void MoveDown(Array<int>& arr, int first, int last);
	void mergeSort(Array<int>& arr);
	void mergeSort(Array<int>& arr, Array<int>& temp, int left_index, int right_index);
	void merge(Array<int>& arr, Array<int>& temp, int left, int right, int right_end);
	void quickSort(Array<int>& arr);
	void quickSort(Array<int>& arr, int first, int last);
	void SortSignatureToFile(string& cur_sort);
	void WriteToFile(Array<int>& sorted_arr);
}

#endif