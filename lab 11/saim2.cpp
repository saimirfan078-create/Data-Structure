#include <iostream>
#include <queue>
using namespace std;

int graph[7][7] = {
    {0,1,1,0,0,0,0},
    {1,0,0,1,1,0,0},
    {1,0,0,0,0,1,1},
    {0,1,0,0,0,0,0},
    {0,1,0,0,0,0,0},
    {0,0,1,0,0,0,0},
    {0,0,1,0,0,0,0}
};

bool visited[7] = {false};

void BFS(int start)
{
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        cout << node + 1 << " ";

        for (int i = 0; i < 7; i++)
        {
            if (graph[node][i] == 1 && !visited[i])
            {
                visited[i] = true;
                q.push(i);
            }
        }
    }
}

int main()
{
    cout << "BFS Traversal: ";

    BFS(0);

    return 0;
}
