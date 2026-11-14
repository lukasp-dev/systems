#include <bits/stdc++.h>
using namespace std;

vector<int> dijkstra(
    int n,
    vector<vector<pair<int, int>>>& graph,
    int src
) {
    vector<int> dist(n, INT_MAX);
    dist[src] = 0;

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    pq.push({0, src});

    while (!pq.empty()) {
        auto [dis, node] = pq.top();
        pq.pop();

        if (dist[node] < dis) continue;

        for (auto [nei, wei] : graph[node]) {
            int newDist = dis + wei;

            if (newDist < dist[nei]) {
                dist[nei] = newDist;
                pq.push({newDist, nei});
            }
        }
    }

    return dist;
}

int main() {
    int n = 4;
    int src = 0;

    vector<vector<pair<int, int>>> graph(n);

    // graph[u].push_back({v, weight});

    vector<int> dist = dijkstra(n, graph, src);

    return 0;
}