
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data, npl;
    struct node *left, *right;
};

int getNPL(struct node *p)
{
    return p == NULL ? -1 : p->npl;
}

struct node* merge(struct node *h1, struct node *h2)
{
    struct node *temp;

    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    if (h1->data > h2->data)
    {
        temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = merge(h1->right, h2);

    if (getNPL(h1->left) < getNPL(h1->right))
    {
        temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = getNPL(h1->right) + 1;

    return h1;
}

struct node* insert(struct node *root, int x)
{
    struct node *temp = malloc(sizeof(struct node));

    temp->data = x;
    temp->npl = 0;
    temp->left = temp->right = NULL;

    return merge(root, temp);
}

struct node* deleteMin(struct node *root)
{
    struct node *temp;

    if (root == NULL)
    {
        printf("Heap is empty\n");
        return NULL;
    }

    printf("Deleted minimum: %d\n", root->data);

    temp = merge(root->left, root->right);
    free(root);

    return temp;
}

void preorder(struct node *root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

int main()
{
    struct node *root = NULL;
    int n, x, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        scanf("%d", &x);
        root = insert(root, x);
    }

    printf("\nBefore deletion: ");
    preorder(root);

    root = deleteMin(root);

    printf("\nAfter deletion: ");
    preorder(root);

    return 0;
}