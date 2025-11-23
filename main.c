#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>  
#include <io.h>      
//definir limite de valores de nodos
#define TITLE_LEN 100
#define AUTHOR_LEN 100
#define ISBN_LEN 32

 
//Funcion de los libros
typedef struct {
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    char isbn[ISBN_LEN];
} Book;
//estructura de arbol binario con un libro como nodo y dos punteros a menor y mayor
typedef struct BSTNode {
    Book book;
    struct BSTNode *left;
    struct BSTNode *right;
}
 BSTNode;
//declaracion de funciones
BSTNode* insert_in_bst(BSTNode*, Book);
BSTNode* insert_in_bst_and_save(BSTNode*, Book);
Book load_from_file(const char*);
void save_to_folder(Book);

//Funcion para leer en archivos

void read_line(char *buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}
//Funcion para imprimir libros
void print_book(const Book *b) {
    printf("Titulo: %s\nAutor: %s\nISBN: %s\n", b->title, b->author, b->isbn);
}

//Funcion para crear nodos 

BSTNode* create_node(Book b) {
    BSTNode *n = malloc(sizeof(BSTNode));
    n->book = b;
    n->left = n->right = NULL;
    return n;
}
// Funcion para insertar libros en el arbol
BSTNode* insert_in_bst(BSTNode *root, Book b) {
    if (!root) return create_node(b);

    int cmp = strcmp(b.isbn, root->book.isbn);

    if (cmp < 0)
        root->left = insert_in_bst(root->left, b);
    else if (cmp > 0)
        root->right = insert_in_bst(root->right, b);
    else {
        printf("ISBN %s ya existe. Actualizando...\n", b.isbn);
        strcpy(root->book.title, b.title);
        strcpy(root->book.author, b.author);
    }
    return root;
}

//Funcion para buscar libros
BSTNode* search_bst(BSTNode *root, const char *isbn) {
    while (root) {
        int cmp = strcmp(isbn, root->book.isbn);
        if (cmp == 0) {
            print_book(&root->book);
            return root;
        }
        root = (cmp < 0) ? root->left : root->right;
    }
    return NULL;
}

//Funcion para encontrar el nodo minimo 
BSTNode* find_min(BSTNode *root) {
    while (root->left)
        root = root->left;
    return root;
}


BSTNode* delete_bst(BSTNode *root, const char *isbn, int *deleted) {
    if (!root) return NULL;

    int cmp = strcmp(isbn, root->book.isbn);

    if (cmp < 0) 
        root->left = delete_bst(root->left, isbn, deleted);

    else if (cmp > 0)
        root->right = delete_bst(root->right, isbn, deleted);

    else {
        *deleted = 1;

        if (!root->left) {
            BSTNode *r = root->right;
            free(root);
            return r;
        } 
        else if (!root->right) {
            BSTNode *l = root->left;
            free(root);
            return l;
        }

        BSTNode *min = find_min(root->right);
        root->book = min->book;
        root->right = delete_bst(root->right, min->book.isbn, deleted);
    }
    return root;
}


//Funciones de orden
void inorder(BSTNode *root) {
    if (!root) return;
    inorder(root->left);
    print_book(&root->book);
    printf("-----------\n");
    inorder(root->right);
}

void preorder(BSTNode *root) {
    if (!root) return;
    print_book(&root->book);
    printf("-----------\n");
    preorder(root->left);
    preorder(root->right);
}

void postorder(BSTNode *root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    print_book(&root->book);
    printf("-----------\n");
}


//Funcion para guardar en folder libro
void save_to_folder(Book b) {
    _mkdir("libros");

    char path[260];
    sprintf(path, "libros\\%s.txt", b.isbn);

    FILE *f = fopen(path, "w");
    if (!f) return;

    fprintf(f, "%s\n%s\n%s\n", b.title, b.author, b.isbn);

    fclose(f);
}

//Funcion para insertar y guardar libros
BSTNode* insert_in_bst_and_save(BSTNode *root, Book b) {
    save_to_folder(b);
    return insert_in_bst(root, b);
}

//Funcion para cargar un libro de folder libro
Book load_from_file(const char *path) {
    Book b = {"", "", ""};
    FILE *f = fopen(path, "r");
    if (!f) return b;

    fgets(b.title, TITLE_LEN, f);
    fgets(b.author, AUTHOR_LEN, f);
    fgets(b.isbn, ISBN_LEN, f);

    b.title[strcspn(b.title, "\n")] = 0;
    b.author[strcspn(b.author, "\n")] = 0;
    b.isbn[strcspn(b.isbn, "\n")] = 0;

    fclose(f);
    return b;
}

//Funcion para cargar todo los libros del folder libros 
void load_folder(BSTNode **root) {
    _mkdir("libros");

    struct _finddata_t info;
    intptr_t handle = _findfirst("libros\\*.txt", &info);

    if (handle == -1) {
        printf("No hay archivos en /libros\n");
        return;
    }

    do {
        char fullpath[260];
        sprintf(fullpath, "libros\\%s", info.name);

        Book b = load_from_file(fullpath);

        if (strlen(b.isbn) > 0)
            *root = insert_in_bst(*root, b);

    } while (_findnext(handle, &info) == 0);

    _findclose(handle);

    printf("Libros cargados desde carpeta.\n");
}


//Main
int main() {
    BSTNode *root = NULL;
    int op;
    char input[256];

    _mkdir("libros");
    load_folder(&root);

    while (1) {
        printf("\n=== Biblioteca (BST) ===\n");
        printf("1) Insertar libro\n");
        printf("2) Buscar por ISBN\n");
        printf("3) Eliminar libro\n");
        printf("4) Recorridos (inorder, preorder, postorder)\n");
        printf("5) Salir\n");
        printf("Ingrese numero: ");

        read_line(input, 256);
        op = atoi(input);

        if (op == 1) {
            Book b;
            printf("Titulo: "); read_line(b.title, TITLE_LEN);
            printf("Autor : "); read_line(b.author, AUTHOR_LEN);
            printf("ISBN  : "); read_line(b.isbn, ISBN_LEN);
            root = insert_in_bst_and_save(root, b);
        }
        else if (op == 2) {
            char isbn[ISBN_LEN];
            printf("ISBN a buscar: "); read_line(isbn, ISBN_LEN);
            BSTNode *res = search_bst(root, isbn);
            if (!res) printf("No encontrado.\n");
        }
else if (op == 3) {
    char isbn[ISBN_LEN];
    printf("ISBN a eliminar: "); 
    read_line(isbn, ISBN_LEN);

    int deleted = 0;
    root = delete_bst(root, isbn, &deleted);

    if (deleted) {
        char path[260];
        sprintf(path, "libros\\%s.txt", isbn);

        if (remove(path) == 0)
            printf("Archivo eliminado.\n");
        else
            printf("No se pudo eliminar el archivo\n");
    } 
    else {
        printf("No encontrado.\n");
    }
}
        else if (op == 4) {
            printf("\nINORDER \n");
            inorder(root);

            printf("\nPREORDER\n");
            preorder(root);

            printf("\nPOSTORDER\n");
            postorder(root);
        }
        else if (op == 5) break;
    }

    return 0;
}