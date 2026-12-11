#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <queue>
#include <vector>
#include <climits>
#include <windows.h>

using namespace std;

int** allocMatrix(int n) {
    int** G = new int* [n];
    for (int i = 0; i < n; i++) G[i] = new int[n]();
    return G;
}

void freeMatrix(int** G, int n) {
    if (!G) return;
    for (int i = 0; i < n; i++) delete[] G[i];
    delete[] G;
}

int** generateGraph(int n, int edgePercent, bool weighted, bool directed,int minWeight, int maxWeight) {
    int** G = allocMatrix(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            if (!directed && j < i) continue;
            if (rand() % 100 < edgePercent) {
                int w = weighted ? (minWeight + rand() % (maxWeight-minWeight + 1)) : 1;
                G[i][j] = w;
                if (!directed) G[j][i] = w;
            }
        }
    }
    return G;
}

void printMatrix(int** G, int n, bool weighted, bool directed) {
    printf("\n--- Матрица смежности (%s, %s, %dx%d) ---\n   ",
        weighted ? "взвешенный" : "невзвешенный",
        directed ? "ориентированный" : "неориентированный", n, n);
    for (int j = 0; j < n; j++) printf("v%-4d", j);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("v%-2d ", i);
        for (int j = 0; j < n; j++) printf("%-5d", G[i][j]);
        printf("\n");
    }
}

void bfsDistances(int start, int n, int** G, vector<int>& dist) {
    dist.assign(n, -1);
    queue<int> Q;
    Q.push(start);
    dist[start] = 0;
    while (!Q.empty()) {
        int v = Q.front(); Q.pop();
        for (int i = 0; i < n; i++) {
            if (G[v][i] > 0 && dist[i] == -1) {
                Q.push(i);
                dist[i] = dist[v] + G[v][i];
            }
        }
    }
}

void printDistances(int start, int n, const vector<int>& dist) {
    printf("\n--- Расстояния от v%d ---\n", start);
    for (int i = 0; i < n; i++) {
        if (dist[i] == -1)
            printf("  до v%-2d : недостижима\n", i);
        else
            printf("  до v%-2d : %d\n", i, dist[i]);
    }
}

void analyzeMetrics(int n, int** G) {
    vector<vector<int>> D(n, vector<int>(n, -1));
    for (int i = 0; i < n; i++) {
        vector<int> d;
        bfsDistances(i, n, G, d);
        for (int j = 0; j < n; j++) D[i][j] = d[j];
    }

    if (n <= 15) {
        printf("\nМатрица расстояний D[i][j]:\n   ");
        for (int j = 0; j < n; j++) printf("v%-4d", j);
        printf("\n");
        for (int i = 0; i < n; i++) {
            printf("v%-2d ", i);
            for (int j = 0; j < n; j++) {
                if (D[i][j] == -1) printf("%-5s", "-");
                else printf("%-5d", D[i][j]);
            }
            printf("\n");
        }
    }

    vector<int> ecc(n, -1);
    printf("\n--- Эксцентриситеты e(v) ---\n");
    for (int i = 0; i < n; i++) {
        int mx = -1;
        bool hasReach = false;
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            if (D[i][j] > 0) { hasReach = true; if (D[i][j] > mx) mx = D[i][j]; }
        }
        if (!hasReach) {
            ecc[i] = -1;
            printf("  v%-2d : e = не определён\n", i);
        }
        else {
            ecc[i] = mx;
            printf("  v%-2d : e = %d\n", i, ecc[i]);
        }
    }

    int radius = INT_MAX, diameter = -1;
    for (int i = 0; i < n; i++) {
        if (ecc[i] == -1) continue;
        if (ecc[i] < radius) radius = ecc[i];
        if (ecc[i] > diameter) diameter = ecc[i];
    }

    printf("\n--- Характеристики графа ---\n");
    if (diameter == -1) {
        printf("  Радиус/диаметр не определены\n");
        return;
    }
    printf("  Радиус  r(G) = %d\n", radius);
    printf("  Диаметр D(G) = %d\n", diameter);

    printf("\n  Центральные вершины (e = r = %d): { ", radius);
    for (int i = 0; i < n; i++) if (ecc[i] == radius) printf("v%d ", i);
    printf("}\n");

    printf("  Периферийные вершины (e = D = %d): { ", diameter);
    for (int i = 0; i < n; i++) if (ecc[i] == diameter) printf("v%d ", i);
    printf("}\n");
}

