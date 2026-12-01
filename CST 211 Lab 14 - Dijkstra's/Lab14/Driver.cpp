/*************************************************************
* Author: James Holland
* Filename: Driver.cpp
* Date Created: 3/1/26
**************************************************************/
/*************************************************************
*
* Lab/Assignment: Lab 14 – Dijkstra's
*
* Overview:
* This program is used to show the awesome algorithm called 
* "Dijkstra's Shortest Path Algorithm". It uses Lab 13's Graph lab
* to insert the Southern Oregon map and find the fastest route to 
* other cities
*
* Input:
* The input consists of a file, "Dijkstra Data.txt" and the file is ordered in the form
* (Start Node, End Node, Path, Mileage)
*
* Output:
* The output will consist of questions to the consumer and a variety of responses may occur. 
* When correct, it will output your route, time, and mileage.
* 
*
************************************************************/
#define _CRT_SECURE_NO_WARNINGS
#include "Graph.h"
#include <vector>
using std::vector;
#include <fstream>
#include <string>
using std::string;
using std::ifstream;
using std::cout;
using std::endl;
using std::getline;
using std::cin;

void Display(string str) 
{
	cout << "[ " << str << " ]" << endl;
}

// Dijkstra's Shortest Path Algorithm
void DisplayNodes(Graph<string, string>& map);
void fastestPath(Graph<string, string>& map, string src, string dest); 
void InitializeData(Graph<string, string>& map);
string toLower(const string& s);

int main()
{
	Graph<string, string> map;
	string src = "";
	string dest = "";
	bool loop = true;

	while (loop)
	{
		InitializeData(map);
		cout << "[---------------{ WELCOME TO THE FASTEST PATH GENERATOR }---------------]\n";
		cout << "[                         LIST OF LOCATIONS - 'L'                       ]\n";
		cout << "[                         EXIT PROGRAM      - 'X'                       ]\n";
		cout << "[---------------<=======================================>---------------]\n";
		cout << "[ Where are you starting?: ";
		getline(cin, src);
		src = toLower(src);
		if (_stricmp(src.c_str(), "L") == 0)
			DisplayNodes(map);
		else if (_stricmp(src.c_str(), "X") == 0)
			loop = false;
		else if (!map.containsVertex(src))
		{
			cout << "Passed in location doesn't exist in this map.\n";
			system("pause");
			system("cls");
		}
		else
		{
			cout << "[ Where are you headed?: ";
			getline(cin, dest);
			dest = toLower(dest);
			if (!map.containsVertex(dest))
			{
				cout << "Passed in location doesn't exist in this map.\n";
				system("pause");
				system("cls");
			}
			else
			{
				try
				{
					fastestPath(map, src, dest);
				}
				catch (std::exception ex)
				{
					cout << "ERROR: " << ex.what();
				}
			}
		}
	}
	system("cls");
	cout << "Goodbye!" << endl;
	return 0;
}

void DisplayNodes(Graph<string, string>& map)
{
	cout << "[---------------<==========[LIST OF LOCATIONS]==========>---------------]\n";
	map.BreadthFirst(Display);
	cout << "[---------------<==========[LIST OF LOCATIONS]==========>---------------]\n";
}

