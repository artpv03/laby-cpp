#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

// Упражнение 1
// edges.txt -> matrix.txt

void exercise1_buildMatrix(const string& inputFile,
                           const string& outputFile) {
    ifstream fin(inputFile);

    if (!fin) {
        throw runtime_error("Не удалось открыть файл " + inputFile);
    }

    int n, m;
    fin >> n >> m;

    vector<vector<int>> M(n, vector<int>(n, 0));

    // Сразу строим матрицу
    for (int i = 0; i < m; ++i) {
        int u, v;
        fin >> u >> v;

        if (u < 0 || u >= n || v < 0 || v >= n) {
            throw runtime_error("Некорректный номер вершины");
        }

        M[u][v] = 1;
        M[v][u] = 1;
    }

    ofstream fout(outputFile);

    if (!fout) {
        throw runtime_error("Не удалось создать файл " + outputFile);
    }

    fout << n << '\n';

    // Один проход на вывод
    for (const auto& row : M) {
        for (int j = 0; j < n; ++j) {
            fout << row[j];

            if (j + 1 < n) {
                fout << ' ';
            }
        }

        fout << '\n';
    }
}

// Упражнение 2
// matrix.txt -> adj_array.txt
// Формирование L, S, D-

void exercise2_buildAdjArray(const string& inputFile,
                             const string& outputFile) {
    ifstream fin(inputFile);

    if (!fin) {
        throw runtime_error("Не удалось открыть файл " + inputFile);
    }

    int n;
    fin >> n;

    vector<vector<int>> M(n, vector<int>(n));

    vector<int> L(n, 0);
    int total = 0;

    // Чтение матрицы + подсчет L и total
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            fin >> M[i][j];

            if (M[i][j]) {
                ++L[i];
                ++total;
            }
        }
    }

    vector<int> S(n, 0);

    // Префиксные суммы
    for (int i = 1; i < n; ++i) {
        S[i] = S[i - 1] + L[i - 1];
    }

    vector<int> D(total);
    vector<int> pos = S;

    // Заполнение D
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (M[i][j]) {
                D[pos[i]++] = j;
            }
        }
    }

    ofstream fout(outputFile);

    if (!fout) {
        throw runtime_error("Не удалось создать файл " + outputFile);
    }

    fout << n << '\n';

    fout << "L:\n";
    for (int x : L) {
        fout << x << ' ';
    }

    fout << "\nS:\n";
    for (int x : S) {
        fout << x << ' ';
    }

    fout << "\nD:\n";
    for (int x : D) {
        fout << x << ' ';
    }

    fout << '\n';
}

// Упражнение 3
// adj_array.txt -> edges_restored.txt
void exercise3_restoreEdges(const string& inputFile,
                            const string& outputFile) {
    ifstream fin(inputFile);

    if (!fin) {
        throw runtime_error("Не удалось открыть файл " + inputFile);
    }

    int n;
    fin >> n;

    string label;

    vector<int> L, S;

    fin >> label;
    L.resize(n);

    for (int& x : L) {
        fin >> x;
    }

    fin >> label;
    S.resize(n);

    for (int& x : S) {
        fin >> x;
    }

    fin >> label;

    int total = 0;

    for (int x : L) {
        total += x;
    }

    vector<int> D(total);

    for (int& x : D) {
        fin >> x;
    }

    vector<pair<int, int>> edges;

    // Восстановление ребер
    for (int i = 0; i < n; ++i) {
        for (int k = S[i]; k < S[i] + L[i]; ++k) {

            int j = D[k];

            // Без дубликатов
            if (i < j) {
                edges.push_back({i, j});
            }
        }
    }

    ofstream fout(outputFile);

    if (!fout) {
        throw runtime_error("Не удалось создать файл " + outputFile);
    }

    fout << n << ' ' << edges.size() << '\n';

    for (const auto& e : edges) {
        fout << e.first << ' ' << e.second << '\n';
    }
}

// main

int main() {
    try {
        exercise1_buildMatrix("edges.txt", "matrix.txt");

        exercise2_buildAdjArray("matrix.txt",
                                "adj_array.txt");

        exercise3_restoreEdges("adj_array.txt",
                               "edges_restored.txt");

        cout << "Все упражнения выполнены успешно.\n";
    }

    catch (const exception& ex) {
        cerr << "Ошибка: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}