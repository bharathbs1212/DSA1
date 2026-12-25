
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
};

struct node* create(int x)
{
    struct node *temp = malloc(sizeof(struct node));
    temp->data = x;
    temp->left = temp->right = NULL;
    return temp;
}

void levelorder(struct node *root)
{
    struct node *q[100];
    int front = 0, rear = 0;

    if (root == NULL)
        return;

    q[rear++] = root;

    while (front < rear)
    {
        struct node *temp = q[front++];
        printf("%d ", temp->data);

        if (temp->left != NULL)
            q[rear++] = temp->left;

        if (temp->right != NULL)
            q[rear++] = temp->right;
    }
}

int main()
{
    struct node *root = create(1);

    root->left = create(2);
    root->right = create(3);
    root->left->left = create(4);
    root->left->right = create(5);

    printf("Level Order Traversal: ");
    levelorder(root);

    return 0;
}
