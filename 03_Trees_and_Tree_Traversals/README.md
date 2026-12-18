```markdown
# Tree Programs in C

This repository contains C implementations demonstrating **Binary Tree** data structures: a **Binary Search Tree (BST)** with depth-first traversals (`Inorder`, `Preorder`, `Postorder`) and a **Binary Tree** with level-order insertion and **Level Order Traversal** (Breadth-First Search).

---

## Program 1: Binary Search Tree (BST) Insertion and Traversals

### Problem Statement
Write a C program to construct a **Binary Search Tree (BST)** by inserting `n` integer elements provided by the user. Once constructed, perform and display the three standard depth-first tree traversals:
1. **Inorder Traversal** (`Left -> Root -> Right`) — Outputs elements in sorted ascending order.
2. **Preorder Traversal** (`Root -> Left -> Right`)
3. **Postorder Traversal** (`Left -> Right -> Root`)

---

### Algorithm
1. **Start** the program.
2. Define a `struct Node` containing an integer `data` and two pointers: `left` and `right`.
3. Define `createNode(int x)`:
   - Allocate memory for a new node using `malloc`.
   - Set `newNode->data = x`, `newNode->left = NULL`, and `newNode->right = NULL`.
   - Return `newNode`.
4. Define `insert(struct Node *root, int x)`:
   - If `root == NULL`, return `createNode(x)`.
   - If `x < root->data`, recursively insert into `root->left`.
   - Else if `x > root->data`, recursively insert into `root->right`.
   - Return `root` (duplicate values are ignored).
5. Define `inorder(struct Node *root)`:
   - If `root != NULL`: traverse `root->left`, print `root->data`, traverse `root->right`.
6. Define `preorder(struct Node *root)`:
   - If `root != NULL`: print `root->data`, traverse `root->left`, traverse `root->right`.
7. Define `postorder(struct Node *root)`:
   - If `root != NULL`: traverse `root->left`, traverse `root->right`, print `root->data`.
8. In `main()`:
   - Initialize `root = NULL`.
   - Read the number of nodes `n`.
   - Read `n` elements in a loop and insert each into the BST using `root = insert(root, x)`.
   - Call `inorder(root)`, `preorder(root)`, and `postorder(root)` to display the traversals.
9. **End** the program.

---

### Source Code
```c
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
};

struct Node* createNode(int x)
{
    struct Node *newNode;
    newNode = malloc(sizeof(struct Node));

    newNode->data = x;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

struct Node* insert(struct Node *root, int x)
{
    if (root == NULL)
        return createNode(x);

    if (x < root->data)
        root->left = insert(root->left, x);
    else if (x > root->data)
        root->right = insert(root->right, x);

