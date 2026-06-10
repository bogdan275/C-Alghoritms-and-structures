#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
using namespace std;

const int INF = numeric_limits<int>::max();

// Структура для представлення ребра
struct Edge {
    int to;
    int weight;

    Edge(int t, int w) {
		to = t;
		weight = w;
    }
};


struct Graph {
    vector<vector<Edge>> adj;
public:
    Graph(int n) {
		adj.resize(n);
    }

    const vector<Edge>& operator[](int v) const {
        return adj[v];
    }

    vector<Edge>& operator[](int v) {
        return adj[v];
	}

    int size() const {
        return adj.size();
    }
};



// Структура для пріоритетної черги (відстань, вершина)
struct State {
	int dist; 
	int vertex; 

    State(int d, int v) {
		dist = d;
		vertex = v;
    }

    bool operator>(const State& other) const {
        return dist > other.dist;
    }
};

// Функція для виконання алгоритму Дейкстри
vector<int> dijkstra(const Graph& graph, int start, vector<int>& parent) {

    int n = graph.size();
    vector<int> dist(n, INF);
    parent.resize(n, -1);
    dist[start] = 0;
    priority_queue<State, vector<State>, greater<State>> pq;

    pq.push(State(0, start));

    while (!pq.empty()) {

        State current = pq.top();
        pq.pop();

        int u = current.vertex;
        if (current.dist > dist[u]) {
            continue;
        }

        for (const Edge& edge : graph[u]) {
            int v = edge.to;
            int weight = edge.weight;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push(State(dist[v], v));
            }
        }
    }
	return dist;
}

// Функція для відновлення та виведення шляху
void printPath(int start, int end, const vector<int>& parent) {
    if (parent[end] == INF) {
        cout << "Недосяжна";
        return;
    }
    vector<int> path;
    for (int v = end; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());
    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i != path.size() - 1) {
            cout << " -> ";
        }
	}
}

// Функція для виведення результатів
void printResults(int start, const vector<int>& dist, const vector<int>& parent) {
    cout << "\nНайкоротші відстані від вершини " << start << ":\n";
    cout << "Вершина\tВідстань\tШлях\n";
    cout << "---------------------------------------\n";

    for (int i = 0; i < dist.size(); i++) {
        cout << i << "\t";
        if (dist[i] == INF) {
            cout << "INF\t\tНедосяжна";
        }
        else {
            cout << dist[i] << "\t\t";
            printPath(start, i, parent);
        }
        cout << endl;
    }
}

int main() {
    // Граф:
    //       1
    //    /  |  \
    //   4   2   3
    //  /    |    \
    // 0     |     4
    //  \    |    /
    //   7   1   5
    //    \  |  /
    //       2
    //       |
    //       2
    //       |
    //       3

    Graph graph1(5);
    graph1[0].push_back(Edge(1, 4));
    graph1[0].push_back(Edge(2, 7));
    graph1[1].push_back(Edge(0, 4));
    graph1[1].push_back(Edge(2, 2));
    graph1[1].push_back(Edge(3, 3));
    graph1[2].push_back(Edge(0, 7));
    graph1[2].push_back(Edge(1, 2));
    graph1[2].push_back(Edge(3, 2));
    graph1[2].push_back(Edge(4, 1));
    graph1[3].push_back(Edge(1, 3));
    graph1[3].push_back(Edge(2, 2));
    graph1[3].push_back(Edge(4, 5));
    graph1[4].push_back(Edge(2, 1));
    graph1[4].push_back(Edge(3, 5));

    cout << "=== Приклад 1: Зв'язний граф ===";
    vector<int> parent1;
    vector<int> dist1 = dijkstra(graph1, 0, parent1);
    printResults(0, dist1, parent1);

    // Приклад 2: Граф з недосяжними вершинами
    Graph graph2(6);
    graph2[0].push_back(Edge(1, 2));
    graph2[0].push_back(Edge(2, 4));
    graph2[1].push_back(Edge(0, 2));
    graph2[1].push_back(Edge(2, 1));
    graph2[2].push_back(Edge(0, 4));
    graph2[2].push_back(Edge(1, 1));
    // Вершини 3, 4, 5 відключені
    graph2[3].push_back(Edge(4, 2));
    graph2[4].push_back(Edge(3, 2));
    graph2[4].push_back(Edge(5, 3));
    graph2[5].push_back(Edge(4, 3));

    cout << "\n\n=== Приклад 2: Граф з відключеними компонентами ===";
    vector<int> parent2;
    vector<int> dist2 = dijkstra(graph2, 0, parent2);
    printResults(0, dist2, parent2);

    // Приклад 3: Простий ланцюг
    Graph graph3(4);
    graph3[0].push_back(Edge(1, 1));
    graph3[1].push_back(Edge(2, 2));
    graph3[2].push_back(Edge(3, 3));

    cout << "\n\n=== Приклад 3: Простий орієнтований ланцюг ===";
    vector<int> parent3;
    vector<int> dist3 = dijkstra(graph3, 0, parent3);
    printResults(0, dist3, parent3);

    return 0;
}