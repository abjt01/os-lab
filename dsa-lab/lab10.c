#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    struct node *left, *right;
    int ht;
} node;

node *insert(node *, int);
node *Delete(node *, int);

void preorder(node *);
void inorder(node *);

int height(node *);
int BF(node *);

node *rotateright(node *);
node *rotateleft(node *);

node *RR(node *);
node *LL(node *);
node *LR(node *);
node *RL(node *);

int main()
{
    node *root = NULL;
    int x, n, i, op;

    do
    {
        printf("\n");
        printf("\n1) Create the AVL Tree");
        printf("\n2) Insert Element into the AVL Tree");
        printf("\n3) Delete Element from the AVL Tree");
        printf("\n4) Print the AVL Tree");
        printf("\n5) Quit");
        printf("\nEnter Your Choice: ");
        scanf("%d", &op);

        switch (op)
        {
        case 1:
            printf("\nEnter Total Number of Elements in the AVL Tree: ");
            scanf("%d", &n);

            printf("\nEnter AVL Tree Elements: ");
            root = NULL;

            for (i = 0; i < n; i++)
            {
                scanf("%d", &x);
                root = insert(root, x);
            }
            break;

        case 2:
            printf("\nEnter an Element to Insert in the AVL Tree: ");
            scanf("%d", &x);
            root = insert(root, x);
            break;

        case 3:
            printf("\nEnter an Element to Delete from the AVL Tree: ");
            scanf("%d", &x);
            root = Delete(root, x);
            break;

        case 4:
            printf("\nPreorder Sequence of the AVL Tree:\n");
            preorder(root);
            printf("\n\nInorder Sequence of the AVL Tree:\n");
            inorder(root);
            printf("\n");
            break;

        case 5:
            break;

        default:
            printf("\nInvalid choice!");
        }

    } while (op != 5);

    return 0;
}

node *insert(node *T, int x)
{
    if (T == NULL)
    {
        T = (node *)malloc(sizeof(node));
        T->data = x;
        T->left = NULL;
        T->right = NULL;
        T->ht = 0;
        return T;
    }

    if (x > T->data)
    {
        T->right = insert(T->right, x);

        if (BF(T) == -2)
        {
            if (x > T->right->data)
                T = RR(T);
            else
                T = RL(T);
        }
    }
    else if (x < T->data)
    {
        T->left = insert(T->left, x);

        if (BF(T) == 2)
        {
            if (x < T->left->data)
                T = LL(T);
            else
                T = LR(T);
        }
    }
    // if x == T->data (duplicate), do nothing

    T->ht = height(T);
    return T;
}

node *Delete(node *T, int x)
{
    node *p;

    if (T == NULL)
        return NULL;

    if (x > T->data)
    {
        T->right = Delete(T->right, x);

        if (BF(T) == 2)
        {
            if (BF(T->left) >= 0)
                T = LL(T);
            else
                T = LR(T);
        }
    }
    else if (x < T->data)
    {
        T->left = Delete(T->left, x);

        if (BF(T) == -2)
        {
            if (BF(T->right) <= 0)
                T = RR(T);
            else
                T = RL(T);
        }
    }
    else
    {
        // node found
        if (T->right != NULL)
        {
            // find inorder successor
            p = T->right;
            while (p->left != NULL)
                p = p->left;

            T->data = p->data;
            T->right = Delete(T->right, p->data);

            if (BF(T) == 2)
            {
                if (BF(T->left) >= 0)
                    T = LL(T);
                else
                    T = LR(T);
            }
        }
        else
        {
            node *leftChild = T->left;
            free(T);
            return leftChild;
        }
    }

    T->ht = height(T);
    return T;
}

int height(node *T)
{
    int lh, rh;

    if (T == NULL)
        return 0;

    if (T->left == NULL)
        lh = 0;
    else
        lh = 1 + T->left->ht;

    if (T->right == NULL)
        rh = 0;
    else
        rh = 1 + T->right->ht;

    return (lh > rh) ? lh : rh;
}

int BF(node *T)
{
    int lh, rh;

    if (T == NULL)
        return 0;

    if (T->left == NULL)
        lh = 0;
    else
        lh = 1 + T->left->ht;

    if (T->right == NULL)
        rh = 0;
    else
        rh = 1 + T->right->ht;

    return (lh - rh);
}

node *rotateright(node *x)
{
    node *y = x->left;
    x->left = y->right;
    y->right = x;

    x->ht = height(x);
    y->ht = height(y);

    return y;
}

node *rotateleft(node *x)
{
    node *y = x->right;
    x->right = y->left;
    y->left = x;

    x->ht = height(x);
    y->ht = height(y);

    return y;
}

node *RR(node *T)
{
    return rotateleft(T);
}

node *LL(node *T)
{
    return rotateright(T);
}

node *LR(node *T)
{
    T->left = rotateleft(T->left);
    return rotateright(T);
}

node *RL(node *T)
{
    T->right = rotateright(T->right);
    return rotateleft(T);
}

void preorder(node *T)
{
    if (T != NULL)
    {
        printf(" %d(Bf=%d)", T->data, BF(T));
        preorder(T->left);
        preorder(T->right);
    }
}

void inorder(node *T)
{
    if (T != NULL)
    {
        inorder(T->left);
        printf(" %d(Bf=%d)", T->data, BF(T));
        inorder(T->right);
    }
}
