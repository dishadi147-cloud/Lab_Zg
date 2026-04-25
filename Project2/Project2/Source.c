#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX 256
#define MAX_NODES 512


typedef struct {
    char data;
    int freq;
    int left;
    int right;
} Node;

Node nodes[MAX_NODES];
int nodeCount;
char codes[MAX][MAX];
char text[1000];

void initHuffman() {
    nodeCount = 0;
    for (int i = 0; i < MAX; i++) {
        codes[i][0] = '\0';
    }
}

void buildCodes(int idx, char* code, int depth) {
    if (idx == -1) return;

    if (nodes[idx].left == -1 && nodes[idx].right == -1) {
        code[depth] = '\0';
        strcpy(codes[(unsigned char)nodes[idx].data], code);
        return;
    }

    code[depth] = '0';
    buildCodes(nodes[idx].left, code, depth + 1);

    code[depth] = '1';
    buildCodes(nodes[idx].right, code, depth + 1);
}

void buildHuffman(const char* input) {
    strcpy(text, input);

    int freq[MAX] = { 0 };
    for (int i = 0; input[i]; i++) {
        freq[(unsigned char)input[i]]++;
    }

    nodeCount = 0;
    for (int i = 0; i < MAX; i++) {
        if (freq[i] > 0) {
            nodes[nodeCount].data = (char)i;
            nodes[nodeCount].freq = freq[i];
            nodes[nodeCount].left = -1;
            nodes[nodeCount].right = -1;
            nodeCount++;
        }
    }

    int heap[MAX_NODES];
    int heapSize = nodeCount;
    for (int i = 0; i < heapSize; i++) {
        heap[i] = i;
    }

    while (heapSize > 1) {
        for (int i = 0; i < heapSize - 1; i++) {
            for (int j = 0; j < heapSize - i - 1; j++) {
                if (nodes[heap[j]].freq > nodes[heap[j + 1]].freq) {
                    int temp = heap[j];
                    heap[j] = heap[j + 1];
                    heap[j + 1] = temp;
                }
            }
        }

        int left = heap[0];
        int right = heap[1];

        nodes[nodeCount].data = '\0';
        nodes[nodeCount].freq = nodes[left].freq + nodes[right].freq;
        nodes[nodeCount].left = left;
        nodes[nodeCount].right = right;

        for (int i = 0; i < heapSize - 2; i++) {
            heap[i] = heap[i + 2];
        }
        heap[heapSize - 2] = nodeCount;
        heapSize--;
        nodeCount++;
    }

    char code[MAX];
    buildCodes(nodeCount - 1, code, 0);
}

void encode(char* result) {
    result[0] = '\0';
    for (int i = 0; text[i]; i++) {
        strcat(result, codes[(unsigned char)text[i]]);
    }
}

void decode(const char* encoded, char* result) {
    int current = nodeCount - 1;
    int pos = 0;

    for (int i = 0; encoded[i]; i++) {
        if (encoded[i] == '0') {
            current = nodes[current].left;
        }
        else {
            current = nodes[current].right;
        }

        if (nodes[current].left == -1 && nodes[current].right == -1) {
            result[pos] = nodes[current].data;
            pos++;
            current = nodeCount - 1;
        }
    }
    result[pos] = '\0';
}


typedef struct {
    int weight;
    int value;
} Item;

int knapsackRecursive(Item* items, int n, int capacity) {
    if (n == 0 || capacity == 0) return 0;

    int result = knapsackRecursive(items, n - 1, capacity);

    if (items[n - 1].weight <= capacity) {
        int take = items[n - 1].value +
            knapsackRecursive(items, n - 1, capacity - items[n - 1].weight);
        if (take > result) result = take;
    }

    return result;
}

int knapsackGreedy(Item* items, int n, int capacity) {
    float ratio[100];
    for (int i = 0; i < n; i++) {
        ratio[i] = (float)items[i].value / items[i].weight;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (ratio[j] < ratio[j + 1]) {
                float tr = ratio[j];
                ratio[j] = ratio[j + 1];
                ratio[j + 1] = tr;

                Item ti = items[j];
                items[j] = items[j + 1];
                items[j + 1] = ti;
            }
        }
    }

    int total = 0;
    int remaining = capacity;

    for (int i = 0; i < n; i++) {
        if (items[i].weight <= remaining) {
            remaining -= items[i].weight;
            total += items[i].value;
        }
    }

    return total;
}

int knapsackDP(Item* items, int n, int capacity) {
    int dp[100][1000] = { 0 };

    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= capacity; w++) {
            if (items[i - 1].weight <= w) {
                int take = items[i - 1].value + dp[i - 1][w - items[i - 1].weight];
                int notTake = dp[i - 1][w];
                dp[i][w] = (take > notTake) ? take : notTake;
            }
            else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    return dp[n][capacity];
}


int knapsackSimpleOrder(Item items[], int n, int capacity) {
    int total = 0;
    int remaining = capacity;

    for (int i = 0; i < n; i++) {
        if (items[i].weight <= remaining) {
            remaining -= items[i].weight;
            total += items[i].value;
        }
    }

    return total;
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    printf("1. АЛГОРИТМ ХАФФМАНА (ЖАДНЫЙ) - \n");
    initHuffman();
    buildHuffman("abracadabra");

    char encoded[1000];
    encode(encoded);

    char decoded[1000];
    decode(encoded, decoded);

    printf("Исходная строка: abracadabra\n");
    printf("Закодированная: %s\n", encoded);
    printf("Декодированная: %s\n", decoded);
    printf("Сжатие: %d -> %d бит (%.2fx)\n\n",
        (int)strlen("abracadabra") * 8, (int)strlen(encoded),
        (float)(strlen("abracadabra") * 8) / strlen(encoded));

    
    printf("2. ЗАДАЧА О РЮКЗАКЕ\n");
    Item items[4] = { {2, 3}, {3, 4}, {4, 5}, {5, 8} };
    int capacity = 8;

    printf("Предметы (вес, ценность): (2,3) (3,4) (4,5) (5,8)\n");
    printf("Вместимость: %d\n\n", capacity);
    printf("Рекурсия: %d\n", knapsackRecursive(items, 4, capacity));

    Item items2[4] = { {2, 3}, {3, 4}, {4, 5}, {5, 8} };
    printf("Жадный: %d\n", knapsackGreedy(items2, 4, capacity));

    Item items3[4] = { {2, 3}, {3, 4}, {4, 5}, {5, 8} };
    printf("ДП: %d\n", knapsackDP(items3, 4, capacity));

    Item items6[4] = { {2, 3}, {3, 4}, {4, 5}, {5, 8} };
    printf("По порядку: %d\n",
        knapsackSimpleOrder(items6, 4, capacity));

    return 0;
}