
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node
{
    int data;
    struct Node *left, *right;
};

struct Node *createNode(int x)
{
    struct Node *newNode = malloc(sizeof(struct Node));

    if (newNode == NULL)
        exit(1);

    newNode->data = x;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

struct Node *queue[MAX];
int front = 0, rear = -1;

void enqueue(struct Node *node)
{
    queue[++rear] = node;
}

struct Node *dequeue()
{
    return queue[front++];
}

struct Node *insert(struct Node *root, int x)
{
    struct Node *newNode = createNode(x);

    if (root == NULL)
        return newNode;

    front = 0;
    rear = -1;

    enqueue(root);

    while (front <= rear)
    {
        struct Node *temp = dequeue();

        if (temp->left == NULL)
        {
            temp->left = newNode;
            return root;
        }
        else
            enqueue(temp->left);

        if (temp->right == NULL)
        {
            temp->right = newNode;
            return root;
        }
        else
            enqueue(temp->right);
    }

    return root;
}

void levelOrder(struct Node *root)
{
    struct Node *temp;

    if (root == NULL)
        return;

    front = 0;
    rear = -1;

    enqueue(root);

    printf("Level Order Traversal: ");

    while (front <= rear)
    {
        temp = dequeue();
        printf("%d ", temp->data);

        if (temp->left != NULL)
            enqueue(temp->left);

        if (temp->right != NULL)
            enqueue(temp->right);
    }
}

int main()
{
    struct Node *root = NULL;
    int n, x, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter elements: ");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &x);
        root = insert(root, x);
    }

    levelOrder(root);

    return 0;
}
