#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

void parallelBFS(vector<vector<int>>& graph, int start) {
    int n = graph.size();
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "Parallel BFS Traversal (Node + Thread ID):\n";

    while (!q.empty()) {
        int size = q.size(); // Number of nodes at the current level

        #pragma omp parallel for
        for (int i = 0; i < size; i++) {
            int node;

            #pragma omp critical
            {
                node = q.front();
                q.pop();
                // THE MIC-DROP ADDITION
                cout << node << "(T" << omp_get_thread_num() << ") ";
            }

            for (int neighbor : graph[node]) {
                if (!visited[neighbor]) {
                    #pragma omp critical
                    {
                        if (!visited[neighbor]) { 
                            visited[neighbor] = true;
                            q.push(neighbor);
                        }
                    }
                }
            }
        }
    }
    cout << endl;
}

int main() {
    // Hardcoded Graph (0 connects to 1 and 2; 1 connects to 3 and 4)
    vector<vector<int>> graph = {{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
    parallelBFS(graph, 0);
    return 0;
}
