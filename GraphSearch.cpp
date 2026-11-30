#include "GraphSearch.h"
#include <algorithm>
#include <queue>

static std::vector<Vertex> rebuildRoute(const std::vector<Vertex>& parent,
                                        Vertex start, Vertex goal)
{
    std::vector<Vertex> route;

    for (Vertex current = goal; current != start; current = parent[current])
    {
        route.push_back(current);
    }

    route.push_back(start);
    std::reverse(route.begin(), route.end());
    return route;
}

static void visitDepthFirst(const Graph& graph, Vertex current,
                            std::vector<bool>& seen, std::vector<Vertex>& order)
{
    seen[current] = true;
    order.push_back(current);

    for (size_t i = 0; i < graph[current].size(); i++)
    {
        Vertex next = graph[current][i];
        if (!seen[next])
        {
            visitDepthFirst(graph, next, seen, order);
        }
    }
}

Graph buildGraph(size_t vertexCount, const std::vector<Edge>& edges)
{
    Graph graph(vertexCount);

    for (size_t i = 0; i < edges.size(); i++)
    {
        Vertex from = edges[i].first;
        Vertex to = edges[i].second;
        graph[from].push_back(to);
        graph[to].push_back(from);
    }

    for (size_t i = 0; i < graph.size(); i++)
    {
        std::sort(graph[i].begin(), graph[i].end());
        graph[i].erase(std::unique(graph[i].begin(), graph[i].end()), graph[i].end());
    }

    return graph;
}

std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal)
{
    std::queue<Vertex> pending;
    std::vector<bool> seen(graph.size(), false);
    std::vector<Vertex> parent(graph.size(), graph.size());
    parent[start] = start;

    seen[start] = true;
    pending.push(start);

    while (!pending.empty())
    {
        Vertex current = pending.front();
        pending.pop();

        if (current == goal)
        {
            return rebuildRoute(parent, start, goal);
        }

        for (size_t i = 0; i < graph[current].size(); i++)
        {
            Vertex next = graph[current][i];
            if (seen[next])
            {
                continue;
            }

            seen[next] = true;
            parent[next] = current;
            pending.push(next);
        }
    }

    return {};
}

std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start)
{
    std::vector<bool> seen(graph.size(), false);
    std::vector<Vertex> order;
    visitDepthFirst(graph, start, seen, order);
    return order;
}
