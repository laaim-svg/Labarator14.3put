#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <queue>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU_ru.UTF-8");
   
    string inputFile = "roads.txt";
    ifstream in(inputFile);

    map<char, int> cityToIndex;
    cityToIndex['A'] = 0;
    cityToIndex['B'] = 1;
    cityToIndex['V'] = 2;
    cityToIndex['G'] = 3;
    cityToIndex['D'] = 4;
    cityToIndex['E'] = 5;
    cityToIndex['J'] = 6;
    cityToIndex['I'] = 7;
    cityToIndex['K'] = 8;
    cityToIndex['L'] = 9;

    int n = 10; 
    vector<vector<int>> graph(n);
    vector<int> indeg(n, 0);

    // Чтение рёбер
    char u, v;
    while (in >> u >> v) {
        int ui = cityToIndex[u];
        int vi = cityToIndex[v];
        graph[ui].push_back(vi);
        indeg[vi]++;
    }
    in.close();

    // Топологическая сортировка (Кан)
    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) {
            q.push(i);
        }
    }

    vector<int> topo;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (int v : graph[u]) {
            indeg[v]--;
            if (indeg[v] == 0) {
                q.push(v);
            }
        }
    }

    // Если топо-порядок не включает все вершины → есть цикл
    if (topo.size() != n) {
        cout << "Граф содержит цикл, число путей бесконечно (или требуется уточнение)" << endl;
        return 0;
    }

    // DP: количество путей из A в каждую вершину
    vector<int> dp(n, 0);
    int start = cityToIndex['A'];
    int finish = cityToIndex['L'];
    dp[start] = 1;

    for (int u : topo) {
        for (int v : graph[u]) {
            dp[v] += dp[u];
        }
    }

    cout << "Количество маршрутов из A в L: " << dp[finish] << endl;

    return 0;
}