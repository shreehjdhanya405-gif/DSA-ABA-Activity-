## Hashing: Linear Probing Implementation in C

### Problem Statement
Write a C program to implement a **Hash Table** of fixed size (`SIZE = 10`) using the **division method** (`key % SIZE`) as the hash function and **Linear Probing** for collision resolution. The program should initialize all slots as empty (`-1`), read `n` integer keys from the user, insert each key into the hash table (handling collisions and table-full conditions), and display the final state of the hash table.

---

### Algorithm
1. **Start** the program.
2. Define a constant `SIZE = 10` and declare an integer array `hashTable[SIZE]`.
3. Define `insert(int key)`:
   - Compute the initial hash index: `index = key % SIZE`.
   - Run a loop for `i = 0` to `SIZE - 1`:
     - If `hashTable[index] == -1`, store `hashTable[index] = key`, print `"Inserted: <key>"`, and return.
     - Otherwise (collision occurred), update `index = (index + 1) % SIZE` to probe the next slot circularly.
   - If the loop finishes without finding an empty slot, print `"Hash Table is Full"`.
4. Define `display()`:
   - Print `"\nHash Table:"`.
   - Run a loop for `i = 0` to `SIZE - 1`:
     - If `hashTable[i] == -1`, print `"<i> : Empty"`.
     - Else, print `"<i> : <hashTable[i]>"`.
5. In `main()`:
   - Initialize all elements of `hashTable[]` to `-1` (indicating empty slots).
   - Read the number of elements `n` from the user.
   - Run a loop `n` times to read each `key` and call `insert(key)`.
   - Call `display()` to print the contents of the hash table.
6. **End** the program.

---

### Source Code
```c
#include <stdio.h>

#define SIZE 10

int hashTable[SIZE];

void insert(int key)
{
    int index, i;

    index = key % SIZE;

    for (i = 0; i < SIZE; i++)
    {
        if (hashTable[index] == -1)
        {
            hashTable[index] = key;
            printf("Inserted: %d\n", key);
            return;
        }

        index = (index + 1) % SIZE;
    }

    printf("Hash Table is Full\n");
}

void display()
{
    int i;

    printf("\nHash Table:\n");

    for (i = 0; i < SIZE; i++)
    {
        if (hashTable[i] == -1)
            printf("%d : Empty\n", i);
        else
            printf("%d : %d\n", i, hashTable[i]);
    }
}

int main()
{
    int n, key, i;

    for (i = 0; i < SIZE; i++)
        hashTable[i] = -1;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &key);
        insert(key);
    }

    display();

    return 0;
}
```

---

### Sample Input / Output

```text
Enter number of elements: 5
Enter elements: 12 22 32 45 59
Inserted: 12
Inserted: 22
Inserted: 32
Inserted: 45
Inserted: 59

Hash Table:
0 : Empty
1 : Empty
2 : 12
3 : 22
4 : 32
5 : 45
6 : Empty
7 : Empty
8 : Empty
9 : 59
```

---

### Test Cases

| Test Case # | Number of Elements (`n`) | Input Elements | Expected Placement / Behavior | Notes |
| :---: | :---: | :--- | :--- | :--- |
| **1** | `4` | `10 21 32 43` | Stored at indices `0, 1, 2, 3`; rest `Empty` | No collisions |
| **2** | `3` | `12 22 32` | `12` at `2`, `22` at `3`, `32` at `4` | Collision resolution via linear probing |
| **3** | `3` | `9 19 29` | `9` at `9`, `19` wraps to `0`, `29` at `1` | Circular wrap-around at end of table |
| **4** | `11` | `1 2 3 4 5 6 7 8 9 10 11` | First 10 inserted; 11th prints `Hash Table is Full` | Full table edge case (`SIZE = 10`) |
| **5** | `0` | *(none)* | All indices `0` to `9` show `Empty` | Empty input edge case |

---

### Time and Space Complexity Analysis

Let **$m$** be the size of the hash table (`SIZE = 10`) and **$n$** be the number of elements inserted.

* **Time Complexity:**
  * `insert()` (single key): **$O(1)$** on average (when load factor is low); **$O(m)$** in the worst case (when many collisions occur or the table is nearly full).
  * `display()`: **$O(m)$** — iterates through all `SIZE` slots.
* **Space Complexity:** **$O(m)$** *(fixed array size `SIZE = 10`)*
  * Uses a single 1D array `hashTable[SIZE]` and constant **$O(1)$** auxiliary space for insertion and display.