#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
    struct node *rep;
};

struct node *head[20];
int count = 0;

// Find the representative of a set
struct node *findset(int x) {
    int i;
    struct node *t;
    for (i = 0; i < count; i++) {
        t = head[i];
        if (t->data == x)
            return t->rep;
    }
    return NULL;
}

// Create a new set
void makeset(int x) {
    if (findset(x) != NULL) {
        printf("Element already exists\n");
        return;
    }
    struct node *n = malloc(sizeof(struct node));
    n->data = x;
    n->next = NULL;
    n->rep = n;
    head[count++] = n;
    printf("Set created successfully\n");
}

// Union of two sets
void unionset(int a, int b) {
    struct node *s1, *s2, *t;
    s1 = findset(a);
    s2 = findset(b);

    if (s1 == NULL || s2 == NULL) {
        printf("Element not found\n");
        return;
    }
    if (s1 == s2) {
        printf("Both belong to same set\n");
        return;
    }

    t = s2;
    while (t != NULL) {
        t->rep = s1;
        t = t->next;
    }

    t = s1;
    while (t->next != NULL)
        t = t->next;
    t->next = s2;
    printf("Union successful\n");
}

// Display set
void display(int x) {
    struct node *r, *t;
    r = findset(x);
    if (r == NULL) {
        printf("Element not found\n");
        return;
    }
    printf("\nSet members containing %d: ", x);
    for (t = r; t != NULL; t = t->next)
        printf("%d ", t->data);
    printf("\n");
}

int main() {
    int opt, a, b;
    do {
        printf("\n1.MakeSet\n2.FindSet\n3.UnionSet\n4.Display\n5.Exit");
        printf("\nEnter your option: ");
        scanf("%d", &opt);

        switch (opt) {
            case 1:
                printf("Enter the data: ");
                scanf("%d", &a);
                makeset(a);
                break;
            case 2:
                printf("Enter set value: ");
                scanf("%d", &a);
                if (findset(a) != NULL)
                    printf("Set found. Representative = %d\n", findset(a)->data);
                else
                    printf("Element not found\n");
                break;
            case 3:
                printf("Enter first data: ");
                scanf("%d", &a);
                printf("Enter second data: ");
                scanf("%d", &b);
                unionset(a, b);
                break;
            case 4:
                printf("Enter the data: ");
                scanf("%d", &a);
                display(a);
                break;
            case 5:
                printf("Exiting....\n");
                break;
            default:
                printf("Invalid option\n");
        }
    } while (opt != 5);

    return 0;
}

