```markdown
# Graph Programs in C

This repository contains C implementations demonstrating fundamental **Graph** representation and traversal algorithms using an adjacency matrix: **Adjacency Matrix Representation**, **Depth-First Search (DFS)**, and **Breadth-First Search (BFS)**.

---

## Program 1: Graph Representation Using Adjacency Matrix

### Problem Statement
Write a C program to represent an **undirected graph** using an **Adjacency Matrix** of size `MAX x MAX` (`MAX = 20`). The program should read the number of vertices `n`, the number of edges `e`, and each edge `(u, v)`, update the symmetric adjacency matrix, and display the resulting `n x n` matrix.

---

### Algorithm
1. **Start** the program.
2. Define a constant `MAX = 20`.
3. Declare a 2D array `graph[MAX][MAX]` initialized to `0`, and integer variables `n, e, i, u, v`.
4. Read the number of vertices `n` and number of edges `e` from the user.
5. Run a loop `e` times:
   - Read the endpoints `u` and `v` of an edge.
   - Set `graph[u][v] = 1` and `graph[v][u] = 1` (since the graph is undirected).
6. Print `"Adjacency Matrix:"`.
7. Use nested loops (`i` from `0` to `n - 1`, `j` from `0` to `n - 1`) to print each value `graph[i][j]`, followed by a newline after each row.
8. **End** the program.

---

### Source Code
```c
#include <stdio.h>

#define MAX 20

int main()
{
    int graph[MAX][MAX] = {0};
    int n, e, i, u, v;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter edges (u v):\n");

    for (i = 0; i < e; i++)
    {
        scanf("%d%d", &u, &v);

        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("Adjacency Matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%d ", graph[i][j]);

        printf("\n");
    }

    return 0;
}
```

---

### Sample Input / Output

```text
Enter number of vertices: 4
Enter number of edges: 4
Enter edges (u v):
0 1
0 2
1 2
2 3
Adjacency Matrix:
0 1 1 0 
1 0 1 0 
1 1 0 1 
0 0 1 0 
```

---

### Test Cases

| Test Case # | Vertices (`n`) | Edges (`e`) | Edge List `(u v)` | Expected Matrix Diagonal / Key Check | Notes |
| :---: | :---: | :---: | :--- | :--- | :--- |
| **1** | `4` | `4` | `(0,1), (0,2), (1,2), (2,3)` | Symmetric matrix with `graph[0][1]=1`, `graph[2][3]=1` | Standard undirected graph |
| **2** | `3` | `0` | *(none)* | All `0`s (`3 x 3` zero matrix) | Graph with no edges |
| **3** | `3` | `3` | `(0,1), (1,2), (2,0)` | `0` on diagonal, `1` everywhere else | Complete graph ($K_3$) |
| **4** | `2` | `1` | `(0,0)` | `graph[0][0] = 1`, all others `0` | Self-loop edge case |
| **5** | `1` | `0` | *(none)* | Single `0` | Single-vertex graph |

---

### Time and Space Complexity Analysis

Let **$V$** be the number of vertices (`n`) and **$E$** be the number of edges (`e`).

* **Time Complexity:** **$O(V^2 + E)$**
  * Initializing the matrix and reading $E$ edges takes $O(E)$ time (plus zero-initialization).
  * Printing the `n x n` adjacency matrix takes $O(V^2)$ time.
* **Space Complexity:** **$O(V^2)$** *(or **$O(\text{MAX}^2)$** fixed array size)*
  * Uses a 2D array `graph[MAX][MAX]` of size `20 x 20`.

---

## Program 2: Depth-First Search (DFS) Traversal of a Graph

### Problem Statement
Write a C program to perform a **Depth-First Search (DFS)** traversal on an undirected graph represented by an adjacency matrix (`MAX = 20`). The program should accept the number of vertices, edges, and a starting vertex, then recursively visit and display all vertices reachable from the starting vertex.

---

### Algorithm
1. **Start** the program.
2. Define a constant `MAX = 20`. Declare global arrays `graph[MAX][MAX]` and `visited[MAX]` (initialized to `0` by default).
3. Define `dfs(int v, int n)`:
   - Mark `visited[v] = 1`.
   - Print the vertex `v`.
   - Run a loop for `i = 0` to `n - 1`:
     - If `graph[v][i] == 1` and `!visited[i]`, recursively call `dfs(i, n)`.
4. In `main()`:
   - Read the number of vertices `n` and number of edges `e`.
   - Read `e` edges `(u, v)` and set `graph[u][v] = 1` and `graph[v][u] = 1`.
   - Read the starting vertex `start`.
   - Print `"DFS Traversal: "` and call `dfs(start, n)`.
5. **End** the program.

---

### Source Code
```c
#include <stdio.h>

#define MAX 20

int graph[MAX][MAX], visited[MAX];

void dfs(int v, int n)
{
    int i;

    visited[v] = 1;
    printf("%d ", v);

    for (i = 0; i < n; i++)
    {
        if (graph[v][i] == 1 && !visited[i])
            dfs(i, n);
    }
}

