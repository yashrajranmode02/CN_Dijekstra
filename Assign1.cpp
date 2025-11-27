#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

struct Node {
    int vertex, weight;
    Node(int v, int w) : vertex(v), weight(w) {}
};

struct Compare {
    bool operator()(const Node &a, const Node &b) {
        return a.weight > b.weight;
    }
};

void dijkstra(vector<vector<Node>> &graph, int source, int V) {
    vector<int> dist(V, INT_MAX);
    dist[source] = 0;

    priority_queue<Node, vector<Node>, Compare> pq;
    pq.push(Node(source, 0));

    while (!pq.empty()) {
        Node curr = pq.top();
        pq.pop();
        int u = curr.vertex;

        for (Node neighbor : graph[u]) {
            int v = neighbor.vertex;
            int weight = neighbor.weight;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push(Node(v, dist[v]));
            }
        }
    }

    cout << "\nShortest distances from node " << char('a' + source) << ":\n";
    for (int i = 0; i < V; ++i) {
        cout << "Distance to " << char('a' + i) << " = ";
        if (dist[i] == INT_MAX)
            cout << "INF\n";
        else
            cout << dist[i] << "\n";
    }
}

int main() {
    int V, E;
    cout << "Enter number of nodes (e.g., 7): ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    vector<vector<Node>> graph(V);

    cout << "Enter each edge in format: from to weight (e.g., a c 3):\n";
    for (int i = 0; i < E; ++i) {
        char fromChar, toChar;
        int weight;
        cin >> fromChar >> toChar >> weight;
        int u = fromChar - 'a';
        int v = toChar - 'a';

        graph[u].push_back(Node(v, weight));
        graph[v].push_back(Node(u, weight)); 
    }

    char sourceChar;
    cout << "Enter source node (e.g., a): ";
    cin >> sourceChar;
    int source = sourceChar - 'a';

    dijkstra(graph, source, V);

    return 0;
}
