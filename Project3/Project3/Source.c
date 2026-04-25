#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <windows.h>

#define MAX_VERTICES 100
#define INF 1000000


typedef struct {
    int heap[MAX_VERTICES];
    int size;
} BinaryHeap;


void initHeap(BinaryHeap* h) {
    h->size = 0;
}


int parent(int i) {
    return (i - 1) / 2;
}


int leftChild(int i) {
    return 2 * i + 1;
}


int rightChild(int i) {
    return 2 * i + 2;
}


void siftUp(BinaryHeap* h, int index) {
    while (index > 0 && h->heap[parent(index)] > h->heap[index]) {

        int temp = h->heap[parent(index)];
        h->heap[parent(index)] = h->heap[index];
        h->heap[index] = temp;
        index = parent(index);
    }
}


void siftDown(BinaryHeap* h, int index) {
    int minIndex = index;
    int left = leftChild(index);
    int right = rightChild(index);

    if (left < h->size && h->heap[left] < h->heap[minIndex]) {
        minIndex = left;
    }
    if (right < h->size && h->heap[right] < h->heap[minIndex]) {
        minIndex = right;
    }

    if (index != minIndex) {
        int temp = h->heap[index];
        h->heap[index] = h->heap[minIndex];
        h->heap[minIndex] = temp;
        siftDown(h, minIndex);
    }
}

void insertHeap(BinaryHeap* h, int value) {
    if (h->size >= MAX_VERTICES) {
        printf("Куча переполнена!\n");
        return;
    }
    h->heap[h->size] = value;
    h->size++;
    siftUp(h, h->size - 1);
}

int extractMin(BinaryHeap* h) {
    if (h->size == 0) {
        printf("Куча пуста!\n");
        return -1;
    }
    int result = h->heap[0];
    h->heap[0] = h->heap[h->size - 1];
    h->size--;
    siftDown(h, 0);
    return result;
}

int peekMin(BinaryHeap* h) {
    if (h->size == 0) return -1;
    return h->heap[0];
}


void printHeap(BinaryHeap* h) {
    printf("Бинарная куча (min-heap): ");
    for (int i = 0; i < h->size; i++) {
        printf("%d ", h->heap[i]);
    }
    printf("\n");
}




typedef struct EdgeNode {
    int vertex;
    int weight;
    int next; 
} EdgeNode;

typedef struct {
    EdgeNode edges[MAX_VERTICES * MAX_VERTICES];
    int heads[MAX_VERTICES];
    int edgeCount;
    int vertexCount;
} AdjacencyList;

void initAdjList(AdjacencyList* list, int vertices) {
    list->vertexCount = vertices;
    list->edgeCount = 0;
    for (int i = 0; i < vertices; i++) {
        list->heads[i] = -1; 
    }
}


void addEdge(AdjacencyList* list, int u, int v, int weight) {
    if (list->edgeCount >= MAX_VERTICES * MAX_VERTICES) return;


    list->edges[list->edgeCount].vertex = v;
    list->edges[list->edgeCount].weight = weight;
    list->edges[list->edgeCount].next = list->heads[u];
    list->heads[u] = list->edgeCount;
    list->edgeCount++;


    list->edges[list->edgeCount].vertex = u;
    list->edges[list->edgeCount].weight = weight;
    list->edges[list->edgeCount].next = list->heads[v];
    list->heads[v] = list->edgeCount;
    list->edgeCount++;
}




typedef struct {
    int items[MAX_VERTICES];
    int front;
    int rear;
} Queue;

void initQueue(Queue* q) {
    q->front = 0;
    q->rear = -1;
}

int isQueueEmpty(Queue* q) {
    return q->front > q->rear;
}

void enqueue(Queue* q, int value) {
    q->rear++;
    q->items[q->rear] = value;
}

int dequeue(Queue* q) {
    if (isQueueEmpty(q)) return -1;
    int value = q->items[q->front];
    q->front++;
    return value;
}


void bfs(AdjacencyList* list, int startVertex) {
    int visited[MAX_VERTICES] = { 0 };
    Queue q;
    initQueue(&q);

   

    visited[startVertex] = 1;
    enqueue(&q, startVertex);

    while (!isQueueEmpty(&q)) {
        int current = dequeue(&q);
        printf("%d ", current);

       
        int edgeIndex = list->heads[current];
        while (edgeIndex != -1) {
            int neighbor = list->edges[edgeIndex].vertex;
            if (!visited[neighbor]) {
                visited[neighbor] = 1;
                enqueue(&q, neighbor);
            }
            edgeIndex = list->edges[edgeIndex].next;
        }
    }
    printf("\n");
}





