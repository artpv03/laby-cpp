#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <string>
#include <algorithm>

using namespace std;

const double eps = 1e-9;

void printMatrix(double** matrix, int rows, int cols, ostream& out) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            out << setw(10) << fixed << setprecision(3) << matrix[i][j] << " ";
        }
        out << endl;
    }
    out << endl;
}

void metod_Gaussa_Jordana(double** matrix, int M, int N, int& r, int* L) {
    int i, j, k, v, u, p;
    double z, c;

    for (i = 0; i < N; i++) {
        L[i] = i;
    }

    i = 0;
    r = (N < M) ? N : M;

    while (i < r) {
        v = i;
        u = i;

        for (j = i; j < M; j++) {
            for (k = i; k < N; k++) {
                if (fabs(matrix[j][k]) > fabs(matrix[v][u])) {
                    v = j;
                    u = k;
                }
            }
        }

        if (fabs(matrix[v][u]) < eps) {
            r = i;
            break;
        }

        if (v != i) {
            for (j = 0; j <= N; j++) {
                z = matrix[i][j];
                matrix[i][j] = matrix[v][j];
                matrix[v][j] = z;
            }
        }

        if (u != i) {
            for (k = 0; k < M; k++) {
                z = matrix[k][i];
                matrix[k][i] = matrix[k][u];
                matrix[k][u] = z;
            }
            p = L[i];
            L[i] = L[u];
            L[u] = p;
        }

        c = matrix[i][i];
        for (j = i; j <= N; j++) {
            matrix[i][j] /= c;
        }

        for (k = 0; k < M; k++) {
            if (k != i) {
                c = matrix[k][i];
                for (j = i; j <= N; j++) {
                    matrix[k][j] -= c * matrix[i][j];
                }
            }
        }

        i++;
    }
}

void parsePlaneEquation(string s, double& a, double& b, double& c, double& d) {
    s.erase(remove(s.begin(), s.end(), ' '), s.end());

    int pos = s.find('=');
    string left = s.substr(0, pos);
    string right = s.substr(pos + 1);

    a = b = c = 0.0;
    double leftConst = 0.0;

    if (!left.empty() && left[0] != '-') left = "+" + left;

    for (int i = 0; i < (int)left.size();) {
        int sign = 1;
        if (left[i] == '+') sign = 1;
        else if (left[i] == '-') sign = -1;
        i++;

        int j = i;
        while (j < (int)left.size() && (isdigit(left[j]) || left[j] == '.')) j++;

        double coef;
        if (j == i) coef = 1.0;
        else coef = stod(left.substr(i, j - i));

        if (j < (int)left.size()) {
            if (left[j] == 'x') a += sign * coef;
            else if (left[j] == 'y') b += sign * coef;
            else if (left[j] == 'z') c += sign * coef;
            else leftConst += sign * coef;
            j++;
        } else {
            leftConst += sign * coef;
        }

        i = j;
    }

    d = stod(right) - leftConst;
}

int main() {
    ifstream inFile("input.txt");
    ofstream outFile("output.txt");

    if (!inFile) {
        cout << "Не удалось открыть input.txt" << endl;
        return 1;
    }

    const int M = 3;
    const int N = 3;

    string eq1, eq2, eq3;

    getline(inFile, eq1);
    if (eq1.empty()) getline(inFile, eq1);
    getline(inFile, eq2);
    getline(inFile, eq3);

    double a1, b1, c1, d1;
    double a2, b2, c2, d2;
    double a3, b3, c3, d3;

    parsePlaneEquation(eq1, a1, b1, c1, d1);
    parsePlaneEquation(eq2, a2, b2, c2, d2);
    parsePlaneEquation(eq3, a3, b3, c3, d3);

    double** matrix = new double*[M];
    for (int i = 0; i < M; i++) {
        matrix[i] = new double[N + 1];
    }

    matrix[0][0] = a1; matrix[0][1] = b1; matrix[0][2] = c1; matrix[0][3] = d1;
    matrix[1][0] = a2; matrix[1][1] = b2; matrix[1][2] = c2; matrix[1][3] = d2;
    matrix[2][0] = a3; matrix[2][1] = b3; matrix[2][2] = c3; matrix[2][3] = d3;

    int* L = new int[N];
    double* X = new double[N];
    int r;

    outFile << "Задача Б: найти точку пересечения трех плоскостей" << endl << endl;

    outFile << "Первая плоскость:  "
            << a1 << "*x + " << b1 << "*y + " << c1 << "*z = " << d1 << endl;
    outFile << "Вторая плоскость: "
            << a2 << "*x + " << b2 << "*y + " << c2 << "*z = " << d2 << endl;
    outFile << "Третья плоскость: "
            << a3 << "*x + " << b3 << "*y + " << c3 << "*z = " << d3 << endl << endl;

    outFile << "Исходная расширенная матрица системы:" << endl;
    printMatrix(matrix, M, N + 1, outFile);

    metod_Gaussa_Jordana(matrix, M, N, r, L);

    outFile << "Матрица после преобразований:" << endl;
    printMatrix(matrix, M, N + 1, outFile);

    int i = r;
    while (i < M && fabs(matrix[i][N]) < eps) {
        i++;
    }

    if (i < M) {
        outFile << "Система несовместна." << endl;
        outFile << "Три плоскости не имеют общей точки пересечения." << endl;
    }
    else if (r == N) {
        for (int j = 0; j < N; j++) {
            X[L[j]] = matrix[j][N];
        }

        for (int j = 0; j < N; j++) {
            if (fabs(X[j]) < eps) X[j] = 0.0;
        }

        outFile << "Система имеет единственное решение." << endl;
        outFile << "Точка пересечения трех плоскостей:" << endl;
        outFile << "x = " << fixed << setprecision(6) << X[0] << endl;
        outFile << "y = " << fixed << setprecision(6) << X[1] << endl;
        outFile << "z = " << fixed << setprecision(6) << X[2] << endl;
    }
    else {
        outFile << "Система имеет бесконечно много решений." << endl;
        outFile << "Следовательно, три плоскости не пересекаются в одной точке." << endl;
    }

    for (int i = 0; i < M; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
    delete[] L;
    delete[] X;

    inFile.close();
    outFile.close();

    cout << "Проверьте файл output.txt" << endl;
    return 0;
}