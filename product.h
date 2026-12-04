#ifndef PRODUCT_H //защита от повторного вкл
#define PRODUCT_H

typedef struct {   //описание товара
    char name[50];
    float price;
    int quantity;
    int shelf_life;
    char brand[30];
} Product;

typedef struct Node {
    Product data;       //товар
    struct Node *next;  //следующий товар
} Node;

void free_list(Node **head);   //очищает список
void load_db(Node **head);     //загружает товары из файла
void save_db(Node *head);      //сохраняет товары
void print_all(Node *head);    //вывод товаров на экран
void add_product(Node **head);  //добавляет новый товар
void delete_product(Node **head);  //удаляет товар
void edit_product(Node *head);   //изменяет товар
void search_products(Node *head);   //поиск товара
void add_default_products(Node **head);   //изначальные товары

#endif
