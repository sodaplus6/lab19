#ifndef PRODUCT_H
#define PRODUCT_H

typedef struct {
    char name[50];
    float price;
    int quantity;
    int shelf_life;
    char brand[30];
} Product;

typedef struct Node {
    Product data;
    struct Node *next;
} Node;

void free_list(Node **head);
void load_db(Node **head);
void save_db(Node *head);
void print_all(Node *head);
void add_product(Node **head);
void delete_product(Node **head);
void edit_product(Node *head);
void search_products(Node *head);
void add_default_products(Node **head);

#endif
