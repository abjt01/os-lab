#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int a[MAX], pos, elem;
int n = 0;

void create();
void display();
void insert();
void deleteElement();

int main()
{
    int choice;

    while (1)
    {
        printf("\n\n~~~~MENU~~~~");
        printf("\n=>1. Create an array of N integers");
        printf("\n=>2. Display of array elements");
        printf("\n=>3. Insert ELEM at a given POS");
        printf("\n=>4. Delete an element at a given POS");
        printf("\n=>5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            create();
            break;

        case 2:
            display();
            break;

        case 3:
            insert();
            break;

        case 4:
            deleteElement();
            break;

        case 5:
            exit(0);

        default:
            printf("\nPlease enter a valid choice.");
        }
    }

    return 0;
}

void create()
{
    int i;

    printf("\nEnter the number of elements: ");
    scanf("%d", &n);

    if (n > MAX)
    {
        printf("\nMax size is %d, so only %d elements will be taken.", MAX, MAX);
        n = MAX;
    }

    printf("\nEnter the elements: ");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }
}

void display()
{
    int i;

    if (n == 0)
    {
        printf("\nNo elements to display");
        return;
    }

    printf("\nArray elements are: ");
    for (i = 0; i < n; i++)
    {
        printf("%d\t", a[i]);
    }
}

void insert()
{
    int i;

    if (n == MAX)
    {
        printf("\nArray is full. Insertion is not possible");
        return;
    }

    do
    {
        printf("\nEnter a valid position where element to be inserted (0 to %d): ", n);
        scanf("%d", &pos);
    } while (pos < 0 || pos > n);

    printf("\nEnter the value to be inserted: ");
    scanf("%d", &elem);

    for (i = n - 1; i >= pos; i--)
    {
        a[i + 1] = a[i];
    }

    a[pos] = elem;
    n = n + 1;

    display();
}

void deleteElement()
{
    int i;

    if (n == 0)
    {
        printf("\nArray is empty and no elements to delete");
        return;
    }

    do
    {
        printf("\nEnter a valid position from where element to be deleted (0 to %d): ", n - 1);
        scanf("%d", &pos);
    } while (pos < 0 || pos >= n);

    elem = a[pos];
    printf("\nDeleted element is: %d\n", elem);

    for (i = pos; i < n - 1; i++)
    {
        a[i] = a[i + 1];
    }

    n = n - 1;

    display();
}
