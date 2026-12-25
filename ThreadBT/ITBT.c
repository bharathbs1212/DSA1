
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

struct node* create(int x)
{
    struct node *temp = malloc(sizeof(struct node));
    temp->data = x;
    temp->left = temp->right = NULL;
    temp->lthread = temp->rthread = 1;
    return temp;
}

struct node* insert(struct node *root, int key)
{
    struct node *ptr = root, *par = NULL;

    while (ptr != NULL)
    {
        if (key == ptr->data)
            return root;

        par = ptr;

        if (key < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    struct node *temp = create(key);

    if (par == NULL)
        root = temp;
    else if (key < par->data)
    {
        temp->left = par->left;
        temp->right = par;
        par->lthread = 0;
        par->left = temp;
    }
    else
    {
        temp->right = par->right;
        temp->left = par;
        par->rthread = 0;
        par->right = temp;
    }

    return root;
}

void inorder(struct node *root)
{
    struct node *ptr = root;

    if (ptr == NULL)
        return;

    while (ptr->lthread == 0)
        ptr = ptr->left;

    while (ptr != NULL)
    {
        printf("%d ", ptr->data);

        if (ptr->rthread == 1)
            ptr = ptr->right;
        else
        {
            ptr = ptr->right;
            while (ptr->lthread == 0)
                ptr = ptr->left;
        }
    }
}

int main()
{
    struct node *root = NULL;
    int n, x, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter value: ");
        scanf("%d", &x);
        root = insert(root, x);
    }

    printf("Inorder Threaded Traversal: ");
    inorder(root);

    return 0;
}
