#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "product.h"

void init_db(Database *db) {
    db->data = NULL;
    db->size = 0;
}

void free_db(Database *db) {
    free(db->data);
    db->data = NULL;
    db->size = 0;
}

void load_db(Database *db) {
    FILE *f = fopen("bakery.db", "r");
    if (f == NULL) return;

    Product p;
    while (fscanf(f, "%49s %f %d %d %29s", p.name, &p.price, &p.quantity, &p.shelf_life, p.brand) == 5) {
        db->data = realloc(db->data, (db->size + 1) * sizeof(Product));
        db->data[db->size] = p;
        db->size++;
    }
    fclose(f);
}

void save_db(Database *db) {
    FILE *f = fopen("bakery.db", "w");
    if (f == NULL) return;

    for (int i = 0; i < db->size; i++) {
        fprintf(f, "%s %.2f %d %d %s\n",
                db->data[i].name,
                db->data[i].price,
                db->data[i].quantity,
                db->data[i].shelf_life,
                db->data[i].brand);
    }
    fclose(f);
}

void print_all(Database *db) {
    if (db->size == 0) {
        printf("База пуста\n");
        return;
    }
    printf("\nСписок товаров пекарни:\n");
    printf("%-3s %-15s %-8s %-6s %-6s %-15s\n", "№", "Название", "Цена", "Кол-во", "Срок", "Марка");
    for (int i = 0; i < db->size; i++) {
        printf("%-3d %-15s %-8.2f %-6d %-6d %-15s\n",
               i+1,
               db->data[i].name,
               db->data[i].price,
               db->data[i].quantity,
               db->data[i].shelf_life,
               db->data[i].brand);
    }
}

void add_product(Database *db) {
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

    db->data = realloc(db->data, (db->size + 1) * sizeof(Product));
    db->data[db->size] = p;
    db->size++;
    printf("Товар добавлен\n");
}

void delete_product(Database *db) {
    if (db->size == 0) {
        printf("База пуста\n");
        return;
    }
    print_all(db);
    int n;
    printf("Номер для удаления: ");
    scanf("%d", &n);
    if (n < 1 || n > db->size) {
        printf("Неверный номер\n");
        return;
    }
    for (int i = n-1; i < db->size-1; i++) {
        db->data[i] = db->data[i+1];
    }
    db->size--;
    db->data = realloc(db->data, db->size * sizeof(Product));
    printf("Удалено\n");
}

void edit_product(Database *db) {
    if (db->size == 0) {
        printf("База пуста\n");
        return;
    }
    print_all(db);
    int n;
    printf("Номер для изменения: ");
    scanf("%d", &n);
    if (n < 1 || n > db->size) {
        printf("Неверный номер\n");
        return;
    }
    printf("Новое название: ");
    scanf("%49s", db->data[n-1].name);
    printf("Новая цена: ");
    scanf("%f", &db->data[n-1].price);
    printf("Новое количество: ");
    scanf("%d", &db->data[n-1].quantity);
    printf("Новый срок годности: ");
    scanf("%d", &db->data[n-1].shelf_life);
    printf("Новая марка: ");
    scanf("%29s", db->data[n-1].brand);
    printf("Изменено\n");
}

void search_products(Database *db) {
    if (db->size == 0) {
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
    for (int i = 0; i < db->size; i++) {
        if (strstr(db->data[i].name, name) && db->data[i].price <= max_price) {
            printf("%s | %.2f | %d | %d дн. | %s\n",
                   db->data[i].name, db->data[i].price,
                   db->data[i].quantity, db->data[i].shelf_life,
                   db->data[i].brand);
            found = 1;
        }
    }
    if (!found) printf("Ничего не найдено\n");
}

void add_default_products(Database *db) {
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
        db->data = realloc(db->data, (db->size + 1) * sizeof(Product));
        db->data[db->size] = list[i];
        db->size++;
    }
}
