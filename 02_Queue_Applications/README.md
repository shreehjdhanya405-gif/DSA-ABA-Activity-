```markdown
# Queue Programs in C

This repository contains C implementations demonstrating variations of the **Queue** data structure using arrays: a **Circular Queue** and a **Priority Queue**.

---

## Program 1: Circular Queue Implementation Using Array

### Problem Statement
Write a menu-driven C program to implement a **Circular Queue** using an array of fixed size (`MAX = 5`). The program should allow the user to perform the following operations:
1. **Enqueue** — Insert an element at the rear of the circular queue (with full check).
2. **Dequeue** — Remove and display the element from the front of the circular queue (with empty check).
3. **Display** — Show all elements currently in the queue from `front` to `rear` in circular order.
4. **Exit** — Terminate the program.

---

### Algorithm
1. **Start** the program.
2. Define a constant `MAX = 5`. Declare an integer array `queue[MAX]` and initialize `front = -1`, `rear = -1`.
3. Define `enqueue(int x)`:
   - If `(rear + 1) % MAX == front`, print `"Queue is Full"`.
   - Else:
     - If `front == -1`, set `front = 0`.
     - Update `rear = (rear + 1) % MAX`.
     - Assign `queue[rear] = x` and print the inserted element.
4. Define `dequeue()`:
   - If `front == -1`, print `"Queue is Empty"`.
   - Else:
     - Print `queue[front]` as deleted.
     - If `front == rear`, reset `front = rear = -1`.
     - Else, update `front = (front + 1) % MAX`.
5. Define `display()`:
   - If `front == -1`, print `"Queue is Empty"`.
   - Else:
     - Set `i = front`.
     - Run a loop printing `queue[i]`. Stop if `i == rear`; otherwise update `i = (i + 1) % MAX`.
6. In `main()`, declare integers `ch` and `x`.
7. Start an infinite `while (1)` loop:
   - Display the menu (`1.Enqueue`, `2.Dequeue`, `3.Display`, `4.Exit`).
   - Read the user's choice `ch`.
   - Use a `switch (ch)` statement:
     - **Case 1:** Read element `x` and call `enqueue(x)`.
     - **Case 2:** Call `dequeue()`.
     - **Case 3:** Call `display()`.
     - **Case 4:** Return `0` to exit the program.
     - **Default:** Print `"Invalid Choice"`.
8. **End** the program.

---

### Source Code
```c
#include <stdio.h>
#define MAX 5

int queue[MAX], front = -1, rear = -1;

void enqueue(int x)
{
    if ((rear + 1) % MAX == front)
        printf("Queue is Full\n");
    else
    {
        if (front == -1)
            front = 0;

        rear = (rear + 1) % MAX;
        queue[rear] = x;
        printf("Inserted: %d\n", x);
    }
}

void dequeue()
{
    if (front == -1)
        printf("Queue is Empty\n");
    else
    {
        printf("Deleted: %d\n", queue[front]);

        if (front == rear)
            front = rear = -1;
        else
            front = (front + 1) % MAX;
    }
}

void display()
{
    int i;

    if (front == -1)
        printf("Queue is Empty\n");
    else
    {
        printf("Queue elements: ");
        i = front;

        while (1)
        {
            printf("%d ", queue[i]);

            if (i == rear)
                break;

            i = (i + 1) % MAX;
        }
        printf("\n");
    }
}

int main()
{
    int ch, x;

    while (1)
    {
        printf("\n1.Enqueue\n2.Dequeue\n3.Display\n4.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &x);
                enqueue(x);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid Choice\n");
        }
    }
}
```

---

### Sample Input / Output

```text
1.Enqueue
2.Dequeue
3.Display
4.Exit
Enter choice: 1
Enter element: 10
Inserted: 10

1.Enqueue
2.Dequeue
3.Display
4.Exit
Enter choice: 1
Enter element: 20
Inserted: 20

1.Enqueue
2.Dequeue
3.Display
4.Exit
Enter choice: 3
Queue elements: 10 20 

