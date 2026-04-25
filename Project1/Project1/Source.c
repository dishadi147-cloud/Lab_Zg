#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    char category[30];
    char description[50];
    float amount;
} Expense;

typedef struct {
    Expense data[MAX_SIZE];
    int count;
} Deque;

Deque createDeque() {
    Deque dq;
    dq.count = 0;
    return dq;
}

int isEmpty(Deque dq) {
    return dq.count == 0;
}

int isFull(Deque dq) {
    return dq.count == MAX_SIZE;
}

Deque pushFront(Deque dq, Expense exp) {
    if (isFull(dq)) {
        printf("Дек переполнен!\n");
        return dq;
    }

    for (int i = dq.count; i > 0; i--) {
        dq.data[i] = dq.data[i - 1];
    }

    dq.data[0] = exp;
    dq.count++;
    printf("Добавлено в начало\n");
    return dq;
}

Deque pushBack(Deque dq, Expense exp) {
    if (isFull(dq)) {
        printf("Дек переполнен!\n");
        return dq;
    }

    dq.data[dq.count] = exp;
    dq.count++;
    printf("Добавлено в конец\n");
    return dq;
}

Deque popFront(Deque dq) {
    if (isEmpty(dq)) {
        printf("Дек пуст!\n");
        return dq;
    }

    for (int i = 0; i < dq.count - 1; i++) {
        dq.data[i] = dq.data[i + 1];
    }

    dq.count--;
    printf("Удалено из начала\n");
    return dq;
}

Deque popBack(Deque dq) {
    if (isEmpty(dq)) {
        printf("Дек пуст!\n");
        return dq;
    }

    dq.count--;
    printf("Удалено из конца\n");
    return dq;
}

void showDeque(Deque dq) {
    if (isEmpty(dq)) {
        printf("Дек пуст!\n");
        return;
    }

    printf("\n ВСЕ ТРАТЫ \n");
    for (int i = 0; i < dq.count; i++) {
        printf("%d. [%s] %s - %.2f руб.\n",
            i + 1,
            dq.data[i].category,
            dq.data[i].description,
            dq.data[i].amount);
    }
}


Expense createExpense(char* cat, char* desc, float amt) {
    Expense exp;
    strcpy(exp.category, cat);
    strcpy(exp.description, desc);
    exp.amount = amt;
    return exp;
}


Deque bubbleSort(Deque dq) {
    printf("\nСортируем пузырьком\n");
    for (int i = 0; i < dq.count - 1; i++) {
        for (int j = 0; j < dq.count - i - 1; j++) {
            if (dq.data[j].amount > dq.data[j + 1].amount) {

                Expense temp = dq.data[j];
                dq.data[j] = dq.data[j + 1];
                dq.data[j + 1] = temp;
            }
        }
    }
    return dq;
}


Deque insertionSort(Deque dq) {
    printf("\nСортируем вставками по категории\n");
    for (int i = 1; i < dq.count; i++) {
        Expense key = dq.data[i];
        int j = i - 1;

        while (j >= 0 && strcmp(dq.data[j].category, key.category) > 0) {
            dq.data[j + 1] = dq.data[j];
            j--;
        }
        dq.data[j + 1] = key;
    }
    return dq;
}


int main() {
    SetConsoleCP(1251);                  
    SetConsoleOutputCP(1251);
    printf("ПРОГРАММА УЧЕТА ТРАТ\n");


    Deque myDeque = createDeque();


    myDeque = pushFront(myDeque, createExpense("Еда", "Обед", 350.50));
    myDeque = pushBack(myDeque, createExpense("Транспорт", "Такси", 500.00));
    myDeque = pushBack(myDeque, createExpense("Развлечения", "Кино", 400.00));
    myDeque = pushFront(myDeque, createExpense("Еда", "Завтрак", 250.00));
    myDeque = pushBack(myDeque, createExpense("Покупки", "Книга", 600.00));

    showDeque(myDeque);

   
    myDeque = bubbleSort(myDeque);
    showDeque(myDeque);

    myDeque = insertionSort(myDeque);
    showDeque(myDeque);

    myDeque = popFront(myDeque);
    showDeque(myDeque);

    myDeque = popBack(myDeque);
    showDeque(myDeque);

    return 0;
}