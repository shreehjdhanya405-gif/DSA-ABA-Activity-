```markdown
## Leftist Heap (Min-Heap) Implementation in C

### Problem Statement
Write a C program to implement a **Leftist Heap** (a mergeable min-heap binary tree) using **Null Path Length (`npl`)**. The program should read `n` integer elements from the user, insert them into the leftist heap using the `merge()` operation, delete the minimum element (root), and display the resulting heap using **Preorder Traversal**.

---

### Algorithm
1. **Start** the program.
2. Define a `struct Node` containing:
   - `int data` (node value)
   - `int npl` (Null Path Length: distance to the nearest node without two children)
   - `struct Node *left, *right`
3. Define `npl(struct Node *p)`:
   - Return `-1` if `p == NULL`; otherwise return `p->npl`.
4. Define `merge(struct Node *h1, struct Node *h2)`:
   - If `h1 == NULL`, return `h2`. If `h2 == NULL`, return `h1`.
   - Ensure `h1` holds the smaller root value: if `h1->data > h2->data`, swap `h1` and `h2`.
   - Recursively merge `h2` into `h1->right`: `h1->right = merge(h1->right, h2)`.
   - Maintain the **leftist property**: if `npl(h1->left) < npl(h1->right)`, swap `h1->left` and `h1->right`.
   - Update `h1->npl = npl(h1->right) + 1`.
   - Return `h1`.
5. Define `insert(struct Node *root, int key)`:
   - Allocate a new node with `data = key`, `npl = 0`, and `left = right = NULL`.
   - Exit with status `1` if memory allocation fails.
   - Return `merge(root, node)`.
6. Define `deleteMin(struct Node *root)`:
   - If `root == NULL`, print `"Heap is Empty"` and return `NULL`.
   - Print `root->data` as the deleted minimum element.
   - Save `temp = root`, set `root = merge(root->left, root->right)`, call `free(temp)`, and return `root`.
7. Define `preorder(struct Node *root)`:
   - If `root != NULL`: print `root->data`, traverse `root->left`, traverse `root->right`.
8. In `main()`:
   - Initialize `root = NULL`.
   - Read the number of elements `n` and insert `n` integers using `root = insert(root, x)`.
   - Call `root = deleteMin(root)`.
   - Print `"Preorder after deletion: "` and call `preorder(root)`.
9. **End** the program.

---

### Source Code
```c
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
```

---

### Sample Input / Output

```text
Enter number of elements: 5
Enter elements: 30 10 20 50 40
Deleted minimum: 10
Preorder after deletion: 20 30 50 40 
```

---

### Test Cases

| Test Case # | Number of Elements (`n`) | Input Elements | Expected Output | Notes |
| :---: | :---: | :--- | :--- | :--- |
| **1** | `5` | `30 10 20 50 40` | `Deleted minimum: 10` then `Preorder after deletion: 20 30 50 40` | Standard leftist heap |
| **2** | `1` | `15` | `Deleted minimum: 15` then `Preorder after deletion: ` | Single-node heap |
| **3** | `0` | *(none)* | `Heap is Empty` then `Preorder after deletion: ` | Empty heap edge case |
| **4** | `4` | `40 30 20 10` | `Deleted minimum: 10` then `Preorder after deletion: 20 30 40` | Descending order input |
| **5** | `4` | `5 5 10 2` | `Deleted minimum: 2` then `Preorder after deletion: 5 10 5` | Duplicate values allowed |

---

### Time and Space Complexity Analysis

Let **$n$** be the number of nodes in the leftist heap.

* **Time Complexity:**
  * `merge()`: **$O(\log n)$** — Only traverses the right spine of the heaps, and the right spine of a leftist heap with $n$ nodes has length at most $\lfloor \log_2(n + 1) \rfloor$.
  * `insert()`: **$O(\log n)$** — Calls `merge()` with a single-node heap.
  * `deleteMin()`: **$O(\log n)$** — Removes the root and merges its left and right subtrees.
  * `preorder()`: **$O(n)$** — Visits each remaining node once.
* **Space Complexity:** **$O(n)$**
  * **$O(n)$** heap space to store the $n$ nodes.
  * **$O(\log n)$** auxiliary recursion stack space for `merge()` (and up to **$O(n)$** for `preorder()` along the left spine).

```