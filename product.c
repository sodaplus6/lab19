#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "product.h"

void free_list(Node **head) {
    Node *curr = *head;
    while (curr != NULL) {
        Node *temp = curr;
        curr = curr->next;
        free(temp);
    }
    *head = NULL;
}





void load_db(Node **head) {
    FILE *f = fopen("bakery.db", "r");
    if (f == NULL) return;

    free_list(head);

    Product p;
    while (fscanf(f, "%49s %f %d %d %29s", p.name, &p.price, &p.quantity, &p.shelf_life, p.brand) == 5) {
        Node *node = (Node*)malloc(sizeof(Node));
        node->data = p;
        node->next = NULL;

        if (*head == NULL) {
            *head = node;
        } else {
            Node *curr = *head;
            while (curr->next != NULL) curr = curr->next;
            curr->next = node;
        }
    }
    fclose(f);
}

void save_db(Node *head) {
    FILE *f = fopen("bakery.db", "w");
    if (f == NULL) return;

    Node *curr = head;
    while (curr != NULL) {
        fprintf(f, "%s %.2f %d %d %s\n",
                curr->data.name,
                curr->data.price,
                curr->data.quantity,
                curr->data.shelf_life,
                curr->data.brand);
	curr = curr->next;
    }
    fclose(f);
}





void print_all(Node *head) {
    if (head == NULL) {
        printf("База пуста\n");
        return;
    }
    printf("\n========== Список товаров пекарни ==========\n");
    printf("%-4s %-12s %-8s %-6s %-5s %-15s\n", "№", "Название", "Цена", "Кол-во", "Срок", "Марка");
    printf("--------------------------------------------\n");

    int i = 1;
    Node *curr = head;
    while (curr != NULL) {
        printf("%-4d %-12s %-8.2f %-6d %-5d %-15s\n",
               i,
               curr->data.name,
               curr->data.price,
               curr->data.quantity,
               curr->data.shelf_life,
               curr->data.brand);
        curr = curr->next;
        i++;
    }
    printf("============================================\n");
}

void add_product(Node **head) {
    Product p;
    printf("Название: ");
    scanf("%49s", p.name);
    printf("Цена: ");
    scanf("%f", &p.price);
    printf("Количество: ");
    scanf("%d", &p.quantity);
    printf("Срок годности (дни): ");
    scanf("%d", &p.shelf_life);
    printf("Марка: ");
    scanf("%29s", p.brand);

    Node *node = (Node*)malloc(sizeof(Node));
    node->data = p;
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
    } else {
	Node *curr = *head;
	while (curr->next != NULL) curr = curr->next;
	curr->next = node;
    }
    printf("Товар добавлен\n");
}




void delete_product(Node **head) {
    if (*head == NULL) {
        printf("База пуста\n");
        return;
    }
    print_all(*head);
    int n;
    printf("Номер для удаления: ");
    scanf("%d", &n);

    if (n < 1) {
        printf("Неверный номер\n");
        return;
    }

    Node *curr = *head;
    Node *prev = NULL;
    int i = 1;

    while (curr != NULL && i < n) {
        prev = curr;
        curr = curr->next;
        i++;
    }

    if (curr == NULL) {
        printf("Неверный номер\n");
        return;
    }

    if (prev == NULL) {
        *head = curr->next;
    } else {
        prev->next = curr->next;
    }
    free(curr);
    printf("Удалено\n");
}

void edit_product(Node *head) {
    if (head == NULL) {
        printf("База пуста\n");
        return;
    }
    print_all(head);
    int n;
    printf("Номер для изменения: ");
    scanf("%d", &n);

    Node *curr = head;
    int i = 1;
    while (curr != NULL && i < n) {
        curr = curr->next;
        i++;
    }

    if (curr == NULL) {
        printf("Неверный номер\n");
        return;
    }

    printf("Новое название: ");
    scanf("%49s", curr->data.name);
    printf("Новая цена: ");
    scanf("%f", &curr->data.price);
    printf("Новое количество: ");
    scanf("%d", &curr->data.quantity);
    printf("Новый срок годности: ");
    scanf("%d", &curr->data.shelf_life);
    printf("Новая марка: ");
    scanf("%29s", curr->data.brand);
    printf("Изменено\n");
}



void search_products(Node *head) {
    if (head == NULL) {
        printf("База пуста\n");
        return;
    }
    char name[50];
    float max_price;
    printf("Часть названия: ");
    scanf("%49s", name);
    printf("Максимальная цена: ");
    scanf("%f", &max_price);

    printf("\nНайдено:\n");
    int found = 0;
    Node *curr = head;
    while (curr != NULL) {
        if (strstr(curr->data.name, name) && curr->data.price <= max_price) {
            printf("%s | %.2f | %d | %d дн. | %s\n",
                   curr->data.name, curr->data.price,
                   curr->data.quantity, curr->data.shelf_life,
                   curr->data.brand);
            found = 1;
        }
        curr = curr->next;
    }
    if (!found) printf("Ничего не найдено\n");
}

void add_default_products(Node **head) {
    Product list[10] = {
        {"Хлеб", 45.0, 30, 3, "Бородинский"},
        {"Батон", 40.0, 25, 4, "Нарезной"},
        {"Булочка", 25.0, 50, 2, "Сдобная"},
        {"Круассан", 65.0, 20, 2, "Французский"},
        {"Пирожок", 35.0, 40, 1, "С капустой"},
        {"Торт", 480.0, 5, 5, "Наполеон"},
        {"Печенье", 120.0, 15, 30, "Овсяное"},
        {"Пряник", 55.0, 25, 20, "Тульский"},
        {"Кекс", 90.0, 12, 7, "Столичный"},
        {"Ватрушка", 50.0, 18, 2, "С творогом"}
    };

    for (int i = 0; i < 10; i++) {
        Node *node = (Node*)malloc(sizeof(Node));
        node->data = list[i];
        node->next = NULL;

        if (*head == NULL) {
            *head = node;
        } else {
            Node *curr = *head;
            while (curr->next != NULL) curr = curr->next;
            curr->next = node;
        }
    }
}
