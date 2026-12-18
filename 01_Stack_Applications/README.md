```markdown
# Stack Programs in C

This repository contains C implementations demonstrating the **Stack** data structure (LIFO — Last In, First Out) using arrays.

---

## Program 1: Stack Implementation Using Array

### Problem Statement
Write a menu-driven C program to implement a **Stack** using an array. The program should allow the user to perform the following operations:
1. **Push** — Insert an element onto the top of the stack (with overflow check).
2. **Pop** — Remove and display the top element from the stack (with underflow check).
3. **Display** — Show all elements currently in the stack from top to bottom.
4. **Exit** — Terminate the program.

---

### Algorithm
1. **Start** the program.
2. Define a constant `MAX = 100`. Declare an integer array `stack[MAX]` and initialize `top = -1`.
3. Define `push(int x)`:
   - If `top == MAX - 1`, print `"Stack Overflow"`.
   - Else, increment `top`, assign `stack[top] = x`, and print the inserted element.
4. Define `pop()`:
   - If `top == -1`, print `"Stack Underflow"`.
   - Else, print `stack[top]` as deleted and decrement `top`.
5. Define `display()`:
   - If `top == -1`, print `"Stack is Empty"`.
   - Else, run a loop from `i = top` down to `0` and print each `stack[i]`.
6. In `main()`, declare integers `ch` and `x`.
7. Start an infinite `while (1)` loop:
   - Display the menu (`1.Push`, `2.Pop`, `3.Display`, `4.Exit`).
   - Read the user's choice `ch`.
   - Use a `switch (ch)` statement:
     - **Case 1:** Read element `x` and call `push(x)`.
     - **Case 2:** Call `pop()`.
     - **Case 3:** Call `display()`.
     - **Case 4:** Return `0` to exit the program.
     - **Default:** Print `"Invalid Choice"`.
8. **End** the program.

---

### Source Code
```c
#include <stdio.h>
#define MAX 100

int stack[MAX], top = -1;

void push(int x)
{
    if (top == MAX - 1)
        printf("Stack Overflow\n");
    else
    {
        stack[++top] = x;
        printf("Inserted: %d\n", x);
    }
}

void pop()
{
    if (top == -1)
        printf("Stack Underflow\n");
    else
        printf("Deleted: %d\n", stack[top--]);
}

void display()
{
    int i;
    if (top == -1)
        printf("Stack is Empty\n");
    else
    {
        printf("Stack elements: ");
        for (i = top; i >= 0; i--)
            printf("%d ", stack[i]);
        printf("\n");
    }
}

