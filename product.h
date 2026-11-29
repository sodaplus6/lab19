#ifndef PRODUCT_H
#define PRODUCT_H

typedef struct {
    char name[50];
    float price;
    int quantity;
    int shelf_life;
    char brand[30];
} Product;

typedef struct {
    Product *data;
    int size;
} Database;

void init_db(Database *db);
void free_db(Database *db);
void load_db(Database *db);
void save_db(Database *db);
void print_all(Database *db);
void add_product(Database *db);
void delete_product(Database *db);
void edit_product(Database *db);
void search_products(Database *db);
void add_default_products(Database *db);

#endif