int** buildGraphAndPrint(int n, int edgePercent, bool weighted, bool directed,int minWeight ,int maxWeight) {
    printf(" Генерация: %s %s граф, n=%d, p=%d%%,минимальный вес = %d, максимальный вес = %d\n",
        weighted ? "взвешенный" : "невзвешенный",
        directed ? "ориентированный" : "неориентированный",
        n, edgePercent,minWeight,maxWeight);

    int** G = generateGraph(n, edgePercent, weighted, directed, minWeight,maxWeight);
    printMatrix(G, n, weighted, directed);
    return G;
}

void finishGraphTask(int** G, int n, int start) {
    vector<int> bfsD;
    bfsDistances(start, n, G, bfsD);
    printDistances(start, n, bfsD);
    analyzeMetrics(n, G);
    freeMatrix(G, n);
}

void runWithArgs(int argc, char* argv[]) {
    printf("Параметров argc = %d\n", argc);
    for (int i = 0; i < argc; i++) printf("  argv[%d] = %s\n", i, argv[i]);

    bool weighted = true, directed = false;
    int n = 6, p = 40, start = 0,minWeight=1,maxWeight=9;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-w") && i + 1 < argc)      weighted = atoi(argv[++i]) != 0;
        else if (!strcmp(argv[i], "-d") && i + 1 < argc) directed = atoi(argv[++i]) != 0;
        else if (!strcmp(argv[i], "-n") && i + 1 < argc) n = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-p") && i + 1 < argc) p = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-s") && i + 1 < argc) start = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-max") && i + 1 < argc) maxWeight = atoi(argv[++i]);
        else if(!strcmp(argv[i],"-min")&& i + 1 < argc) minWeight = atoi(argv[++i]);
    }
    if (n <= 0) n = 6;
    if (p < 0 || p > 100) p = 40;
    if (start < 0 || start >= n) start = 0;
    if (minWeight<0 )minWeight = 1;
    if (minWeight > maxWeight)maxWeight=minWeight;

    printf("\nПараметры: тип=%s, ориентация=%s, n=%d, p=%d%%, start=v%d,minWeight=%d,maxWeigth=%d\n",
        weighted ? "взвешенный" : "невзвешенный",
        directed ? "ориентированный" : "неориентированный",
        n, p, start,minWeight,maxWeight);

    int** G = buildGraphAndPrint(n, p, weighted, directed,minWeight,maxWeight);
    finishGraphTask(G, n, start);
}

int main(int argc, char* argv[]) {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(NULL));

    if (argc > 1) { runWithArgs(argc, argv); return 0; }

    while (true) {
        printf("\nМЕНЮ\n");
        printf("1. Неориентированный взвешенный граф\n");
        printf("2. Ориентированный взвешенный граф\n");
        printf("3. Неориентированный невзвешенный граф\n");
        printf("4. Ориентированный невзвешенный граф\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        int ch;
        if (scanf("%d", &ch) != 1 || ch == 0) break;
        if (ch < 1 || ch > 4) { printf("Неверный пункт.\n"); continue; }

        bool weighted = (ch == 1 || ch == 2);
        bool directed = (ch == 2 || ch == 4);

        int n, p, s, minWeight, maxWeight;
        printf("Число вершин: ");
        if (scanf("%d", &n) != 1 || n <= 0) { printf("Ошибка.\n"); continue; }
        printf("Вероятность ребра (%%)(не 67%): ");
        if (scanf("%d", &p) != 1 || p < 0 || p > 100) { printf("Ошибка.\n"); continue; }
        if (p == 67){
            printf("Сказал же не 67");
            printf("\nПопробуй ещё раз: ");scanf("%d", &p);
            if (p == 67) {
                printf("Вас понял");
                break;
            }
        }
        printf("Минимальный вес: ");scanf("%d",&minWeight);
        printf("Максимальный вес: ");scanf("%d",&maxWeight);
        int** G = buildGraphAndPrint(n, p, weighted, directed,minWeight,maxWeight);

        printf("\nС какой вершины начать поиск (0..%d): ", n - 1);
        if (scanf("%d", &s) != 1 || s < 0 || s >= n) s = 0;

        finishGraphTask(G, n, s);
    }
    printf("\nПрограмма завершена.\n");
    return 0;
}
/*-w  -  взвешенный
-d  - ориентированный
-n  - количество вершин
-p  - вероятность
-s  - стартовая вершина
-min - minWeight
-max - maxWeight*/