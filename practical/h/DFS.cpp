#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

void parallelDFSUtil(vector<vector<int> >& graph, int node, vector<bool>& visited) {
    // Print the node AND the specific CPU Thread that is processing it
    #pragma omp critical
    cout << node << "(T" << omp_get_thread_num() << ") ";

    for (size_t i = 0; i < graph[node].size(); i++) {
        int neighbor = graph[node][i];
        
        // Safely check and update the visited array
        bool already_visited = false;
        #pragma omp critical
        {
            already_visited = visited[neighbor];
            if (!already_visited) {
                visited[neighbor] = true;
            }
        }

        if (!already_visited) {
            #pragma omp task shared(graph, visited)
            parallelDFSUtil(graph, neighbor, visited);
        }
    }
}

void parallelDFS(vector<vector<int> >& graph, int start) {
    int n = graph.size();
    vector<bool> visited(n, false);
    visited[start] = true;
    
    cout << "Parallel DFS Traversal (Node + Thread ID): \n";

    #pragma omp parallel
    {
        #pragma omp single
        {
            parallelDFSUtil(graph, start, visited);
        }
        // Wait for all parallel tasks to finish before moving on
        #pragma omp taskwait 
    }
    cout << endl;
}

int main() {
    // Manual setup for C++98
    vector<vector<int> > graph(5);
    graph[0].push_back(1); graph[0].push_back(2);
    graph[1].push_back(0); graph[1].push_back(3); graph[1].push_back(4);
    graph[2].push_back(0);
    graph[3].push_back(1);
    graph[4].push_back(1);

    parallelDFS(graph, 0);
    return 0;
}
