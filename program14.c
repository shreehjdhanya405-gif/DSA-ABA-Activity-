
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data, npl;
    struct Node *left, *right;
};

int npl(struct Node *p)
{
    return p == NULL ? -1 : p->npl;
}

struct Node *merge(struct Node *h1, struct Node *h2)
{
    struct Node *temp;

    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    if (h1->data > h2->data)
    {
        temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = merge(h1->right, h2);

    if (npl(h1->left) < npl(h1->right))
    {
        temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = npl(h1->right) + 1;

    return h1;
}

struct Node *insert(struct Node *root, int key)
{
    struct Node *node = malloc(sizeof(struct Node));

    if (node == NULL)
        exit(1);

    node->data = key;
    node->npl = 0;
    node->left = node->right = NULL;

    return merge(root, node);
}

struct Node *deleteMin(struct Node *root)
{
    struct Node *temp;

    if (root == NULL)
    {
        printf("Heap is Empty\n");
        return NULL;
    }

    printf("Deleted minimum: %d\n", root->data);

    temp = root;
    root = merge(root->left, root->right);

    free(temp);

    return root;
}

void preorder(struct Node *root)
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
    struct Node *root = NULL;
    int n, x, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &x);
        root = insert(root, x);
    }

    root = deleteMin(root);

    printf("Preorder after deletion: ");
    preorder(root);

    return 0;
}
