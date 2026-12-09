#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
#include <stack>
#include <list>

using namespace std;

class Graph 
{
private:
    int V; // Numar de noduri
    vector<list<pair<int, int>>> adjList; // Lista de adiacenta (nod, cost)

public:
    Graph(const string& filename) 
    {
        ifstream file(filename);
        int E;
        file >> V >> E;
        adjList.resize(V);

        for (int i = 0; i < E; ++i) 
        {
            int u, v, w;
            file >> u >> v >> w;
            adjList[u].push_back({ v, w });
            adjList[v].push_back({ u, w }); // Graf neorientat
        }
    }

    void printGraph() 
    {
        cout << "Lista de adiacenta:\n";
        for (int i = 0; i < V; ++i) 
        {
            cout << i << ": ";
            for (const auto& neighbor : adjList[i]) 
                cout << "(" << neighbor.first << ", " << neighbor.second << ") ";//fist - nodul; second - costul
            
            cout << "\n";
        }
    }

    bool isConnected() 
    {
        vector<bool> visited(V, false);
        stack<int> s;
        s.push(0);
        visited[0] = true;
        int visitedCount = 1;

        while (!s.empty()) 
        {
            int u = s.top();
            s.pop();

            for (const auto& neighbor : adjList[u]) 
            {
                int v = neighbor.first;
                if (!visited[v]) 
                {
                    visited[v] = true;
                    visitedCount++;
                    s.push(v);
                }
            }
        }
        return visitedCount == V;
    }

    vector<int> dijkstra(int src) 
    {
        vector<int> dist(V, INT_MAX);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        dist[src] = 0;
        pq.push({ 0, src });

        while (!pq.empty()) 
        {
            int u = pq.top().second;
            pq.pop();

            for (const auto& neighbor : adjList[u]) 
            {
                int v = neighbor.first;
                int weight = neighbor.second;

                if (dist[v] > dist[u] + weight) 
                {
                    dist[v] = dist[u] + weight;
                    pq.push({ dist[v], v });
                }
            }
        }
        return dist;
    }


    void shortestPath() {
        int start, end;
        cout << "Nod start: ";
        cin >> start;
        cout << "Nod final: ";
        cin >> end;

        // Validare
        if (start < 0 || start >= V || end < 0 || end >= V) {
            cout << "Nod invalid!\n";
            return;
        }

        vector<int> dist(V, INT_MAX);
        vector<int> parent(V, -1);
        vector<bool> visited(V, false);

        dist[start] = 0;

        for (int count = 0; count < V - 1; ++count) {
            // Gasim nodul cu distanta minima nevizitat
            int u = -1;
            for (int i = 0; i < V; ++i) {
                if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                    u = i;
                }
            }

            if (u == -1 || dist[u] == INT_MAX) break;

            visited[u] = true;

            // Actualizam distantele vecinilor
            for (const auto& neighbor : adjList[u]) {
                int v = neighbor.first;
                int w = neighbor.second;
                if (!visited[v] && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                }
            }
        }