typedef struct {
    int matrix[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;
} AdjacencyMatrix;


void initAdjMatrix(AdjacencyMatrix* mat, int vertices) {
    mat->vertexCount = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (i == j) {
                mat->matrix[i][j] = 0;
            }
            else {
                mat->matrix[i][j] = INF;
            }
        }
    }
}


void addMatrixEdge(AdjacencyMatrix* mat, int u, int v, int weight) {
    mat->matrix[u][v] = weight;
    mat->matrix[v][u] = weight; 
}


void floydWarshall(AdjacencyMatrix* mat) {
    int n = mat->vertexCount;
    int dist[MAX_VERTICES][MAX_VERTICES];


    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dist[i][j] = mat->matrix[i][j];
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    printf("\nАлгоритм Флойда-Уоршелла (кратчайшие пути):\n");
    printf("    ");
    for (int i = 0; i < n; i++) {
        printf("%3d ", i);
    }
    printf("\n    ");
    for (int i = 0; i < n; i++) {
        printf("----");
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%2d |", i);
        for (int j = 0; j < n; j++) {
            if (dist[i][j] >= INF) {
                printf("  ∞ ");
            }
            else {
                printf("%3d ", dist[i][j]);
            }
        }
        printf("\n");
    }
}



void dijkstra(AdjacencyMatrix* mat, int startVertex) {
    int n = mat->vertexCount;
    int dist[MAX_VERTICES];
    int visited[MAX_VERTICES] = { 0 };

   
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[startVertex] = 0;

  
    for (int count = 0; count < n - 1; count++) {
   
        int minDist = INF;
        int u = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1) break; 
        visited[u] = 1;

     
        for (int v = 0; v < n; v++) {
            if (!visited[v] && mat->matrix[u][v] != INF) {
                if (dist[u] + mat->matrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + mat->matrix[u][v];
                }
            }
        }
    }

    printf("\nАлгоритм Дейкстры (от вершины %d):\n", startVertex);
    for (int i = 0; i < n; i++) {
        if (dist[i] == INF)
            printf("  %d -> %d: ∞\n", startVertex, i);
        else
            printf("  %d -> %d: %d\n", startVertex, i, dist[i]);
    }
}


void buildDefaultGraph(AdjacencyList* list, AdjacencyMatrix* mat) {


    int vertices = 5;
    initAdjList(list, vertices);
    initAdjMatrix(mat, vertices);

    addEdge(list, 0, 1, 2);
    addEdge(list, 0, 3, 6);
    addEdge(list, 1, 2, 3);
    addEdge(list, 1, 3, 8);
    addEdge(list, 1, 4, 5);
    addEdge(list, 2, 4, 7);
    addEdge(list, 3, 4, 9);

    addMatrixEdge(mat, 0, 1, 2);
    addMatrixEdge(mat, 0, 3, 6);
    addMatrixEdge(mat, 1, 2, 3);
    addMatrixEdge(mat, 1, 3, 8);
    addMatrixEdge(mat, 1, 4, 5);
    addMatrixEdge(mat, 2, 4, 7);
    addMatrixEdge(mat, 3, 4, 9);
}


void demonstrateHeap() {
    printf("\n БИНАРНАЯ КУЧА\n");

    BinaryHeap heap;
    initHeap(&heap);

    printf("Вставка элементов: 15, 10, 20, 8, 12, 25, 5\n");
    insertHeap(&heap, 15);
    insertHeap(&heap, 10);
    insertHeap(&heap, 20);
    insertHeap(&heap, 8);
    insertHeap(&heap, 12);
    insertHeap(&heap, 25);
    insertHeap(&heap, 5);

    printHeap(&heap);

    printf("Минимальный элемент (peek): %d\n", peekMin(&heap));

    printf("Извлечение минимума: %d\n", extractMin(&heap));
    printHeap(&heap);

    printf("Извлечение минимума: %d\n", extractMin(&heap));
    printHeap(&heap);

    printf("Извлечение минимума: %d\n", extractMin(&heap));
    printHeap(&heap);
}


int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    demonstrateHeap();


    AdjacencyList adjList;
    AdjacencyMatrix adjMatrix;

    buildDefaultGraph(&adjList, &adjMatrix);

    printf("\nОБХОД В ШИРИНУ (BFS)\n");
    printf("Граф с вершинами 0-4 и ребрами:\n");
    printf("0-1(2), 0-3(6), 1-2(3), 1-3(8), 1-4(5), 2-4(7), 3-4(9)\n");

    bfs(&adjList, 0);

    printf("\nЗАДАНИЕ 3: АЛГОРИТМ ФЛОЙДА-УОРШЕЛЛА\n");
    floydWarshall(&adjMatrix);

    printf("\nАЛГОРИТМ ДЕЙКСТРЫ\n");
    dijkstra(&adjMatrix, 0);

    return 0;
}