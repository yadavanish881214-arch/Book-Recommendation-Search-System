
#include <stdio.h>
#include <string.h>

struct Book {
    char name[50], genre[30];
    struct Book *next, *left, *right;
};

struct Book b[100];
struct Book *head = NULL, *root = NULL;
int count = 0;

struct Book* insert(struct Book *r, struct Book *n) {
    if (r == NULL) return n;

    if (strcmp(n->name, r->name) < 0)
        r->left = insert(r->left, n);
    else
        r->right = insert(r->right, n);

    return r;
}

int search(struct Book *r, char name[]) {
    if (r == NULL) return 0;
    if (strcmp(name, r->name) == 0) return 1;

    if (strcmp(name, r->name) < 0)
        return search(r->left, name);

    return search(r->right, name);
}

void add() {
    struct Book *n;

    if (count == 100) {
        printf("Storage Full!\n");
        return;
    }

    n = &b[count];

    printf("Enter Book Name: ");
    scanf(" %49[^\n]", n->name);

    if (search(root, n->name)) {
        printf("Already Exists!\n");
        return;
    }

    printf("Enter Genre: ");
    scanf(" %29[^\n]", n->genre);

    n->next = NULL;
    n->left = n->right = NULL;

    if (head == NULL) head = n;
    else {
        struct Book *t = head;
        while (t->next) t = t->next;
        t->next = n;
    }

    root = insert(root, n);
    count++;
    printf("Book Added!\n");
}

void display() {
    struct Book *t = head;

    while (t) {
        printf("%s - %s\n", t->name, t->genre);
        t = t->next;
    }
}

void recommend() {
    char g[30];
    int found = 0;
    struct Book *t = head;

    printf("Enter Genre: ");
    scanf(" %29[^\n]", g);

    while (t) {
        if (strcmp(t->genre, g) == 0) {
            printf("%s\n", t->name);
            found = 1;
        }
        t = t->next;
    }

    if (!found) printf("No Books Found!\n");
}

void sort() {
    struct Book *a[100], *t, *temp;
    int i, j, n = 0;

    for (t = head; t; t = t->next)
        a[n++] = t;

    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (strcmp(a[i]->name, a[j]->name) > 0) {
                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }

    for (i = 0; i < n; i++)
        printf("%s\n", a[i]->name);
}

int main() {
    int ch;
    char name[50];

    while (1) {
        printf("\n1.Add Book\n2.Display\n3.Search");
        printf("\n4.Recommend\n5.Sort\n6.Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: add(); break;
            case 2: display(); break;
            case 3:
                printf("Enter Name: ");
                scanf(" %49[^\n]", name);
                if (search(root, name))
                    printf("Book Found!\n");
                else
                    printf("Not Found!\n");
                break;
            case 4: recommend(); break;
            case 5: sort(); break;
            case 6: return 0;
            default: printf("Invalid Choice!\n");
        }
    }
}

