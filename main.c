#include <stdio.h>
#include "product.h"

int main() {    //ставим указатель на начало списка
    Node *head = NULL;
    load_db(&head);   //функция может изменить указатедь и присваивает ему первый элемент списка

    if (head == NULL) {
        add_default_products(&head);   //вызываем функцию для изначальных товаров
        printf("Загружено 10 товаров по умолчанию\n");
    }

    int choice;  //хранение выбора пользователя
    do {
        printf("\n1. Вывести товары\n");
        printf("2. Добавить товар\n");
        printf("3. Удалить товар\n");
        printf("4. Изменить товар\n");
        printf("5. Поиск\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        if (choice == 1) print_all(head);       //вывод всего списка
        else if (choice == 2) add_product(&head);   //добавление нового элемента
        else if (choice == 3) delete_product(&head);  //удаление элемента
        else if (choice == 4) edit_product(head);  //редактирование
        else if (choice == 5) search_products(head);   //поиск по списку
        else if (choice == 0) {
            save_db(head);
            printf("Сохранено\n");
        }
        else printf("Неверный выбор\n");

    } while (choice != 0);

    free_list(&head);
    return 0;
}