void fastestPath(Graph<string, string>& map, string src, string dest)
{
	const int GRAPH_SIZE = map.Size();

	vector<int> weight(GRAPH_SIZE, -1); // instantiate all indices to -1
	vector<int> predecessor(GRAPH_SIZE, -1); 
	vector<bool> processed(GRAPH_SIZE, false);
	vector<double> time(GRAPH_SIZE, -1); // time it takes to get from src to dest

	int srcIndex = map.getVertexIndex(src);
	int destIndex = map.getVertexIndex(dest);
	int cur = srcIndex;
	int next = -1;

	weight[srcIndex] = 0; // start location's weight is always zero && predecessor stays at -1
	time[srcIndex] = 0;

	do
	{
		const auto& edges = map[cur].getEdges();
		for (const auto& v : edges)
		{
			int edgeIndex = map.getVertexIndex(v.getDestination()->getData());

			double speed = 0.0;
			if (v.getData().find("I-") != string::npos)
				speed = 65;
			else
				speed = 55;

			double travelTime = (double)v.getWeight() / speed;

			if (!processed[edgeIndex] &&
				(time[edgeIndex] == -1 || time[cur] + travelTime < time[edgeIndex]))
			{
				weight[edgeIndex] = weight[cur] + v.getWeight();
				time[edgeIndex] = time[cur] + travelTime;
				predecessor[edgeIndex] = cur;
			}
		}
		processed[cur] = true;

		double min = DBL_MAX; // needed a wild value for initialization
		next = -1;

		for (int i = 0; i < GRAPH_SIZE; ++i)
		{
			if (!processed[i]
				&& time[i] != -1
				&& time[i] < min)
			{
				min = time[i];
				next = i;
			}
		}
		cur = next;

	} while (next != -1);

	// DISPLAY PORTION
	if (src == dest)
		cout << "You're already there, goober!" << endl;
	else
	{
		stack<Vertex<string, string>> route;
		int pathIndex = destIndex;
		while (pathIndex != -1)
		{
			route.push(map[pathIndex]);
			pathIndex = predecessor[pathIndex];
		}

		cout << "To get from " << src << " to " << dest << ", you should follow this route below:\n";
		while (!route.empty())
		{
			cout << route.top().getData() << ',' << endl;
			route.pop();
		}
		double minimizer = time[destIndex];
		int hours = minimizer;
		int minutes = (int)((time[destIndex] - hours) * 60);
		cout << "You are finally there!" << endl;
		cout << "Total Miles Traveled: " << weight[destIndex] << " mi" << endl;
		cout << "Total Allotted Time: " << hours << " hrs and " << minutes << " mins" << endl;
	}
	system("pause");
	system("cls");
}

void InitializeData(Graph<string, string>& map)
{
	// { start node, end node, path, mileage }
	// 1st go-round, just look at 1st string and 2nd string
	// 2nd go-round, create edges using all 4 values

	// DIJKSTRA DATA . TXT FIRST GO AROUND
	ifstream fin("Dijkstra Data.txt");

	if (fin.is_open())
	{
		string buffer = "";
		while (!fin.eof())
		{
			getline(fin, buffer); // buffer = entire .txt line string

			// create a char* and dynamically allocate/assign the .txt string
			char* temp = new char[buffer.size() + 1];
			strcpy_s(temp, buffer.size() + 1, buffer.c_str());
			temp[buffer.size()] = '\0';

			// tokenize values, creating Vertices on the first line and second line
			string start = toLower(strtok(temp, ","));
			string dest = toLower(strtok(NULL, ","));
			string garbo = strtok(NULL, ",");
			string garbo2 = strtok(NULL, ",");

			// Insert unknown vertices
			if (!map.containsVertex(start))
				map.InsertVertex(start);
			if (!map.containsVertex(dest))
				map.InsertVertex(dest);

			delete[] temp;
		}
		fin.close();
	}
	else
	{
		throw std::runtime_error("couldn't open data.txt, check sln file location and ensure txt file is there.");
	}

	// DIJKSTRA DATA . TXT SECOND GO AROUND
	ifstream fin2("Dijkstra Data.txt");

	if (fin2.is_open())
	{
		string buffer = "";
		while (!fin2.eof())
		{
			getline(fin2, buffer); // buffer = entire .txt line string

			// create a char* and dynamically allocate/assign the .txt string
			char* temp = new char[buffer.size() + 1];
			strcpy_s(temp, buffer.size() + 1, buffer.c_str());
			temp[buffer.size()] = '\0';

			// tokenize values, creating edges based on all 4 strings
			string start = toLower(strtok(temp, ","));
			string dest = toLower(strtok(NULL, ","));
			string edge = strtok(NULL, ",");
			string milesStr = strtok(NULL, ",");
			int miles = atoi(milesStr.c_str()); // string->const char*->int
			
			// Insert unknown edges
			if (!map.containsEdge(start, dest, edge, miles))
				map.InsertEdge(start, dest, edge, miles);
				
			delete[] temp;
		}
		fin2.close();
	}
	else
	{
		throw std::runtime_error("couldn't open data.txt, check sln file location and ensure txt file is there.");
	}
}

string toLower(const string& s)
{
	string out = s;
	for (char& c : out)
		c = tolower(c);
	return out;
}
