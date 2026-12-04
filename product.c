#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "product.h"

void free_list(Node **head) {
    Node *curr = *head;
    while (curr != NULL) {   //с начала до конца списка
        Node *temp = curr;
        curr = curr->next;
        free(temp);
    }
    *head = NULL;  //оюнуляем указатель
}





void load_db(Node **head) {
    FILE *f = fopen("bakery.db", "r");  //открытие только для чтения
    if (f == NULL) return;

    free_list(head);

    Product p;  //временная переменная
    while (fscanf(f, "%49s %f %d %d %29s", p.name, &p.price, &p.quantity, &p.shelf_life, p.brand) == 5) {
        Node *node = (Node*)malloc(sizeof(Node));  //память для нового узла
        node->data = p;  //копируем данные товара в узел
        node->next = NULL;  //новый узел всегда последний

        if (*head == NULL) {
            *head = node;
        } else {
            Node *curr = *head;
            while (curr->next != NULL) curr = curr->next;  //идем до самого конца списка
            curr->next = node;  //привязываем новый узел в конец
        }
    }
    fclose(f);
}

void save_db(Node *head) {       //открытие для записи
    FILE *f = fopen("bakery.db", "w");
    if (f == NULL) return;

    Node *curr = head;   //с начала списка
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

    int i = 1;   //счетчик строк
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

void add_product(Node **head) {     //добавление товара в конец списка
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
    node->data = p;  //запись введённых данных
    node->next = NULL;

    if (*head == NULL) {
        *head = node;   //если список пуст, новый узел голова
    } else {
	Node *curr = *head;
	while (curr->next != NULL) curr = curr->next;
	curr->next = node;  //добавить в конец
    }
    printf("Товар добавлен\n");
}




void delete_product(Node **head) {
    if (*head == NULL) {
        printf("База пуста\n");
        return;
    }
    print_all(*head);  //показ списка
    int n;
    printf("Номер для удаления: ");
    scanf("%d", &n);

    if (n < 1) {
        printf("Неверный номер\n");
        return;
    }

    Node *curr = *head;   //указатель на удаляемый элемент
    Node *prev = NULL;  //указатель на предыдущий элемент
    int i = 1;

    while (curr != NULL && i < n) {   //идем по списку до нужного номера
        prev = curr;   //запомтнаем текущий как предыдущий
        curr = curr->next;
        i++;
    }

    if (curr == NULL) {   
        printf("Неверный номер\n");
        return;
    }

    if (prev == NULL) {  //удаляем первый элемент
        *head = curr->next;
    } else {
        prev->next = curr->next;   //через удаляемый элемент
    }
    free(curr);  //освобождение памяти от удалённого узла
    printf("Удалено\n");
}

void edit_product(Node *head) {
    if (head == NULL) {
        printf("База пуста\n");
        return;
    }
    print_all(head);  //показываем список
    int n;
    printf("Номер для изменения: ");
    scanf("%d", &n);

    Node *curr = head;
    int i = 1;
    while (curr != NULL && i < n) {    //ищем нужный элемент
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
    int found = 0;   //0=ничего не нашли, 1=нашли
    Node *curr = head;
    while (curr != NULL) {
        if (strstr(curr->data.name, name) && curr->data.price <= max_price) {  //strstr ищет подстроку name внутри curr->data.name. Если находит то возвращает указатель
            printf("%s | %.2f | %d | %d дн. | %s\n",
                   curr->data.name, curr->data.price,
                   curr->data.quantity, curr->data.shelf_life,
                   curr->data.brand);
            found = 1;  //хоть что-то нашли
        }
        curr = curr->next;
    }
    if (!found) printf("Ничего не найдено\n");   //если found=0
}

void add_default_products(Node **head) {   //изначальный товар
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

    for (int i = 0; i < 10; i++) {  //проходим по массиву
        Node *node = (Node*)malloc(sizeof(Node));
        node->data = list[i];  //копируем товар из массива в узел
        node->next = NULL;

        if (*head == NULL) {
            *head = node;   //если список пуст, это голова
        } else {
            Node *curr = *head;
            while (curr->next != NULL) curr = curr->next;   //в конец
            curr->next = node;   //добавляем
        }
    }
}
