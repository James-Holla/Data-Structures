/*************************************************************
* Author: James Holland
* Filename: Driver.cpp
* Date Created: 2/23/26
**************************************************************/
/*************************************************************
*
* Lab/Assignment: Lab 13 – Graph
*
* Overview:
* This program delves into a Graph (a list of vertices that holds a list of edges).
* Essentially, the Graph object is a map of 'things' that may or may not connect to each other
*
* Input:
* The input consists of a multitude of stress-tests & edge-cases
* to ensure the graph is functional and does what it is supposed to.
*
* Output:
* The output of this program is 48 tests saying either:
* passed || ***failed***
* with the test functions name prepended to the pass/fail text
*
************************************************************/

#define _CRTDBG_MAP_ALLOC
#include "Graph.h"
using std::string;
using std::endl;
using std::cout;
using std::cin;
#include <crtdbg.h>

void Display(int data) 
{
	cout << data << ' ';
}

void Display(string data) 
{
	cout << data << ' ';
}

typedef bool(*FunctionPointer)();

// Primitive
bool p_Graph_Default_Ctor();
bool p_Graph_Copy_Ctor();
bool p_Graph_Move_Ctor();
bool p_Graph_Op_Equals();
bool p_Graph_Move_Op_Equals();
bool p_Vertex_Default_Ctor();
bool p_Vertex_Copy_Ctor();
bool p_Vertex_Move_Ctor();
bool p_Vertex_Op_Equals();
bool p_Vertex_Move_Op_Equals();
bool p_is_Empty_False();
bool p_is_Empty_True();
bool p_Get_Vertices();
bool p_Contains_Vertex();
bool p_Contains_Edge();
bool p_Insert_Vertex();
bool p_Delete_Vertex();
bool p_Delete_Nothing_Vertex();
bool p_Edge_Insert_Error();
bool p_Edge_Insert();
bool p_Edge_Delete_Error();
bool p_Edge_Delete();
bool p_Purge();
bool p_Breadth_First();
bool p_Depth_First();

// Complex
bool c_Graph_Default_Ctor();
bool c_Graph_Copy_Ctor();
bool c_Graph_Move_Ctor();
bool c_Graph_Op_Equals();
bool c_Graph_Move_Op_Equals();
bool c_Vertex_Default_Ctor();
bool c_Vertex_Copy_Ctor();
bool c_Vertex_Move_Ctor();
bool c_Vertex_Op_Equals();
bool c_Vertex_Move_Op_Equals();
bool c_is_Empty_False();
bool c_is_Empty_True();
bool c_Get_Vertices();
bool c_Contains_Vertex();
bool c_Contains_Edge();
bool c_Insert_Vertex();
bool c_Delete_Vertex();
bool c_Delete_Nothing_Vertex();
bool c_Edge_Insert_Error();
bool c_Edge_Insert();
bool c_Edge_Delete_Error();
bool c_Edge_Delete();
bool c_Purge();
bool c_Breadth_First();
bool c_Depth_First();

FunctionPointer test_functions[] =
{
	p_Graph_Default_Ctor,
	p_Graph_Copy_Ctor,
	p_Graph_Move_Ctor,
	p_Graph_Op_Equals,
	p_Graph_Move_Op_Equals,
	p_Vertex_Default_Ctor,
	p_Vertex_Copy_Ctor,
	p_Vertex_Move_Ctor,
	p_Vertex_Op_Equals,
	p_Vertex_Move_Op_Equals,
	p_is_Empty_False,
	p_is_Empty_True,
	p_Get_Vertices,
	p_Contains_Vertex,
	p_Contains_Edge,
	p_Insert_Vertex,
	p_Delete_Vertex,
	p_Delete_Nothing_Vertex,
	p_Edge_Insert_Error,
	p_Edge_Insert,
	p_Edge_Delete_Error,
	p_Edge_Delete,
	p_Purge,
	p_Breadth_First,
	p_Depth_First,

	c_Graph_Default_Ctor,
	c_Graph_Copy_Ctor,
	c_Graph_Move_Ctor,
	c_Graph_Op_Equals,
	c_Graph_Move_Op_Equals,
	c_Vertex_Default_Ctor,
	c_Vertex_Copy_Ctor,
	c_Vertex_Move_Ctor,
	c_Vertex_Op_Equals,
	c_Vertex_Move_Op_Equals,
	c_is_Empty_False,
	c_is_Empty_True,
	c_Get_Vertices,
	c_Contains_Vertex,
	c_Contains_Edge,
	c_Insert_Vertex,
	c_Delete_Vertex,
	c_Delete_Nothing_Vertex,
	c_Edge_Insert_Error,
	c_Edge_Insert,
	c_Edge_Delete_Error,
	c_Edge_Delete,
	c_Purge,
	c_Breadth_First,
	c_Depth_First
};

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	// memory leak to test with
	// int* leak = new int;

	for (FunctionPointer func : test_functions)
	{
		if (func())
		{
			cout << "Passed\n";
		}
		else
		{
			cout << "**** Failed ****\n";
		}
	}

	cout << "\nPress Any Key to Exit";
	cin.get();

	return 0;
}

