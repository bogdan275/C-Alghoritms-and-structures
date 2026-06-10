#include <iostream>
#include <vector>
#include <stack>
#include <unordered_set>
using namespace std;

// Рекурсивна версія DFS
// відвідуємо всіх сусідів та йдемо глибше в графі
void dfsRecursive(int vertex, const vector<vector<int>>& graph,
    unordered_set<int>& visited) {
    visited.insert(vertex);
    cout << vertex << " ";
    for (int neighbor : graph[vertex]) {
        if (visited.find(neighbor) == visited.end()) {
            dfsRecursive(neighbor, graph, visited);
        }
    }
}

// Обгортка для рекурсивного DFS
void dfs(int start, const vector<vector<int>>& graph) {
    unordered_set<int> visited;
    dfsRecursive(start, graph, visited);
}


int main() {
    // Приклад графа (список суміжності)
    // Граф:
    //     0 --- 1
    //     |     |
    //     2 --- 3 --- 4
    vector<vector<int>> graph = {
        {1, 2},    // вершина 0 з'єднана з 1 та 2
        {0, 3},    // вершина 1 з'єднана з 0 та 3
        {0, 3},    // вершина 2 з'єднана з 0 та 3
        {1, 2, 4}, // вершина 3 з'єднана з 1, 2 та 4
        {3}        // вершина 4 з'єднана з 3
    };

    cout << "DFS обхід (рекурсивний) від вершини 0: ";
    dfs(0, graph);
    cout << endl;


    cout << "DFS обхід (рекурсивний) від вершини 2: ";
    dfs(2, graph);
    cout << endl;

    return 0;
}


