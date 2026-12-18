```markdown
## Threaded Binary Search Tree (Inorder Traversal)

### Problem Statement
Write a C program to implement a **Double-Threaded Binary Search Tree (Threaded BST)**. The program should insert `n` integer elements into the tree using left and right threads (`lthread` and `rthread`) to point to the inorder predecessor and successor instead of storing `NULL` links, and then perform an **Inorder Traversal** iteratively without using recursion or a stack.

---

### Algorithm
1. **Start** the program.
2. Define a `struct Node` containing:
   - `int data`
   - `struct Node *left, *right`
   - `int lthread, rthread` (`1` indicates a thread; `0` indicates a real child link).
3. Initialize a global pointer `root = NULL`.
4. Define `insert(int key)`:
   - Set `ptr = root` and `par = NULL`.
   - Traverse down the tree while `ptr != NULL`:
     - If `key == ptr->data`, print `"Duplicate key"` and return.
     - Set `par = ptr`.
     - If `key < ptr->data`: if `ptr->lthread == 0`, move `ptr = ptr->left`; else break.
     - Else: if `ptr->rthread == 0`, move `ptr = ptr->right`; else break.
   - Allocate a new node `temp`, set `temp->data = key`, and set `temp->lthread = temp->rthread = 1`.
   - If `par == NULL`, set `root = temp` with `temp->left = temp->right = NULL`.
   - Else if `key < par->data`, link `temp->left = par->left`, `temp->right = par`, set `par->lthread = 0`, and set `par->left = temp`.
   - Else, link `temp->right = par->right`, `temp->left = par`, set `par->rthread = 0`, and set `par->right = temp`.
5. Define `inorder()`:
   - Set `ptr = root`. If `ptr == NULL`, return.
   - Move to the leftmost node by following `left` while `ptr->lthread == 0`.
   - While `ptr != NULL`:
     - Print `ptr->data`.
     - If `ptr->rthread == 1`, follow the thread: `ptr = ptr->right`.
     - Else, move `ptr = ptr->right` and then move to the leftmost node of that subtree while `ptr->lthread == 0`.
6. In `main()`:
   - Read the number of nodes `n`.
   - Read `n` integers in a loop and call `insert(x)` for each.
   - Print `"Inorder Traversal: "` and call `inorder()`.
7. **End** the program.

---

### Source Code
```c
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
```

---

### Sample Input / Output

**Sample 1:**
```text
Enter number of nodes: 5
Enter elements: 50 30 70 20 40
Inorder Traversal: 20 30 40 50 70 
```

**Sample 2 (with duplicate):**
```text
Enter number of nodes: 4
Enter elements: 50 30 30 70
Duplicate key
Inorder Traversal: 30 50 70 
```

---

### Test Cases

| Test Case # | Number of Nodes (`n`) | Input Elements | Expected Output | Notes |
| :---: | :---: | :--- | :--- | :--- |
| **1** | `5` | `50 30 70 20 40` | `Inorder Traversal: 20 30 40 50 70` | Standard balanced threaded BST |
| **2** | `1` | `25` | `Inorder Traversal: 25` | Single-node tree |
| **3** | `0` | *(none)* | `Inorder Traversal: ` | Empty tree edge case |
| **4** | `4` | `10 20 30 40` | `Inorder Traversal: 10 20 30 40` | Right-skewed tree |
| **5** | `4` | `50 30 30 70` | `Duplicate key` then `Inorder Traversal: 30 50 70` | Rejects duplicate key |

---

### Time and Space Complexity Analysis

Let **$n$** be the number of nodes in the threaded binary search tree.

* **Time Complexity:**
  * `insert()` (single key): **$O(\log n)$** on average for a balanced tree; **$O(n)$** in the worst case (skewed tree).
  * Constructing the entire tree: **$O(n \log n)$** on average; **$O(n^2)$** in the worst case.
  * `inorder()`: **$O(n)$** — Each node is visited once in sorted order using threads.
* **Space Complexity:** **$O(n)$**
  * **$O(n)$** heap space to store the $n$ nodes.
  * **$O(1)$** auxiliary space for `inorder()` traversal (no recursion call stack or explicit stack needed).

```