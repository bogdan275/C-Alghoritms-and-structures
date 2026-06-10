#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;

// Функція для BFS обходу графа
// відвідуємо вершини шар за шаром
void bfs(int start, const vector<vector<int>>& graph) {
    unordered_set<int> visited;
    queue<int> q;
    visited.insert(start);
    q.push(start);
    while (!q.empty()) {
        int vertex = q.front();
        q.pop();
        cout << vertex << " ";
        for (int neighbor : graph[vertex]) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }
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

    cout << "BFS обхід від вершини 0: ";
    bfs(0, graph);
    cout << endl;

    cout << "BFS обхід від вершини 2: ";
    bfs(2, graph);
    cout << endl;

    return 0;
}