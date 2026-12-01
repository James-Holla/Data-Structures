/**********************************************************************************
* Author:			James Holland
* Filename:			Driver.cpp
* Date Created:		3/8/26
**********************************************************************************/
#ifndef VEC_SORT_H
#define VEC_SORT_H
#include <iostream>
using std::string;
#include <fstream>
using std::ofstream;
#include <vector>
using std::vector;

namespace vec_sort
{
	vector<int>& bruteForceBubbleSort(vector<int>& arr);
	vector<int>& flaggedBubbleSort(vector<int>& arr);
	vector<int>& selectionSort(vector<int>& arr);
	vector<int>& insertionSort(vector<int>& arr);
	vector<int>& shellSort(vector<int>& arr);
	vector<int>& heapSort(vector<int>& arr);
	void MoveDown(vector<int>& arr, int first, int last);
	vector<int>& mergeSort(vector<int>& arr);
	void mergeSort(vector<int>& arr, vector<int>& temp, int left_index, int right_index);
	void merge(vector<int>& arr, vector<int>& temp, int left, int right, int right_end);
	vector<int>& quickSort(vector<int>& arr);
	void quickSort(vector<int>& arr, int first, int last);
	void SortSignatureToFile(string& cur_sort);
	void WriteToFile(vector<int>& sorted_arr);
}

#endif