1.Enqueue
2.Dequeue
3.Display
4.Exit
Enter choice: 2
Deleted: 10

1.Enqueue
2.Dequeue
3.Display
4.Exit
Enter choice: 3
Queue elements: 20 

1.Enqueue
2.Dequeue
3.Display
4.Exit
Enter choice: 4
```

---

### Test Cases

| Test Case # | Operation / Input Sequence | Expected Output | Notes |
| :---: | :--- | :--- | :--- |
| **1** | Choice `2` (Dequeue on empty queue) | `Queue is Empty` | Underflow edge case |
| **2** | Choice `3` (Display on empty queue) | `Queue is Empty` | Empty queue display |
| **3** | Enqueue `10`, Enqueue `20`, Display | `Queue elements: 10 20` | Verifies FIFO order |
| **4** | Enqueue `10`, `20`, `30`, `40`, `50`, Enqueue `60` | `Queue is Full` | Full queue check (`MAX = 5`) |
| **5** | Full queue -> Dequeue (`10`), Enqueue `60`, Display | `Queue elements: 20 30 40 50 60` | Verifies circular wrap-around |
| **6** | Choice `5` (Invalid menu option) | `Invalid Choice` | Handles invalid input |
| **7** | Choice `4` | Program terminates | Normal exit |

---

### Time and Space Complexity Analysis

Let **$n$** be the number of elements currently in the queue (where $n \le \text{MAX}$).

* **Time Complexity:**
  * `enqueue()`: **$O(1)$** — Direct modular index calculation and insertion.
  * `dequeue()`: **$O(1)$** — Direct access and modular index increment.
  * `display()`: **$O(n)$** — Traverses all $n$ elements from `front` to `rear`.
* **Space Complexity:** **$O(n)$** *(or **$O(\text{MAX})$** fixed array size)*
  * Uses a fixed-size integer array `queue[MAX]` of size `5`.

---

## Program 2: Priority Queue Implementation Using Arrays

### Problem Statement
Write a menu-driven C program to implement a **Priority Queue** using parallel arrays (`data[]` and `priority[]`). A lower numerical value indicates a **higher priority**. The program should allow the user to perform the following operations:
1. **Insert** — Add an element along with its priority value to the queue (with full check).
2. **Delete** — Find and remove the element with the highest priority (smallest priority value) and shift remaining elements left (with empty check).
3. **Display** — Show all elements currently in the queue alongside their priority values.
4. **Exit** — Terminate the program.

---

### Algorithm
1. **Start** the program.
2. Define a constant `MAX = 100`. Declare integer arrays `data[MAX]` and `priority[MAX]`, and initialize `n = 0`.
3. Define `insert()`:
   - If `n == MAX`, print `"Queue is Full"` and return.
   - Read element `x` and priority `p` from the user.
   - Store `data[n] = x` and `priority[n] = p`.
   - Increment `n` and print `"Inserted successfully"`.
4. Define `delete()`:
   - If `n == 0`, print `"Queue is Empty"` and return.
   - Initialize `pos = 0`.
   - Run a loop from `i = 1` to `n - 1`:
     - If `priority[i] < priority[pos]`, update `pos = i`.
   - Print `data[pos]` as deleted.
   - Shift all elements from index `pos + 1` to `n - 1` one position left in both `data[]` and `priority[]`.
   - Decrement `n`.
5. Define `display()`:
   - If `n == 0`, print `"Queue is Empty"` and return.
   - Print headers `"Element\tPriority"`.
   - Run a loop from `i = 0` to `n - 1` and print `data[i]` and `priority[i]`.
6. In `main()`, declare integer `ch`.
7. Start an infinite `while (1)` loop:
   - Display the menu (`1.Insert`, `2.Delete`, `3.Display`, `4.Exit`).
   - Read the user's choice `ch`.
   - Use a `switch (ch)` statement:
     - **Case 1:** Call `insert()`.
     - **Case 2:** Call `delete()`.
     - **Case 3:** Call `display()`.
     - **Case 4:** Return `0` to exit the program.
     - **Default:** Print `"Invalid Choice"`.
8. **End** the program.

---

### Source Code
```c
#include <stdio.h>
#define MAX 100