/************************************************--{ PRIMITIVE FUNCTION TESTS }--********************************************************************************************/

bool p_Graph_Default_Ctor()
{
	cout << "************************************** PRIMITIVE (int, std::string) **************************************\n";
	cout << "p_Graph_Default_Ctor ";

	bool passed = true;
	try
	{
		Graph<int, string> graph;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Graph_Copy_Ctor()
{
	cout << "p_Graph_Copy_Ctor ";

	bool passed = true;
	Graph<int, string> graph;
	try
	{
		Graph<int, string> copy = graph;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Graph_Move_Ctor()
{
	cout << "p_Graph_Move_Ctor ";

	bool passed = true;
	Graph<int, string> graph;
	try
	{
		Graph<int, string> move = std::move(graph);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Graph_Op_Equals()
{
	cout << "p_Graph_Op_Equals ";

	bool passed = true;
	Graph<int, string> graph;
	Graph<int, string> copy;

	try
	{
		graph = copy;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Graph_Move_Op_Equals()
{
	cout << "p_Graph_Move_Op_Equals ";

	bool passed = true;
	Graph<int, string> graph;
	Graph<int, string> move;

	try
	{
		graph = std::move(move);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Vertex_Default_Ctor()
{
	cout << "p_Vertex_Default_Ctor ";

	bool passed = true;

	try
	{
		Vertex<int, string> vertex;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Vertex_Copy_Ctor()
{
	cout << "p_Vertex_Copy_Ctor ";
	bool passed = true;
	Vertex<int, string> vertex;
	try
	{
		Vertex<int, string> copy = vertex;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Vertex_Move_Ctor()
{
	cout << "p_Vertex_Move_Ctor ";
	bool passed = true;
	Vertex<int, string> vertex;

	try
	{
		Vertex<int, string> move = std::move(vertex);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Vertex_Op_Equals()
{
	cout << "p_Vertex_Op_Equals ";
	bool passed = true;
	Vertex<int, string> vertex;
	Vertex<int, string> copy;
	try
	{
		vertex = copy;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Vertex_Move_Op_Equals()
{
	cout << "p_Vertex_Move_Op_Equals ";
	bool passed = true;
	Vertex<int, string> vertex;
	Vertex<int, string> move;
	try
	{
		vertex = std::move(move);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_is_Empty_False()
{
	cout << "p_is_Empty_False ";
	bool passed = true;

	Graph<int, string> graph;
	graph.InsertVertex(6);

	if (graph.isEmpty())
		passed = false;

	return passed;
}

bool p_is_Empty_True()
{
	cout << "p_is_Empty_True ";
	bool passed = false;

	Graph<int, string> graph;

	if (graph.isEmpty())
		passed = true;

	return passed;
}

bool p_Get_Vertices()
{
	cout << "p_Get_Vertices ";
	bool passed = false;
	Graph<int, string> graph;
	graph.InsertVertex(1);
	graph.InsertVertex(2);
	graph.InsertVertex(3);
	graph.InsertVertex(4);
	graph.InsertVertex(5);
	graph.InsertVertex(6);
	graph.InsertVertex(7);
	graph.InsertVertex(8);
	graph.InsertVertex(9);
	graph.InsertVertex(10);
	list<Vertex<int, string>> vertices = graph.getVertices();
	if (vertices.size() == 10)
		passed = true;
	return passed;
}

bool p_Contains_Vertex()
{
	cout << "p_Contains_Vertex ";
	bool passed = false;
	Graph<int, string> graph;
	graph.InsertVertex(1);
	graph.InsertVertex(2);
	graph.InsertVertex(3);
	graph.InsertVertex(4);
	graph.InsertVertex(5);
	graph.InsertVertex(6);
	graph.InsertVertex(7);
	graph.InsertVertex(8);
	graph.InsertVertex(9);
	graph.InsertVertex(10);
	
	if (graph.containsVertex(5) && !graph.containsVertex(900))
		passed = true;

	return passed;
}

bool p_Contains_Edge()
{
	cout << "p_Contains_Edge ";
	bool passed = false;
	Graph<int, string> graph;
	graph.InsertVertex(1);
	graph.InsertVertex(2);
	graph.InsertVertex(3);
	graph.InsertVertex(4);
	graph.InsertVertex(5);

	graph.InsertEdge(1, 5, "test", 9);
	
	if (graph.containsEdge(1, 5, "test", 9) && !graph.containsEdge(999, 998, "not there", 800))
		passed = true;

	return passed;
}

bool p_Insert_Vertex()
{
	cout << "p_Insert_Vertex ";
	bool passed = false;
	Graph<int, string> graph;

	try
	{
		graph.InsertVertex(1);
		if (!graph.isEmpty())
			passed = true;
	}

	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool p_Delete_Vertex()
{
	cout << "p_Delete_Vertex ";
	bool passed = false;
	Graph<int, string> graph;

	graph.InsertVertex(5);
	graph.DeleteVertex(5);

	if (graph.isEmpty())
		passed = true;

	return passed;
}

bool p_Delete_Nothing_Vertex()
{
	cout << "p_Delete_Nothing_Vertex ";
	bool passed = false;
	Graph<int, string> graph;

	try
	{
		graph.DeleteVertex(9);
	}

	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool p_Edge_Insert_Error()
{
	cout << "p_Edge_Insert_Error ";
	bool passed = false;

	Graph<int, string> graph;

	try
	{
		graph.InsertEdge(9, 9, "chud_edge", 90);
	}
	catch (std::invalid_argument ex)
	{
		passed = true;
	}


	return passed;
}

bool p_Edge_Insert()
{
	cout << "p_Edge_Insert ";
	bool passed = true;

	Graph<int, string> graph;
	graph.InsertVertex(9);
	graph.InsertVertex(7);

	try
	{
		graph.InsertEdge(7, 9, "edge1", 90);
	}
	catch (std::invalid_argument ex)
	{
		passed = false;
	}

	return passed;
}

bool p_Edge_Delete_Error()
{
	cout << "p_Edge_Delete_Error ";
	bool passed = false;

	Graph<int, string> graph;
	graph.InsertVertex(9);
	graph.InsertVertex(7);
	graph.InsertEdge(7, 9, "edge1", 90);
	try
	{
		graph.DeleteEdge(8, 9, "edge1");
	}
	catch (std::invalid_argument ex)
	{
		passed = true;
	}

	return passed;
}

bool p_Edge_Delete()
{
	cout << "p_Edge_Delete ";
	bool passed = true;

	Graph<int, string> graph;
	graph.InsertVertex(9);
	graph.InsertVertex(7);
	graph.InsertEdge(7, 9, "edge1", 90);
	try
	{
		graph.DeleteEdge(7, 9, "edge1");
	}
	catch (std::invalid_argument ex)
	{
		passed = false;
	}

	return passed;
}

bool p_Purge()
{
	cout << "p_Purge ";
	bool passed = false;
	Graph<int, string> graph;

	graph.InsertVertex(1);
	graph.InsertVertex(2);
	graph.InsertVertex(3);
	graph.InsertVertex(4);
	graph.InsertVertex(5);
	graph.InsertVertex(6);
	graph.InsertVertex(7);
	graph.InsertVertex(8);
	graph.InsertVertex(9);
	graph.InsertVertex(10);
	graph.Purge();

	if (graph.isEmpty())
		passed = true;

	return passed;
}

bool p_Breadth_First()
{
	cout << "p_Breadth_First ";
	bool passed = true;
	Graph<int, string> graph;

	graph.InsertVertex(1);
	graph.InsertVertex(2);
	graph.InsertVertex(3);
	graph.InsertVertex(4);
	graph.InsertVertex(5);
	graph.InsertVertex(6);
	graph.InsertVertex(7);
	graph.InsertVertex(8);
	graph.InsertVertex(9);
	graph.InsertVertex(10);

	graph.InsertEdge(1, 2, "E1", 4);
	graph.InsertEdge(1, 3, "E2", 7);
	graph.InsertEdge(1, 4, "E3", 3);
	graph.InsertEdge(2, 5, "E4", 6);
	graph.InsertEdge(2, 6, "E5", 2);
	graph.InsertEdge(3, 6, "E6", 5);
	graph.InsertEdge(6, 9, "E11", 3);
	graph.InsertEdge(7, 10, "E12", 6);
	graph.InsertEdge(8, 10, "E13", 2);
	graph.InsertEdge(9, 1, "E14", 5);
	graph.InsertEdge(10, 2, "E15", 4);

	graph.DepthFirst(Display);
	return passed;
}

bool p_Depth_First()
{
	cout << "p_Depth_First ";
	bool passed = true;
	Graph<int, string> graph;

	graph.InsertVertex(1);
	graph.InsertVertex(2);
	graph.InsertVertex(3);
	graph.InsertVertex(4);
	graph.InsertVertex(5);
	graph.InsertVertex(6);
	graph.InsertVertex(7);
	graph.InsertVertex(8);
	graph.InsertVertex(9);
	graph.InsertVertex(10);

	graph.InsertEdge(1, 2, "E1", 4);
	graph.InsertEdge(1, 3, "E2", 7);
	graph.InsertEdge(1, 4, "E3", 3);
	graph.InsertEdge(2, 5, "E4", 6);
	graph.InsertEdge(2, 6, "E5", 2);
	graph.InsertEdge(3, 6, "E6", 5);
	graph.InsertEdge(6, 9, "E11", 3);
	graph.InsertEdge(7, 10, "E12", 6);
	graph.InsertEdge(8, 10, "E13", 2);
	graph.InsertEdge(9, 1, "E14", 5);
	graph.InsertEdge(10, 2, "E15", 4);

	graph.DepthFirst(Display);

	return passed;
}

/************************************************--{ COMPLEX FUNCTION TESTS }--********************************************************************************************/

bool c_Graph_Default_Ctor()
{
	cout << "************************************** COMPLEX (std::string, std::string) **************************************\n";
	cout << "c_Graph_Default_Ctor ";

	bool passed = true;
	try
	{
		Graph<string, string> graph;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Graph_Copy_Ctor()
{
	cout << "c_Graph_Copy_Ctor ";

	bool passed = true;
	Graph<string, string> graph;
	try
	{
		Graph<string, string> copy = graph;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Graph_Move_Ctor()
{
	cout << "c_Graph_Move_Ctor ";

	bool passed = true;
	Graph<string, string> graph;
	try
	{
		Graph<string, string> move = std::move(graph);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Graph_Op_Equals()
{
	cout << "c_Graph_Op_Equals ";

	bool passed = true;
	Graph<string, string> graph;
	Graph<string, string> copy;

	try
	{
		graph = copy;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Graph_Move_Op_Equals()
{
	cout << "c_Graph_Move_Op_Equals ";

	bool passed = true;
	Graph<string, string> graph;
	Graph<string, string> move;

	try
	{
		graph = std::move(move);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Vertex_Default_Ctor()
{
	cout << "c_Vertex_Default_Ctor ";

	bool passed = true;

	try
	{
		Vertex<string, string> vertex;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Vertex_Copy_Ctor()
{
	cout << "c_Vertex_Copy_Ctor ";
	bool passed = true;
	Vertex<string, string> vertex;
	try
	{
		Vertex<string, string> copy = vertex;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Vertex_Move_Ctor()
{
	cout << "c_Vertex_Move_Ctor ";
	bool passed = true;
	Vertex<string, string> vertex;

	try
	{
		Vertex<string, string> move = std::move(vertex);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Vertex_Op_Equals()
{
	cout << "c_Vertex_Op_Equals ";
	bool passed = true;
	Vertex<string, string> vertex;
	Vertex<string, string> copy;
	try
	{
		vertex = copy;
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Vertex_Move_Op_Equals()
{
	cout << "c_Vertex_Move_Op_Equals ";
	bool passed = true;
	Vertex<string, string> vertex;
	Vertex<string, string> move;
	try
	{
		vertex = std::move(move);
	}
	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_is_Empty_False()
{
	cout << "c_is_Empty_False ";
	bool passed = true;

	Graph<string, string> graph;
	graph.InsertVertex("Orange");

	if (graph.isEmpty())
		passed = false;

	return passed;
}

bool c_is_Empty_True()
{
	cout << "c_is_Empty_True ";
	bool passed = false;

	Graph<string, string> graph;

	if (graph.isEmpty())
		passed = true;

	return passed;
}

bool c_Get_Vertices()
{
	cout << "c_Get_Vertices ";
	bool passed = false;
	Graph<string, string> graph;
	graph.InsertVertex("Medford");
	graph.InsertVertex("Klamath Falls");
	graph.InsertVertex("Newport");
	graph.InsertVertex("Toledo");
	graph.InsertVertex("Corvallis");
	graph.InsertVertex("Eugene");
	graph.InsertVertex("Pleasant Hill");
	graph.InsertVertex("Oakridge");
	graph.InsertVertex("Chemult");
	graph.InsertVertex("Chiloquin");
	list<Vertex<string, string>> vertices = graph.getVertices();
	if (vertices.size() == 10)
		passed = true;
	return passed;
}

bool c_Contains_Vertex()
{
	cout << "c_Contains_Vertex ";
	bool passed = false;
	Graph<string, string> graph;
	graph.InsertVertex("Medford");
	graph.InsertVertex("Klamath Falls");
	graph.InsertVertex("Newport");
	graph.InsertVertex("Toledo");
	graph.InsertVertex("Corvallis");
	graph.InsertVertex("Eugene");
	graph.InsertVertex("Pleasant Hill");
	graph.InsertVertex("Oakridge");
	graph.InsertVertex("Chemult");
	graph.InsertVertex("Chiloquin");

	if (graph.containsVertex("Chemult") && !graph.containsVertex("Springfield"))
		passed = true;

	return passed;
}

bool c_Contains_Edge()
{
	cout << "c_Contains_Edge ";
	bool passed = false;
	Graph<string, string> graph;
	graph.InsertVertex("Medford");
	graph.InsertVertex("Klamath Falls");
	graph.InsertVertex("Newport");

	graph.InsertEdge("Medford", "Klamath Falls", "test", 9);

	if (graph.containsEdge("Klamath Falls", "Medford", "test", 9) && !graph.containsEdge("Newport", "Klamath Falls", "not there", 800))
		passed = true;

	return passed;
}

bool c_Insert_Vertex()
{
	cout << "c_Insert_Vertex ";
	bool passed = false;
	Graph<string, string> graph;

	try
	{
		graph.InsertVertex("James");
		if (!graph.isEmpty())
			passed = true;
	}

	catch (...)
	{
		passed = false;
	}

	return passed;
}

bool c_Delete_Vertex()
{
	cout << "c_Delete_Vertex ";
	bool passed = false;
	Graph<string, string> graph;

	graph.InsertVertex("James");
	graph.DeleteVertex("James");

	if (graph.isEmpty())
		passed = true;

	return passed;
}

bool c_Delete_Nothing_Vertex()
{
	cout << "c_Delete_Nothing_Vertex ";
	bool passed = false;
	Graph<string, string> graph;

	try
	{
		graph.DeleteVertex("Chuds");
	}

	catch (...)
	{
		passed = true;
	}

	return passed;
}

bool c_Edge_Insert_Error()
{
	cout << "c_Edge_Insert_Error ";
	bool passed = false;

	Graph<string, string> graph;

	try
	{
		graph.InsertEdge("Source Chud", "Destination Chud", "chud_edge", 90);
	}
	catch (std::invalid_argument ex)
	{
		passed = true;
	}


	return passed;
}

bool c_Edge_Insert()
{
	cout << "c_Edge_Insert ";
	bool passed = true;

	Graph<string, string> graph;
	graph.InsertVertex("Destination Chud");
	graph.InsertVertex("Source Chud");

	try
	{
		graph.InsertEdge("Source Chud", "Destination Chud", "edge1", 90);
	}
	catch (std::invalid_argument ex)
	{
		passed = false;
	}

	return passed;
}

bool c_Edge_Delete_Error()
{
	cout << "c_Edge_Delete_Error ";
	bool passed = false;

	Graph<string, string> graph;
	graph.InsertVertex("Klamath Falls");
	graph.InsertVertex("Oakridge");
	graph.InsertEdge("Klamath Falls", "Oakridge", "HWY 97", 55);
	try
	{
		graph.DeleteEdge("Medford", "Klamath Falls", "I-5");
	}
	catch (std::invalid_argument ex)
	{
		passed = true;
	}

	return passed;
}

bool c_Edge_Delete()
{
	cout << "c_Edge_Delete ";
	bool passed = true;

	Graph<string, string> graph;
	graph.InsertVertex("Newport");
	graph.InsertVertex("Toledo");
	graph.InsertEdge("Newport", "Toledo", "HWY 20", 6);
	try
	{
		graph.DeleteEdge("Newport", "Toledo", "HWY 20");
	}
	catch (std::invalid_argument ex)
	{
		passed = false;
	}

	return passed;
}

bool c_Purge()
{
	cout << "c_Purge ";
	bool passed = false;
	Graph<string, string> graph;

	graph.InsertVertex("Medford");
	graph.InsertVertex("Klamath Falls");
	graph.InsertVertex("Newport");
	graph.InsertVertex("Toledo");
	graph.InsertVertex("Corvallis");
	graph.InsertVertex("Eugene");
	graph.InsertVertex("Pleasant Hill");
	graph.InsertVertex("Oakridge");
	graph.InsertVertex("Chemult");
	graph.InsertVertex("Chiloquin");
	graph.Purge();

	if (graph.isEmpty())
		passed = true;

	return passed;
}

bool c_Breadth_First()
{
	cout << "c_Breadth_First ";
	bool passed = true;
	Graph<string, string> graph;

	graph.InsertVertex("Medford");
	graph.InsertVertex("Klamath Falls");
	graph.InsertVertex("Newport");
	graph.InsertVertex("Toledo");
	graph.InsertVertex("Corvallis");
	graph.InsertVertex("Eugene");
	graph.InsertVertex("Pleasant Hill");
	graph.InsertVertex("Oakridge");
	graph.InsertVertex("Chemult");
	graph.InsertVertex("Chiloquin");

	graph.InsertEdge("Newport", "Toledo", "HWY 20", 6);
	graph.InsertEdge("Toledo", "Corvallis", "HWY 20", 45);
	graph.InsertEdge("Corvallis", "Eugene", "I-5", 80);
	graph.InsertEdge("Eugene", "Pleasant Hill", "HWY 97", 50);
	graph.InsertEdge("Pleasant Hill", "Oakridge", "HWY 97", 30);
	graph.InsertEdge("Oakridge", "Chemult", "HWY 97", 5);
	graph.InsertEdge("Chemult", "Chiloquin", "HWY 97", 3);
	graph.InsertEdge("Chiloquin", "Klamath Falls", "HWY 97", 6);
	graph.InsertEdge("Klamath Falls", "Medford", "some highway west", 40);
	graph.InsertEdge("Newport", "Pleasant Hill", "Shortcut", 23);
	graph.InsertEdge("Chiloquin", "Medford", "HWY Evil", 4);

	graph.DepthFirst(Display);
	return passed;
}

bool c_Depth_First()
{
	cout << "c_Depth_First ";
	bool passed = true;
	Graph<string, string> graph;

	graph.InsertVertex("Medford");
	graph.InsertVertex("Klamath Falls");
	graph.InsertVertex("Newport");
	graph.InsertVertex("Toledo");
	graph.InsertVertex("Corvallis");
	graph.InsertVertex("Eugene");
	graph.InsertVertex("Pleasant Hill");
	graph.InsertVertex("Oakridge");
	graph.InsertVertex("Chemult");
	graph.InsertVertex("Chiloquin");

	graph.InsertEdge("Newport", "Toledo", "HWY 20", 6);
	graph.InsertEdge("Toledo", "Corvallis", "HWY 20", 45);
	graph.InsertEdge("Corvallis", "Eugene", "I-5", 80);
	graph.InsertEdge("Eugene", "Pleasant Hill", "HWY 97", 50);
	graph.InsertEdge("Pleasant Hill", "Oakridge", "HWY 97", 30);
	graph.InsertEdge("Oakridge", "Chemult", "HWY 97", 5);
	graph.InsertEdge("Chemult", "Chiloquin", "HWY 97", 3);
	graph.InsertEdge("Chiloquin", "Klamath Falls", "HWY 97", 6);
	graph.InsertEdge("Klamath Falls", "Medford", "some highway west", 40);
	graph.InsertEdge("Newport", "Pleasant Hill", "Shortcut", 23);
	graph.InsertEdge("Chiloquin", "Medford", "HWY Evil", 4);

	graph.DepthFirst(Display);

	return passed;
}