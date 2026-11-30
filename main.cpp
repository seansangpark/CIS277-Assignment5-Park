#include "GraphSearch.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

void showPath(const vector<Vertex>& route)
{
    if (route.empty())
    {
        cout << "empty path" << endl;
        return;
    }

    for (size_t i = 0; i < route.size(); i++)
    {
        if (i > 0)
        {
            cout << " -> ";
        }

        cout << (char)('A' + route[i]);
    }

    size_t walkways = route.size() - 1;
    cout << " (" << walkways;
    if (walkways == 1)
    {
        cout << " walkway)" << endl;
    }
    else
    {
        cout << " walkways)" << endl;
    }
}

void showOrder(const vector<Vertex>& order)
{
    for (size_t i = 0; i < order.size(); i++)
    {
        if (i > 0)
        {
            cout << ", ";
        }

        cout << (char)('A' + order[i]);
    }

    cout << endl;
}

void showCase(const string& label, const Graph& graph, Vertex start, Vertex goal)
{
    cout << label << endl;
    cout << "BFS: ";
    showPath(shortestPathBFS(graph, start, goal));
    cout << "DFS: ";
    showOrder(depthFirstOrder(graph, start));
    cout << endl;
}

int main()
{
    const Vertex A = 0;
    const Vertex F = 5;

    vector<Edge> campusEdges = {{A, 1}, {A, 2}, {1, 3}, {2, 4}, {3, 4}, {4, F}};
    vector<Edge> closedCE = {{A, 1}, {A, 2}, {1, 3}, {3, 4}, {4, F}};
    vector<Edge> closedEF = {{A, 1}, {A, 2}, {1, 3}, {2, 4}, {3, 4}};

    Graph campus = buildGraph(6, campusEdges);
    Graph withoutCE = buildGraph(6, closedCE);
    Graph withoutEF = buildGraph(6, closedEF);

    cout << "Campus Graph Search" << endl << endl;
    showCase("Original campus, A to F", campus, A, F);
    showCase("C-E closed, A to F", withoutCE, A, F);
    showCase("E-F closed, A to F", withoutEF, A, F);
    showCase("Original campus, A to A", campus, A, A);
    return 0;
}
