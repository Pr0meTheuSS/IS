// Лаба 1. Цепочки доверия в PKI.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

// ---------- A. Сетевая PKI: матрица смежности ----------
// matrix[i][j] == true  <=>  i доверяет (сертифицирует) j напрямую
struct NetworkPKI {
    vector<string> names;
    vector<vector<bool>> adj;

    // Поиск цепочки доверия i -> ... -> j (BFS, кратчайший путь).
    vector<int> trustChain(int from, int to) const {
        int n = names.size();
        vector<int> prev(n, -1);
        vector<bool> seen(n, false);
        vector<int> queue = {from};
        seen[from] = true;
        for (size_t q = 0; q < queue.size() && !seen[to]; ++q) {
            int u = queue[q];
            for (int v = 0; v < n; ++v)
                if (adj[u][v] && !seen[v]) { seen[v] = true; prev[v] = u; queue.push_back(v); }
        }
        if (!seen[to]) return {};                       // пути доверия нет
        vector<int> chain;
        for (int v = to; v != -1; v = prev[v]) chain.push_back(v);
        return {chain.rbegin(), chain.rend()};
    }
};

// ---------- B. Иерархическая PKI: <владелец ключа, ЦС> ----------
struct HierarchicalPKI {
    map<string, string> caOf;   // владелец -> издавший его сертификат ЦС

    // Цепочка доверия: оба владельца поднимаются к общему ЦС-предку (LCA).
    vector<string> trustChain(string a, string b) const {
        vector<string> upA;
        for (string x = a; x != "ROOT"; x = caOf.at(x)) upA.push_back(x);
        upA.push_back("ROOT");
        vector<string> upB;
        for (string x = b; x != "ROOT"; x = caOf.at(x)) upB.push_back(x);
        upB.push_back("ROOT");
        // ищем LCA: самый низкий общий элемент путей к корню
        for (const string& lca : upA)
            if (find(upB.begin(), upB.end(), lca) != upB.end()) {
                vector<string> chain;
                for (const string& t : upA) { chain.push_back(t); if (t == lca) break; } // a ... LCA
                auto idx = find(upB.begin(), upB.end(), lca) - upB.begin();
                for (auto i = idx; i-- > 0;) chain.push_back(upB[i]);                   // LCA ... b
                return chain;
            }
        return {};  // недостижимо: ROOT общий для всех
    }
};

static void print(const vector<string>& c) {
    for (size_t i = 0; i < c.size(); ++i) cout << c[i] << (i + 1 < c.size() ? " -> " : "");
    cout << "\n";
}

int main() {
    cout << "=== A. Сетевая PKI ===\n";
    NetworkPKI net;
    net.names = {"Alice", "Bob", "CA1", "CA2", "CA3"};
    net.adj = {
        // Alice Bob  CA1  CA2  CA3
        {false, false, true, false, false},   // Alice сертифицирована CA1
        {false, false, false, true, false},   // Bob   сертифицирован  CA2
        {false, false, false, true, false},   // CA1 доверяет CA2 (перекрёстная подпись)
        {false, false, false, false, true},   // CA2 доверяет CA3
        {true,  false, false, false, false},  // CA3 доверяет Alice
    };
    auto chain = net.trustChain(1, 0);   // Bob -> Alice
    assert(!chain.empty());
    cout << "Цепочка доверия Bob -> Alice: ";
    for (int v : chain) cout << net.names[v] << " -> ";
    cout << "OK\n";
    cout << "Проверка отсутствия пути (Alice -> Bob не задан графом напрямую, ищется путь): ";
    auto c2 = net.trustChain(0, 1);
    if (c2.empty()) cout << "пути нет\n"; else { for (int v : c2) cout << net.names[v] << " -> "; cout << "OK\n"; }

    cout << "\n=== B. Иерархическая PKI ===\n";
    HierarchicalPKI hier;
    hier.caOf = {
        {"Alice", "RA1"}, {"Bob", "RA2"}, {"RA1", "CA-Center"}, {"RA2", "CA-Center"},
        {"CA-Center", "ROOT"},
    };
    cout << "Цепочка доверия Alice -> Bob: ";
    print(hier.trustChain("Alice", "Bob"));
    cout << "Цепочка доверия RA1 -> Bob:   ";
    print(hier.trustChain("RA1", "Bob"));
    return 0;
}
