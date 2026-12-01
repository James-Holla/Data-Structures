/**********************************************************************************
* Author:			James Holland
* Filename:			Driver.cpp
* Date Created:		3/8/26
**********************************************************************************/
#include "nat_sort.h"
using std::cout;
using std::endl;

void nat_sort::bruteForceBubbleSort(int*& arr, const int& num_elements)
{
	string signature = "BRUTE FORCE BUBBLE SORT NATIVE ARRAY";
	SortSignatureToFile(signature);
		
	for (int i = 0; i < num_elements; ++i)
	{
		for (int j = 0; j < num_elements - 1; ++j)
			if (arr[i] < arr[j])
				std::swap(arr[i], arr[j]);
	}
	WriteToFile(arr, num_elements);
}

void nat_sort::flaggedBubbleSort(int*& arr, const int& num_elements)
{
	string signature = "FLAGGED BUBBLE SORT NATIVE ARRAY";
	SortSignatureToFile(signature);

	bool sorted = false;

	for (int pass = 0; !sorted && pass < num_elements; ++pass)
	{
		sorted = true;
		for (int i = 0; i < num_elements - pass - 1; ++i)
		{
			if (arr[i] > arr[i + 1])
			{
				sorted = false;
				std::swap(arr[i], arr[i + 1]);
			}
		}
	}

	WriteToFile(arr, num_elements);
}

void nat_sort::selectionSort(int*& arr, const int& num_elements)
{
	string signature = "SELECTION SORT NATIVE ARRAY";
	SortSignatureToFile(signature);

	int j = 0;
	for (int i = 0; i < num_elements - 1; ++i)
	{
		int max = i;

		for (j = i + 1; j < num_elements; ++j)
		{
			if (arr[j] < arr[max])
				max = j;
		}
		std::swap(arr[i], arr[max]);
	}

	WriteToFile(arr, num_elements);
}

void nat_sort::insertionSort(int*& arr, const int& num_elements)
{
	string signature = "INSERTION SORT NATIVE ARRAY";
	SortSignatureToFile(signature);

	int j;
	for (int i = 1; i < num_elements; ++i)
	{
		int temp = arr[i];

		for (j = i; j > 0 && temp < arr[j - 1]; --j)
			arr[j] = arr[j - 1];

		arr[j] = temp;
	}

	WriteToFile(arr, num_elements);
}

void nat_sort::shellSort(int*& arr, const int& num_elements)
{
	string signature = "SHELL SORT NATIVE ARRAY";
	SortSignatureToFile(signature);

	int gap = num_elements / 2;

	while (gap > 0)
	{
		for (int i = gap; i < num_elements - 1; ++i)
		{
			int temp = arr[i];
			int j = i;
			while (j >= gap && arr[j - gap] > temp)
			{
				arr[j] = arr[j - gap];
				j = j - gap;
			}
			arr[j] = temp;
		}
		gap = gap / 2;
	}

	WriteToFile(arr, num_elements);
}

void nat_sort::heapSort(int*& arr, const int& num_elements)
{
	string signature = "HEAP SORT NATIVE ARRAY";
	SortSignatureToFile(signature);

	int midpoint = num_elements / 2 - 1;

	for (int i = num_elements / 2 - 1; i >= 0; --i)
	{
		MoveDown(arr, i, num_elements - 1);
	}

	for (int i = num_elements - 1; i > 0; --i)
	{
		std::swap(arr[0], arr[i]);
		MoveDown(arr, 0, i - 1);
	}

	WriteToFile(arr, num_elements);
}

void nat_sort::MoveDown(int*& arr, int first, int last)
{
	int largest = first * 2 + 1;

	while (largest <= last)
	{
		if (largest < last && arr[largest] < arr[largest + 1])
		{
			largest++;
		}
		if (arr[first] < arr[largest])
		{
			std::swap(arr[first], arr[largest]);
			first = largest;
			largest = first * 2 + 1;
		}
		else
		{
			largest = last + 1;
		}
	}
}


void nat_sort::mergeSort(int*& arr, const int& num_elements)
{
	string signature = "MERGE SORT NATIVE ARRAY";
	SortSignatureToFile(signature);

	int* temp = new int[num_elements];

	mergeSort(arr, temp, 0, num_elements - 1);

	delete[] temp;

	WriteToFile(arr, num_elements);
}

void nat_sort::mergeSort(int*& arr, int*& temp, int left_index, int right_index)
{
	if (left_index < right_index)
	{
		int mid = (left_index + right_index) / 2;

		mergeSort(arr, temp, left_index, mid);
		mergeSort(arr, temp, mid + 1, right_index);
		merge(arr, temp, left_index, mid + 1, right_index);
	}
}

void nat_sort::merge(int*& arr, int*& temp, int left, int right, int right_end)
{
	int left_end = right - 1;
	int temp_pos = left;
	int num_elements = right_end - left + 1;

	while (left <= left_end && right <= right_end)
	{
		if (arr[left] <= arr[right])
		{
			temp[temp_pos] = arr[left];
			temp_pos++;
			left++;
		}
		else
		{
			temp[temp_pos] = arr[right];
			temp_pos++;
			right++;
		}
	}
	while (left <= left_end)
	{
		temp[temp_pos] = arr[left];
		temp_pos++;
		left++;
	}
	while (right <= right_end)
	{
		temp[temp_pos] = arr[right];
		temp_pos++;
		right++;
	}

	for (int i = 0; i < num_elements; ++i)
	{
		arr[right_end] = temp[right_end];
		right_end--;
	}
}

void nat_sort::quickSort(int*& arr, const int& num_elements)
{
	string signature = "QUICK SORT NATIVE ARRAY";
	SortSignatureToFile(signature);

	if (num_elements >= 2)
	{
		int max = 0;
		for (int i = 1; i < num_elements; ++i)
			if (arr[max] < arr[i])
				max = i;
		std::swap(arr[num_elements - 1], arr[max]);
		quickSort(arr, 0, num_elements - 2);
	}

	WriteToFile(arr, num_elements);
}

void nat_sort::quickSort(int*& arr, int first, int last)
{
	int small = first + 1;
	int large = last;
	int pivot = arr[first];
	while (small <= large)
	{
		while (arr[small] < pivot)
			small += 1;
		while (arr[large] > pivot)
			large -= 1;
		if (small < large)
			std::swap(arr[small++], arr[large--]);
		else
			small += 1;
	}
	std::swap(arr[large], arr[first]);
	if (first < large - 1)
		quickSort(arr, first, large - 1);
	if (last > large + 1)
		quickSort(arr, large + 1, last);
}

void nat_sort::SortSignatureToFile(string& cur_sort)
{
	// std::ios::app forces output stream to append text rather than overwrite
	ofstream fout("Holland-James_Sort_Comparison.txt", std::ios::app);
	if (fout.is_open())
	{
		fout << cur_sort << std::endl;
		fout << "<===========================================================>\nEvery Thousandth Sorted Number: ";
		fout.close();
	}
	else
	{
		throw std::runtime_error("file not created/found.");
	}
}

void nat_sort::WriteToFile(int*& sorted_arr, const int& numElements)
{
	// std::ios::app forces output stream to append text rather than overwrite
	ofstream fout("Holland-James_Sort_Comparison.txt", std::ios::app);
	if (fout.is_open())
	{
		int thousand = 0;
		for (int i = 0; i < numElements; ++i)
		{
			if (thousand == 1000)
			{
				fout << sorted_arr[i] << ' ';
				thousand = 0;
			}
			++thousand;
		}

		fout.close();
	}
	else
	{
		throw std::runtime_error("file not created/found.");
	}
}