int data[MAX], priority[MAX];
int n = 0;

void insert()
{
    int x, p;

    if (n == MAX)
    {
        printf("Queue is Full\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &x);

    printf("Enter priority: ");
    scanf("%d", &p);

    data[n] = x;
    priority[n] = p;
    n++;

    printf("Inserted successfully\n");
}

void delete()
{
    int i, pos = 0;

    if (n == 0)
    {
        printf("Queue is Empty\n");
        return;
    }

    for (i = 1; i < n; i++)
    {
        if (priority[i] < priority[pos])
            pos = i;
    }

    printf("Deleted element: %d\n", data[pos]);

    for (i = pos; i < n - 1; i++)
    {
        data[i] = data[i + 1];
        priority[i] = priority[i + 1];
    }

    n--;
}

void display()
{
    int i;

    if (n == 0)
    {
        printf("Queue is Empty\n");
        return;
    }

    printf("Element\tPriority\n");

    for (i = 0; i < n; i++)
        printf("%d\t%d\n", data[i], priority[i]);
}

int main()
{
    int ch;

    while (1)
    {
        printf("\n1.Insert\n2.Delete\n3.Display\n4.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                insert();
                break;

            case 2:
                delete();
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid Choice\n");
        }
    }
}
```

---

### Sample Input / Output

```text
1.Insert
2.Delete
3.Display
4.Exit
Enter choice: 1
Enter element: 30
Enter priority: 3
Inserted successfully

1.Insert
2.Delete
3.Display
4.Exit
Enter choice: 1
Enter element: 10
Enter priority: 1
Inserted successfully

1.Insert
2.Delete
3.Display
4.Exit
Enter choice: 1
Enter element: 20
Enter priority: 2
Inserted successfully

1.Insert
2.Delete
3.Display
4.Exit
Enter choice: 3
Element	Priority
30	3
10	1
20	2

1.Insert
2.Delete
3.Display
4.Exit
Enter choice: 2
Deleted element: 10

1.Insert
2.Delete
3.Display
4.Exit
Enter choice: 3
Element	Priority
30	3
20	2

1.Insert
2.Delete
3.Display
4.Exit
Enter choice: 4
```

---

### Test Cases

| Test Case # | Operation / Input Sequence | Expected Output | Notes |
| :---: | :--- | :--- | :--- |
| **1** | Choice `2` (Delete on empty queue) | `Queue is Empty` | Underflow edge case |
| **2** | Choice `3` (Display on empty queue) | `Queue is Empty` | Empty queue display |
| **3** | Insert `(30, 3)`, `(10, 1)`, `(20, 2)`, Delete | `Deleted element: 10` | Removes lowest priority value (`1`) |
| **4** | Insert `(50, 2)`, `(60, 2)`, Delete | `Deleted element: 50` | Preserves FIFO order for equal priorities |
| **5** | Insert 101 elements | `Queue is Full` (on 101st insert) | Overflow edge case (`MAX = 100`) |
| **6** | Choice `5` (Invalid menu option) | `Invalid Choice` | Handles invalid input |
| **7** | Choice `4` | Program terminates | Normal exit |

---

### Time and Space Complexity Analysis

Let **$n$** be the number of elements currently in the queue (where $n \le \text{MAX}$).

* **Time Complexity:**
  * `insert()`: **$O(1)$** — Appends the element and priority at index `n`.
  * `delete()`: **$O(n)$** — Scans all $n$ elements to find the minimum priority value, then shifts remaining elements left.
  * `display()`: **$O(n)$** — Traverses and prints all $n$ elements with their priorities.
* **Space Complexity:** **$O(n)$** *(or **$O(\text{MAX})$** fixed array size)*
  * Uses two fixed-size integer arrays `data[MAX]` and `priority[MAX]`, each of size `100`.

```