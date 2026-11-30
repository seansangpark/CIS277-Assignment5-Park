#include "GraphSearch.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

void showIds(const string& label, const vector<Vertex>& ids)
{
    cout << label;

    if (ids.empty())
    {
        cout << "(empty)" << endl;
        return;
    }

    for (size_t i = 0; i < ids.size(); i++)
    {
        if (i > 0)
        {
            cout << " ";
        }

        cout << ids[i];
    }

    cout << endl;
}

void showGraph(const Graph& graph)
{
    if (graph.empty())
    {
        cout << "(empty)" << endl;
        return;
    }

    for (size_t id = 0; id < graph.size(); id++)
    {
        cout << id << ":";
        for (size_t i = 0; i < graph[id].size(); i++)
        {
            cout << " " << graph[id][i];
        }
        cout << endl;
    }
}

int main()
{
    vector<Edge> campusEdges = {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}};
    Graph campus = buildGraph(6, campusEdges);

    cout << "Original campus" << endl;
    showGraph(campus);
    if (campus != Graph{{1, 2}, {0, 3}, {0, 4}, {1, 4}, {2, 3, 5}, {4}})
    {
        cout << "Adjacency lists did not match." << endl;
        return 1;
    }

    cout << "Duplicate and reverse edges" << endl;
    Graph repeated = buildGraph(4, {{0, 1}, {1, 0}, {0, 1}, {2, 1}, {1, 2}});
    showGraph(repeated);
    if (repeated != Graph{{1}, {0, 2}, {1}, {}})
    {
        cout << "Duplicate edges did not match." << endl;
        return 1;
    }

    cout << "Empty graph" << endl;
    Graph empty = buildGraph(0, {});
    showGraph(empty);
    if (!empty.empty())
    {
        cout << "Empty graph did not match." << endl;
        return 1;
    }

    vector<Vertex> route = shortestPathBFS(campus, 0, 5);
    vector<Vertex> order = depthFirstOrder(campus, 0);
    cout << "Original campus, A to F" << endl;
    showIds("BFS: ", route);
    showIds("DFS: ", order);
    if (route != vector<Vertex>{0, 2, 4, 5} || order != vector<Vertex>{0, 1, 3, 4, 2, 5})
    {
        cout << "Original campus did not match." << endl;
        return 1;
    }

    Graph withoutCE = buildGraph(6, {{0, 1}, {0, 2}, {1, 3}, {3, 4}, {4, 5}});
    route = shortestPathBFS(withoutCE, 0, 5);
    order = depthFirstOrder(withoutCE, 0);
    cout << "C-E closed, A to F" << endl;
    showGraph(withoutCE);
    showIds("BFS: ", route);
    showIds("DFS: ", order);
    if (withoutCE != Graph{{1, 2}, {0, 3}, {0}, {1, 4}, {3, 5}, {4}}
        || route != vector<Vertex>{0, 1, 3, 4, 5}
        || order != vector<Vertex>{0, 1, 3, 4, 5, 2})
    {
        cout << "C-E closed did not match." << endl;
        return 1;
    }

    Graph withoutEF = buildGraph(6, {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}});
    route = shortestPathBFS(withoutEF, 0, 5);
    order = depthFirstOrder(withoutEF, 0);
    cout << "E-F closed, A to F" << endl;
    showIds("BFS: ", route);
    showIds("DFS: ", order);
    if (!route.empty() || order != vector<Vertex>{0, 1, 3, 4, 2})
    {
        cout << "E-F closed did not match." << endl;
        return 1;
    }

    route = shortestPathBFS(campus, 0, 0);
    order = depthFirstOrder(campus, 0);
    cout << "Original campus, A to A" << endl;
    showIds("BFS: ", route);
    showIds("DFS: ", order);
    if (route != vector<Vertex>{0} || order != vector<Vertex>{0, 1, 3, 4, 2, 5})
    {
        cout << "A to A did not match." << endl;
        return 1;
    }

    Graph withoutBD = buildGraph(6, {{0, 1}, {0, 2}, {2, 4}, {3, 4}, {4, 5}});
    route = shortestPathBFS(withoutBD, 0, 3);
    order = depthFirstOrder(withoutBD, 0);
    cout << "B-D removed, A to D" << endl;
    showGraph(withoutBD);
    showIds("BFS: ", route);
    showIds("DFS: ", order);
    if (withoutBD != Graph{{1, 2}, {0}, {0, 4}, {4}, {2, 3, 5}, {4}}
        || route != vector<Vertex>{0, 2, 4, 3}
        || order != vector<Vertex>{0, 1, 2, 4, 3, 5})
    {
        cout << "B-D removed did not match." << endl;
        return 1;
    }

    Graph campusBefore = campus;
    shortestPathBFS(campus, 0, 5);
    depthFirstOrder(campus, 0);
    if (campus != campusBefore)
    {
        cout << "A search changed the graph." << endl;
        return 1;
    }

    return 0;
}
