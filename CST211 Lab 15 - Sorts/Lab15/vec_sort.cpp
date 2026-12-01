/**********************************************************************************
* Author:			James Holland
* Filename:			Driver.cpp
* Date Created:		3/8/26
**********************************************************************************/
#include "vec_sort.h"
using std::string;

vector<int>& vec_sort::bruteForceBubbleSort(vector<int>& arr)
{
	string signature = "BRUTE FORCE BUBBLE SORT VECTOR STL";
	SortSignatureToFile(signature);

	for (int i = 0; i < arr.size(); ++i)
	{
		for (int j = 0; j < arr.size() - 1; ++j)
		{
			if (arr[i] < arr[j])
			{
				std::swap(arr[i], arr[j]);
			}
		}
	}

	WriteToFile(arr);
	return arr;
}

vector<int>& vec_sort::flaggedBubbleSort(vector<int>& arr)
{
	string signature = "FLAGGED BUBBLE SORT VECTOR STL";
	SortSignatureToFile(signature);

	bool sorted = false;

	for (int pass = 0; !sorted && pass < arr.size(); ++pass)
	{
		sorted = true;
		for (int i = 0; i < arr.size() - pass - 1; ++i)
		{
			if (arr[i] > arr[i + 1])
			{
				sorted = false;
				std::swap(arr[i], arr[i + 1]);
			}
		}
	}

	WriteToFile(arr);
	return arr;
}

vector<int>& vec_sort::selectionSort(vector<int>& arr)
{
	string signature = "SELECTION SORT VECTOR STL";
	SortSignatureToFile(signature);

	int j = 0;
	for (int i = 0; i < arr.size() - 1; ++i)
	{
		int max = i;

		for (j = i + 1; j < arr.size(); ++j)
		{
			if (arr[j] < arr[max])
				max = j;
		}
		std::swap(arr[i], arr[max]);
	}

	WriteToFile(arr);
	return arr;
}

vector<int>& vec_sort::insertionSort(vector<int>& arr)
{
	string signature = "INSERTION SORT VECTOR STL";
	SortSignatureToFile(signature);

	int j;
	for (int i = 1; i < arr.size(); ++i)
	{
		int temp = arr[i];

		for (j = i; j > 0 && temp < arr[j - 1]; --j)
			arr[j] = arr[j - 1];

		arr[j] = temp;
	}

	WriteToFile(arr);
	
	return arr;
}

vector<int>& vec_sort::shellSort(vector<int>& arr)
{
	string signature = "SHELL SORT VECTOR STL";
	SortSignatureToFile(signature);

	int gap = arr.size() / 2;

	while (gap > 0)
	{
		for (int i = gap; i < arr.size() - 1; ++i)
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

	WriteToFile(arr);
	return arr;
}

vector<int>& vec_sort::heapSort(vector<int>& arr)
{
	string signature = "HEAP SORT VECTOR STL";
	SortSignatureToFile(signature);
	int midpoint = arr.size() / 2 - 1;

	for (int i = arr.size() / 2 - 1; i >= 0; --i)
	{
		MoveDown(arr, i, arr.size() - 1);
	}

	for (int i = arr.size() - 1; i > 0; --i)
	{
		std::swap(arr[0], arr[i]);
		MoveDown(arr, 0, i - 1);
	}

	WriteToFile(arr);
	return arr;
}

void vec_sort::MoveDown(vector<int>& arr, int first, int last)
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

vector<int>& vec_sort::mergeSort(vector<int>& arr)
{
	string signature = "MERGE SORT VECTOR STL";
	SortSignatureToFile(signature);

	vector<int> temp(arr.size());

	mergeSort(arr, temp, 0, arr.size() - 1);
	WriteToFile(arr);
	return arr;
}

void vec_sort::mergeSort(vector<int>& arr, vector<int>& temp, int left_index, int right_index)
{
	if (left_index < right_index)
	{
		int mid = (left_index + right_index) / 2;

		mergeSort(arr, temp, left_index, mid);
		mergeSort(arr, temp, mid + 1, right_index);
		merge(arr, temp, left_index, mid + 1, right_index);
	}
}

void vec_sort::merge(vector<int>& arr, vector<int>& temp, int left, int right, int right_end)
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

vector<int>& vec_sort::quickSort(vector<int>& arr)
{
	string signature = "QUICK SORT VECTOR STL";
	SortSignatureToFile(signature);

	if (arr.size() >= 2)
	{
		int max = 0;
		for (int i = 1; i < arr.size(); ++i)
			if (arr[max] < arr[i])
				max = i;
		std::swap(arr[arr.size() - 1], arr[max]);
		quickSort(arr, 0, arr.size() - 2);
	}

	WriteToFile(arr);
	return arr;
}

void vec_sort::quickSort(vector<int>& arr, int first, int last)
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

void vec_sort::SortSignatureToFile(string& cur_sort)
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

void vec_sort::WriteToFile(vector<int>& sorted_arr)
{
	// std::ios::app forces output stream to append text rather than overwrite
	ofstream fout("Holland-James_Sort_Comparison.txt", std::ios::app);
	if (fout.is_open())
	{
		int thousand = 0;
		for (int i = 0; i < sorted_arr.size(); ++i)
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
