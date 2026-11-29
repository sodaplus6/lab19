#include <stdio.h>
#include "product.h"

int main() {
    Database db;
    init_db(&db);
    load_db(&db);

    if (db.size == 0) {
        add_default_products(&db);
        printf("Загружено 10 товаров по умолчанию\n");
    }

    int choice;
    do {
        printf("\n1. Вывести товары\n");
        printf("2. Добавить товар\n");
        printf("3. Удалить товар\n");
        printf("4. Изменить товар\n");
        printf("5. Поиск\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        if (choice == 1) print_all(&db);
        else if (choice == 2) add_product(&db);
        else if (choice == 3) delete_product(&db);
        else if (choice == 4) edit_product(&db);
        else if (choice == 5) search_products(&db);
        else if (choice == 0) {
            save_db(&db);
            printf("Сохранено\n");
        }
        else printf("Неверный выбор\n");

    } while (choice != 0);

    free_db(&db);
    return 0;
}