int main()
{
    int ch, x;

    while (1)
    {
        printf("\n1.Push\n2.Pop\n3.Display\n4.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &x);
                push(x);
                break;

            case 2:
                pop();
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
1.Push
2.Pop
3.Display
4.Exit
Enter choice: 1
Enter element: 10
Inserted: 10

1.Push
2.Pop
3.Display
4.Exit
Enter choice: 1
Enter element: 20
Inserted: 20

1.Push
2.Pop
3.Display
4.Exit
Enter choice: 3
Stack elements: 20 10 

1.Push
2.Pop
3.Display
4.Exit
Enter choice: 2
Deleted: 20

1.Push
2.Pop
3.Display
4.Exit
Enter choice: 3
Stack elements: 10 

1.Push
2.Pop
3.Display
4.Exit
Enter choice: 4
```

---

### Test Cases

| Test Case # | Operation / Input Sequence | Expected Output | Notes |
| :---: | :--- | :--- | :--- |
| **1** | Choice `2` (Pop on empty stack) | `Stack Underflow` | Underflow edge case |
| **2** | Choice `3` (Display on empty stack) | `Stack is Empty` | Empty stack display |
| **3** | Push `10`, Push `20`, Display | `Stack elements: 20 10` | Verifies LIFO order |
| **4** | Push `10`, Push `20`, Pop | `Deleted: 20` | Removes top element |
| **5** | Push 101 elements | `Stack Overflow` (on 101st push) | Overflow edge case (`MAX = 100`) |
| **6** | Choice `5` (Invalid menu option) | `Invalid Choice` | Handles invalid input |
| **7** | Choice `4` | Program terminates | Normal exit |

---

### Time and Space Complexity Analysis

Let **$n$** be the number of elements currently in the stack (where $n \le \text{MAX}$).

* **Time Complexity:**
  * `push()`: **$O(1)$** — Direct array index increment and insertion.
  * `pop()`: **$O(1)$** — Direct array index access and decrement.
  * `display()`: **$O(n)$** — Traverses all $n$ elements from `top` to `0`.
* **Space Complexity:** **$O(n)$** *(or **$O(\text{MAX})$** fixed array size)*
  * Uses a fixed-size integer array `stack[MAX]` of size `100`.

---

## Program 2: Reverse a String Using Stack

### Problem Statement
Write a C program to reverse a given string using a **Stack** data structure implemented with an array. The program should read a single word (without spaces) from the user, push each character onto the stack, and then pop all characters to display the reversed string.

---

### Algorithm
1. **Start** the program.
2. Define a character array `stack[MAX]` of size `100` and initialize `top = -1`.
3. Define a `push(char c)` function to increment `top` and insert character `c` at `stack[top]`.
4. Define a `pop()` function to return the character at `stack[top]` and decrement `top`.
5. In `main()`, declare a character array `str[MAX]` and an integer `i`.
6. Read the input string from the user using `scanf("%99s", str)`.
7. Run a loop from `i = 0` until `str[i] == '\0'`:
   - Call `push(str[i])` to push each character onto the stack.
8. Print the label `"Reversed string: "`.
9. Run a `while` loop as long as `top != -1`:
   - Call `pop()` and print the returned character.
10. Print a newline character `\n`.
11. **End** the program.

---

### Source Code
```c
#include <stdio.h>
#include <string.h>
#define MAX 100

char stack[MAX];
int top = -1;

void push(char c)
{
    stack[++top] = c;
}

char pop()
{
    return stack[top--];
}

int main()
{
    char str[MAX];
    int i;

    printf("Enter a string: ");
    scanf("%99s", str);

    for (i = 0; str[i] != '\0'; i++)
        push(str[i]);

    printf("Reversed string: ");

    while (top != -1)
        printf("%c", pop());

    printf("\n");

    return 0;
}
```

---

### Sample Input / Output

**Sample 1:**
```text
Enter a string: hello
Reversed string: olleh
```

**Sample 2:**
```text
Enter a string: stack123
Reversed string: 321kcats
```

---

### Test Cases

| Test Case # | Input String | Expected Output | Notes |
| :---: | :--- | :--- | :--- |
| **1** | `hello` | `olleh` | Standard lowercase string |
| **2** | `a` | `a` | Single character (edge case) |
| **3** | `madam` | `madam` | Palindrome string |
| **4** | `Code2026` | `6202edoC` | Alphanumeric mixed-case string |
| **5** | `hello world` | `olleh` | Stops at whitespace due to `scanf("%99s", str)` |
| **6** | `1234567890` | `0987654321` | Numeric string |

---

### Time and Space Complexity Analysis

Let **$n$** be the length of the input string (where $n \le 99$).

* **Time Complexity:** **$O(n)$**
  * Pushing all $n$ characters onto the stack takes $O(n)$ time (each `push` is $O(1)$).
  * Popping all $n$ characters from the stack takes $O(n)$ time (each `pop` is $O(1)$).
  * Total time: $O(n) + O(n) = O(n)$.

* **Space Complexity:** **$O(n)$** *(or **$O(\text{MAX})$** fixed array size)*
  * Uses a fixed-size stack array `stack[MAX]` and input buffer `str[MAX]`, both of size `100` (`MAX`).
  * In terms of input size $n$, the auxiliary stack space required to hold all characters is $O(n)$.

```