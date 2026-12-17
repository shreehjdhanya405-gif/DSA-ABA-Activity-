
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node *root = NULL;

void insert(int key)
{
    struct Node *ptr = root, *par = NULL, *temp;

    while (ptr != NULL)
    {
        if (key == ptr->data)
        {
            printf("Duplicate key\n");
            return;
        }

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

    temp = malloc(sizeof(struct Node));
    temp->data = key;
    temp->lthread = temp->rthread = 1;

    if (par == NULL)
    {
        root = temp;
        temp->left = temp->right = NULL;
    }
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
}

void inorder()
{
    struct Node *ptr = root;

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
    int n, x, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter elements: ");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &x);
        insert(x);
    }

    printf("Inorder Traversal: ");
    inorder();

    return 0;
}