        // Afisare rezultate
        if (dist[end] == INT_MAX) {
            cout << "Nu exista drum!\n";
        }
        else {
            cout << "Distanta: " << dist[end] << " km" << "\nTraseu: ";

            // Reconstruim traseul
            vector<int> path;
            for (int at = end; at != -1; at = parent[at]) {
                path.push_back(at);
            }

            // Afisam invers
            for (int i = path.size() - 1; i >= 0; --i) {
                cout << path[i];
                if (i != 0) cout << " -> ";
            }
            cout << "\n";
        }
    }


    void primMST() 
    {
        vector<int> parent(V, -1);
        vector<int> key(V, INT_MAX);
        vector<bool> inMST(V, false);

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({ 0, 0 });
        key[0] = 0;

        while (!pq.empty()) 
        {
            int u = pq.top().second;
            pq.pop();
            inMST[u] = true;

            for (const auto& neighbor : adjList[u]) 
            {
                int v = neighbor.first;
                int weight = neighbor.second;

                if (!inMST[v] && key[v] > weight) 
                {
                    key[v] = weight;
                    parent[v] = u;
                    pq.push({ key[v], v });
                }
            }
        }

        cout << "\nArbore partial de cost minim (Prim):\n";
        for (int i = 1; i < V; ++i) 
            cout << parent[i] << " - " << i << " : " << key[i] << "\n";
    }


    bool hamilton(vector<int>& path, int pos) 
    {
        if (pos == V) 
        {
            // Verificam daca exista muchie intre ultimul si primul nod
            int last = path[pos - 1];
            int first = path[0];
            for (const auto& neighbor : adjList[last]) 
                if (neighbor.first == first) return true;
            
            return false;
        }

        for (int v = 0; v < V; ++v) 
        {
            if (isSafe(v, path, pos)) 
            {
                path[pos] = v;
                if (hamilton(path, pos + 1)) return true;
                path[pos] = -1; // Backtrack
            }
        }
        return false;
    }

    bool isSafe(int v, vector<int>& path, int pos) 
    {
        // Verificam daca nodul este deja în path
        for (int i = 0; i < pos; ++i) 
            if (path[i] == v) return false;

        // Verificam daca exista muchie cu nodul anterior
        int prev = path[pos - 1];
        for (const auto& neighbor : adjList[prev]) 
            if (neighbor.first == v) return true;
        return false;
    }

    
    void dfsEuler(int u, vector<bool>& visited) 
    {
        visited[u] = true;
        for (const auto& neighbor : adjList[u]) 
        {
            int v = neighbor.first;
            if (!visited[v]) dfsEuler(v, visited);
        }
    }

    bool eulerian() 
    {
        vector<bool> visited(V, false);
        int start = -1;
        for (int i = 0; i < V; ++i) 
        {
            if (!adjList[i].empty()) 
            {
                start = i;
                break;
            }
        }
        if (start == -1) return true; // Graf nul

        dfsEuler(start, visited);

        for (int i = 0; i < V; ++i) 
            if (!visited[i] && !adjList[i].empty()) return false;
        
        return true;
    }

    bool hasHamiltonian() 
    {
        vector<int> path(V, -1);
        path[0] = 0; // Pornim de la nodul 0

        if (!hamilton(path, 1)) 
            return false;
        
        return true;
    }

    bool hasEulerian() 
    {
        if (!eulerian()) return false;

        // Toate nodurile trebuie sa aiba grad par
        for (int i = 0; i < V; ++i) 
            if (adjList[i].size() % 2 != 0) return false;
        
        return true;
    }

};


int main() 
{

    Graph g("input.txt");
    g.printGraph();

    cout << endl;

    if (g.isConnected())
        cout << "Graful este conex\n";
    else
        cout << "Graful nu este conex\n";

    vector<int> dist = g.dijkstra(0);
    cout << "\nDijkstra (distante de la nodul 0):\n";
    for (int i = 0; i < dist.size(); ++i) 
    {
        if (dist[i] == INT_MAX) cout << "La nodul " << i << ": Infinit\n";
        else cout << "La nodul " << i << ": " << dist[i] << "km" << "\n";
    }

    g.primMST();

    if (g.hasEulerian()) 
        cout << "Graful are un ciclu eulerian\n";
    else 
        cout << "Graful nu are un ciclu eulerian\n";
   
    if (g.hasHamiltonian()) 
        cout << "Graful are un ciclu hamiltonian.\n";
    else 
        cout << "Graful nu are un ciclu hamiltonian.\n";
   
    g.shortestPath();

    return 0;
}

/*
         19
        /   \
      0-------1
     / \     / \
    2   3---4   5
   / \ / \ / \ / \
  6---7---8---9---10
 / \ / \ / \ / \ / \
11--12--13--14--15--16
 \ / \ / \ / \ / \ /
  17--18--19--0---1
   \_____________/
   
*/