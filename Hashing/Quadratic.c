
#include <stdio.h>
#define SIZE 10

int hashTable[SIZE];

void insert(int key)
{
    int index = key % SIZE;
    int i, newIndex;

    for (i = 0; i < SIZE; i++)
    {
        newIndex = (index + i * i) % SIZE;

        if (hashTable[newIndex] == -1)
        {
            hashTable[newIndex] = key;
            printf("Inserted successfully\n");
            return;
        }
    }

    printf("Hash Table is Full\n");
}

void display()
{
    int i;

    for (i = 0; i < SIZE; i++)
        printf("%d -> %d\n", i, hashTable[i]);
}

int main()
{
    int i, n, key;

    for (i = 0; i < SIZE; i++)
        hashTable[i] = -1;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter key: ");
        scanf("%d", &key);
        insert(key);
    }

    printf("\nHash Table:\n");
    display();

    return 0;
}