    return root;
}

void inorder(struct Node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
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

void postorder(struct Node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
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

    printf("\nInorder Traversal: ");
    inorder(root);

    printf("\nPreorder Traversal: ");
    preorder(root);

    printf("\nPostorder Traversal: ");
    postorder(root);

    return 0;
}
```

---

### Sample Input / Output

```text
Enter number of nodes: 5
Enter elements: 50 30 70 20 40

Inorder Traversal: 20 30 40 50 70 
Preorder Traversal: 50 30 20 40 70 
Postorder Traversal: 20 40 30 70 50 
```

---

### Test Cases

| Test Case # | Number of Nodes (`n`) | Input Elements | Expected Inorder | Expected Preorder | Expected Postorder | Notes |
| :---: | :---: | :--- | :--- | :--- | :--- | :--- |
| **1** | `5` | `50 30 70 20 40` | `20 30 40 50 70` | `50 30 20 40 70` | `20 40 30 70 50` | Standard balanced BST |
| **2** | `1` | `10` | `10` | `10` | `10` | Single-node tree |
| **3** | `0` | *(none)* | *(empty)* | *(empty)* | *(empty)* | Empty tree edge case |
| **4** | `4` | `10 20 30 40` | `10 20 30 40` | `10 20 30 40` | `40 30 20 10` | Right-skewed BST |
| **5** | `4` | `50 30 30 70` | `30 50 70` | `50 30 70` | `30 70 50` | Duplicate (`30`) ignored |

---

### Time and Space Complexity Analysis

Let **$n$** be the number of nodes in the BST and **$h$** be the height of the tree.

* **Time Complexity:**
  * `insert()` (single element): **$O(\log n)$** on average for a balanced tree; **$O(n)$** in the worst case (skewed tree).
  * Constructing the entire BST: **$O(n \log n)$** on average; **$O(n^2)$** in the worst case.
  * `inorder()`, `preorder()`, `postorder()`: **$O(n)$** each — every node is visited once.
* **Space Complexity:** **$O(n)$**
  * **$O(n)$** heap space to store the $n$ nodes.
  * **$O(h)$** auxiliary call-stack space for recursion ($O(\log n)$ balanced, $O(n)$ skewed).

---

## Program 2: Binary Tree Level Order Insertion and Traversal

### Problem Statement
Write a C program to build a **Binary Tree** by inserting `n` integer elements in **level order** (top-to-bottom, left-to-right) using a queue. After constructing the tree, display all nodes using **Level Order Traversal** (Breadth-First Search).

---

### Algorithm
1. **Start** the program.
2. Define `MAX = 100` and `struct Node` with integer `data` and pointers `left`, `right`.
3. Define `createNode(int x)`:
   - Allocate memory using `malloc`. If allocation fails (`NULL`), exit the program.
   - Set `newNode->data = x`, `newNode->left = NULL`, `newNode->right = NULL`, and return `newNode`.
4. Declare a global array-based queue `struct Node *queue[MAX]` with `front = 0` and `rear = -1`, along with `enqueue(node)` and `dequeue()`.
5. Define `insert(struct Node *root, int x)`:
   - Create `newNode = createNode(x)`. If `root == NULL`, return `newNode`.
   - Reset `front = 0`, `rear = -1` and enqueue `root`.
   - While `front <= rear`:
     - Dequeue `temp`.
     - If `temp->left == NULL`, attach `newNode` as `temp->left` and return `root`. Else enqueue `temp->left`.
     - If `temp->right == NULL`, attach `newNode` as `temp->right` and return `root`. Else enqueue `temp->right`.
6. Define `levelOrder(struct Node *root)`:
   - If `root == NULL`, return.
   - Reset `front = 0`, `rear = -1` and enqueue `root`.
   - Print `"Level Order Traversal: "`.
   - While `front <= rear`:
     - Dequeue `temp` and print `temp->data`.
     - If `temp->left != NULL`, enqueue `temp->left`.
     - If `temp->right != NULL`, enqueue `temp->right`.
7. In `main()`:
   - Initialize `root = NULL`.
   - Read the number of nodes `n`.
   - Read `n` elements in a loop and insert each using `root = insert(root, x)`.
   - Call `levelOrder(root)` to display the tree.
8. **End** the program.

---

### Source Code
```c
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
```

---

### Sample Input / Output

```text
Enter number of nodes: 5
Enter elements: 10 20 30 40 50
Level Order Traversal: 10 20 30 40 50 
```

---

### Test Cases

| Test Case # | Number of Nodes (`n`) | Input Elements | Expected Level Order Output | Notes |
| :---: | :---: | :--- | :--- | :--- |
| **1** | `5` | `10 20 30 40 50` | `Level Order Traversal: 10 20 30 40 50` | Standard complete binary tree |
| **2** | `1` | `42` | `Level Order Traversal: 42` | Single-node tree |
| **3** | `0` | *(none)* | *(empty output)* | Empty tree edge case (`root == NULL`) |
| **4** | `6` | `1 2 3 4 5 6` | `Level Order Traversal: 1 2 3 4 5 6` | Verifies left-to-right insertion |
| **5** | `4` | `5 5 10 10` | `Level Order Traversal: 5 5 10 10` | Duplicates are allowed |

---

### Time and Space Complexity Analysis

Let **$n$** be the number of nodes in the binary tree (where $n \le \text{MAX}$).

* **Time Complexity:**
  * `insert()` (single element): **$O(n)$** — Uses a queue to scan for the first available `left` or `right` slot.
  * Constructing the entire tree: **$O(n^2)$** — Calls `insert()` $n$ times.
  * `levelOrder()`: **$O(n)$** — Visits each node exactly once.
* **Space Complexity:** **$O(n)$** *(or **$O(\text{MAX})$** fixed queue size)*
  * **$O(n)$** heap space to store the $n$ tree nodes.
  * Fixed-size pointer queue `queue[MAX]` of size `100` used for level-order insertion and traversal.

```