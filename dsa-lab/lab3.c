#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 5

int s[MAX], stop;
int ele, st[MAX], sp, ch;

void push(int ele, int s[], int *stop)
{
    if (*stop >= MAX - 1)
        printf("stack overflow\n");
    else
        s[++(*stop)] = ele;
}

int pop(int s[], int *top)
{
    if (*top == -1)
    {
        printf("stack underflow (empty)\n");
        return 0;
    }
    else
        return s[(*top)--];
}

void palindrome(int ele, int st[])
{
    int rem, rev = 0, temp = ele, i = 0;

    sp = -1; // reset stack pointer for palindrome stack

    while (temp != 0)
    {
        rem = temp % 10;
        push(rem, st, &sp);
        temp = temp / 10;
    }

    while (sp != -1)
    {
        rev = rev + (pop(st, &sp) * (int)pow(10, i++));
    }

    if (ele == rev)
        printf("palindrome\n");
    else
        printf("not a palindrome\n");
}

void display(int s[], int *stop)
{
    int i;

    if (*stop == -1)
        printf("stack is empty\n");
    else
    {
        for (i = *stop; i > -1; i--)
            printf("%d\n", s[i]);
    }
}

int main()
{
    stop = -1;
    sp = -1;

    while (1)
    {
        printf("\nEnter the choice:\n");
        printf("1. Insert an element into the STACK\n");
        printf("2. Delete an element from the STACK\n");
        printf("3. Check whether an element is palindrome or not\n");
        printf("4. Display the status of the STACK\n");
        printf("5. Exit\n");

        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            printf("Enter the element to be inserted into STACK: ");
            scanf("%d", &ele);
            push(ele, s, &stop);
            break;

        case 2:
            ele = pop(s, &stop);
            if (ele != 0)
                printf("Element popped is %d\n", ele);
            break;

        case 3:
            printf("Enter the element to check palindrome: ");
            scanf("%d", &ele);
            palindrome(ele, st);
            break;

        case 4:
            printf("The status of the STACK:\n");
            display(s, &stop);
            break;

        case 5:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}