int main()
{
    int n, e, i, u, v, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter edges:\n");

    for (i = 0; i < e; i++)
    {
        scanf("%d%d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    printf("DFS Traversal: ");
    dfs(start, n);

    return 0;
}
```

---

### Sample Input / Output

```text
Enter number of vertices: 5
Enter number of edges: 5
Enter edges:
0 1
0 2
1 3
1 4
2 4
Enter starting vertex: 0
DFS Traversal: 0 1 3 4 2 
```

---

### Test Cases

| Test Case # | Vertices (`n`) | Edges (`e`) | Edge List `(u v)` | Start Vertex | Expected Output | Notes |
| :---: | :---: | :---: | :--- | :---: | :--- | :--- |
| **1** | `5` | `5` | `(0,1), (0,2), (1,3), (1,4), (2,4)` | `0` | `DFS Traversal: 0 1 3 4 2` | Standard connected graph |
| **2** | `4` | `3` | `(0,1), (1,2), (2,3)` | `0` | `DFS Traversal: 0 1 2 3` | Linear path graph |
| **3** | `4` | `2` | `(0,1), (2,3)` | `0` | `DFS Traversal: 0 1` | Disconnected graph (visits reachable component) |
| **4** | `1` | `0` | *(none)* | `0` | `DFS Traversal: 0` | Single-vertex graph |
| **5** | `3` | `3` | `(0,1), (1,2), (2,0)` | `1` | `DFS Traversal: 1 0 2` | Cyclic graph (avoids infinite loop via `visited[]`) |

---

### Time and Space Complexity Analysis

Let **$V$** be the number of vertices (`n`) and **$E$** be the number of edges (`e`).

* **Time Complexity:** **$O(V^2)$**
  * Using an adjacency matrix, for each visited vertex, the algorithm scans an entire row of $V$ entries to find adjacent unvisited vertices.
* **Space Complexity:** **$O(V^2)$** *(or **$O(\text{MAX}^2)$** fixed array size)*
  * `graph[MAX][MAX]` uses $O(V^2)$ space.
  * `visited[MAX]` and the recursive call stack use up to $O(V)$ auxiliary space.

---

## Program 3: Breadth-First Search (BFS) Traversal of a Graph

### Problem Statement
Write a C program to perform a **Breadth-First Search (BFS)** traversal on an undirected graph represented by an adjacency matrix (`MAX = 20`). Using an array-based queue, visit and display all vertices reachable from a user-specified starting vertex in level-by-level order.

---

### Algorithm
1. **Start** the program.
2. Define a constant `MAX = 20`. Declare global arrays `graph[MAX][MAX]`, `visited[MAX]`, and a queue `queue[MAX]` with `front = 0` and `rear = -1`.
3. Define `bfs(int start, int n)`:
   - Mark `visited[start] = 1` and enqueue `start` (`queue[++rear] = start`).
   - Print `"BFS Traversal: "`.
   - While `front <= rear`:
     - Dequeue a vertex `v = queue[front++]` and print `v`.
     - Run a loop for `i = 0` to `n - 1`:
       - If `graph[v][i] == 1` and `!visited[i]`:
         - Mark `visited[i] = 1`.
         - Enqueue `i` (`queue[++rear] = i`).
4. In `main()`:
   - Read the number of vertices `n` and number of edges `e`.
   - Read `e` edges `(u, v)` and set `graph[u][v] = 1` and `graph[v][u] = 1`.
   - Read the starting vertex `start`.
   - Call `bfs(start, n)`.
5. **End** the program.

---

### Source Code
```c
#include <stdio.h>

#define MAX 20

int graph[MAX][MAX], visited[MAX];
int queue[MAX], front = 0, rear = -1;

void bfs(int start, int n)
{
    int i, v;

    visited[start] = 1;
    queue[++rear] = start;

    printf("BFS Traversal: ");

    while (front <= rear)
    {
        v = queue[front++];
        printf("%d ", v);

        for (i = 0; i < n; i++)
        {
            if (graph[v][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }
}

int main()
{
    int n, e, i, u, v, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter edges:\n");

    for (i = 0; i < e; i++)
    {
        scanf("%d%d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    bfs(start, n);

    return 0;
}
```

---

### Sample Input / Output

```text
Enter number of vertices: 5
Enter number of edges: 5
Enter edges:
0 1
0 2
1 3
1 4
2 4
Enter starting vertex: 0
BFS Traversal: 0 1 2 3 4 
```

---

### Test Cases

| Test Case # | Vertices (`n`) | Edges (`e`) | Edge List `(u v)` | Start Vertex | Expected Output | Notes |
| :---: | :---: | :---: | :--- | :---: | :--- | :--- |
| **1** | `5` | `5` | `(0,1), (0,2), (1,3), (1,4), (2,4)` | `0` | `BFS Traversal: 0 1 2 3 4` | Level-by-level traversal |
| **2** | `4` | `3` | `(0,1), (1,2), (2,3)` | `0` | `BFS Traversal: 0 1 2 3` | Linear path graph |
| **3** | `4` | `2` | `(0,1), (2,3)` | `2` | `BFS Traversal: 2 3` | Disconnected graph |
| **4** | `1` | `0` | *(none)* | `0` | `BFS Traversal: 0` | Single-vertex graph |
| **5** | `3` | `3` | `(0,1), (1,2), (2,0)` | `1` | `BFS Traversal: 1 0 2` | Cyclic graph (no repeated visits) |

---

### Time and Space Complexity Analysis

Let **$V$** be the number of vertices (`n`) and **$E$** be the number of edges (`e`).

* **Time Complexity:** **$O(V^2)$**
  * Each reachable vertex is dequeued once, and its entire row of $V$ entries in the adjacency matrix is checked.
* **Space Complexity:** **$O(V^2)$** *(or **$O(\text{MAX}^2)$** fixed array size)*
  * `graph[MAX][MAX]` uses $O(V^2)$ space.
  * `visited[MAX]` and `queue[MAX]` use $O(V)$ auxiliary space.

```