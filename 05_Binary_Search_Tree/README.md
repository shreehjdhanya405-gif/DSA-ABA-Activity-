```markdown
# Binary Search Tree (BST) Programs in C

This repository contains C implementations demonstrating core operations on a **Binary Search Tree (BST)**: node deletion (handling leaf, single-child, and two-child cases) and standard depth-first traversals (`Inorder`, `Preorder`, `Postorder`).

---

## Program 1: Binary Search Tree (BST) Deletion

### Problem Statement
Write a C program to construct a **Binary Search Tree (BST)** by inserting `n` integer elements provided by the user. Then read a target key from the user, delete the corresponding node from the BST while preserving the BST property across all three deletion cases (leaf node, node with one child, and node with two children using the inorder successor), and display the resulting tree using **Inorder Traversal**.

---

### Algorithm
1. **Start** the program.
2. Define a `struct Node` containing an integer `data` and two pointers: `left` and `right`.
3. Define `insert(struct Node *root, int x)`:
   - If `root == NULL`, allocate a new node `p`, set `p->data = x`, `p->left = p->right = NULL`, and return `p`.
   - If `x < root->data`, recursively insert into `root->left`.
   - Else if `x > root->data`, recursively insert into `root->right`.
   - Return `root` (duplicate values are ignored).
4. Define `minNode(struct Node *root)` to find the inorder successor (leftmost node in a subtree):
   - While `root->left != NULL`, move `root = root->left`.
   - Return `root`.
5. Define `deleteNode(struct Node *root, int key)`:
   - If `root == NULL`, return `NULL`.
   - If `key < root->data`, recursively delete from `root->left`.
   - Else if `key > root->data`, recursively delete from `root->right`.
   - Else (node found):
     - If `root->left == NULL`, store `temp = root->right`, `free(root)`, and return `temp`.
     - Else if `root->right == NULL`, store `temp = root->left`, `free(root)`, and return `temp`.
     - Otherwise (two children): find `temp = minNode(root->right)`, copy `root->data = temp->data`, and recursively delete `temp->data` from `root->right`.
   - Return `root`.
6. Define `inorder(struct Node *root)`:
   - If `root != NULL`: traverse `root->left`, print `root->data`, traverse `root->right`.
7. In `main()`:
   - Initialize `root = NULL`.
   - Read the number of nodes `n` and insert `n` integers using `root = insert(root, x)`.
   - Read the element `key` to delete and call `root = deleteNode(root, key)`.
   - Print `"Inorder after deletion: "` and call `inorder(root)`.
8. **End** the program.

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

struct Node *insert(struct Node *root, int x)
{
    if (root == NULL)
    {
        struct Node *p = malloc(sizeof(struct Node));
        p->data = x;
        p->left = p->right = NULL;
        return p;
    }

    if (x < root->data)
        root->left = insert(root->left, x);
    else if (x > root->data)
        root->right = insert(root->right, x);

    return root;
}

struct Node *minNode(struct Node *root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

struct Node *deleteNode(struct Node *root, int key)
{
    struct Node *temp;

    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else
    {
        if (root->left == NULL)
        {
            temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL)
        {
            temp = root->left;
            free(root);
            return temp;
        }

        temp = minNode(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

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

int main()
{
    struct Node *root = NULL;
    int n, x, key, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter elements: ");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &x);
        root = insert(root, x);
    }

    printf("Enter element to delete: ");
    scanf("%d", &key);

    root = deleteNode(root, key);

    printf("Inorder after deletion: ");
    inorder(root);

    return 0;
}
```

---

### Sample Input / Output

```text
Enter number of nodes: 5
Enter elements: 50 30 70 20 40
Enter element to delete: 30
Inorder after deletion: 20 40 50 70 
```

---

### Test Cases

| Test Case # | Number of Nodes (`n`) | Input Elements | Key to Delete | Expected Output | Notes |
| :---: | :---: | :--- | :---: | :--- | :--- |
| **1** | `5` | `50 30 70 20 40` | `20` | `Inorder after deletion: 30 40 50 70` | Deleting a leaf node |
| **2** | `5` | `50 30 70 20 40` | `30` | `Inorder after deletion: 20 40 50 70` | Deleting a node with two children |
| **3** | `5` | `50 30 70 20 40` | `50` | `Inorder after deletion: 20 30 40 70` | Deleting the root node |
| **4** | `4` | `50 30 70 60` | `70` | `Inorder after deletion: 30 50 60` | Deleting a node with one child |
| **5** | `4` | `50 30 70 60` | `99` | `Inorder after deletion: 30 50 60 70` | Key not found in BST |
| **6** | `1` | `10` | `10` | `Inorder after deletion: ` | Deleting the only node |

---

### Time and Space Complexity Analysis

Let **$n$** be the number of nodes in the BST and **$h$** be the height of the tree.

* **Time Complexity:**
  * `insert()` (single element): **$O(\log n)$** on average for a balanced tree; **$O(n)$** in the worst case (skewed tree).
  * `deleteNode()`: **$O(\log n)$** on average; **$O(n)$** in the worst case (skewed tree).
  * `inorder()`: **$O(n)$** — visits every remaining node once.
* **Space Complexity:** **$O(n)$**
  * **$O(n)$** heap space to store the nodes.
  * **$O(h)$** auxiliary call-stack space for recursion ($O(\log n)$ balanced, $O(n)$ skewed).

---

## Program 2: Binary Search Tree (BST) Insertion and Traversals

### Problem Statement
Write a C program to construct a **Binary Search Tree (BST)** by inserting `n` integer elements provided by the user. Once constructed, perform and display the three standard depth-first traversals:
1. **Inorder Traversal** (`Left -> Root -> Right`) — outputs elements in ascending order.
2. **Preorder Traversal** (`Root -> Left -> Right`)
3. **Postorder Traversal** (`Left -> Right -> Root`)

---

### Algorithm
1. **Start** the program.
2. Define a `struct Node` containing an integer `data` and two pointers: `left` and `right`.
3. Define `create(int x)`:
   - Allocate memory for a new node using `malloc`.
   - Set `p->data = x` and `p->left = p->right = NULL`.
   - Return `p`.
4. Define `insert(struct Node *root, int x)`:
   - If `root == NULL`, return `create(x)`.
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
   - Read the number of nodes `n` and insert `n` integers using `root = insert(root, x)`.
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

struct Node *create(int x)
{
    struct Node *p = malloc(sizeof(struct Node));
    p->data = x;
    p->left = p->right = NULL;
    return p;
}

struct Node *insert(struct Node *root, int x)
{
    if (root == NULL)
        return create(x);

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

    printf("Inorder: ");
    inorder(root);

    printf("\nPreorder: ");
    preorder(root);

    printf("\nPostorder: ");
    postorder(root);

    return 0;
}
```

---

### Sample Input / Output

```text
Enter number of nodes: 5
Enter elements: 50 30 70 20 40
Inorder: 20 30 40 50 70 
Preorder: 50 30 20 40 70 
Postorder: 20 40 30 70 50 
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

```