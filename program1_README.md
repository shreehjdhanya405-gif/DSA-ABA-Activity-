1. Problem Statement
  Write a C program to implement a Stack using an array. Perform the following operations:
  1. Push: Insert an element into the stack.
  2. Pop: Delete the top element from the stack.
  3. Display: Display all elements present in the stack.
  4. Exit: Terminate the program.
  The program should also check for Stack Overflow when the stack is full and Stack Underflow when the stack is empty.

3. Algorithm
  Step 1: Start the program.
 
  Step 2: Initialize the stack array with maximum size 100 and set top = -1.

  Step 3: Display the menu:
  - Push
  - Pop
  - Display
  - Exit
  Step 4: Read the user's choice.

  Step 5: Perform the selected operation:

  - Push Operation:
  - Check whether top == MAX - 1.
  - If true, display Stack Overflow.
  - Otherwise, increment top and insert the element.
  - Pop Operation:
  - Check whether top == -1.
  - If true, display Stack Underflow.
  - Otherwise, delete and display the top element and decrement top.
  - Display Operation:
  - If top == -1, display Stack is Empty.
  - Otherwise, display all elements from top to bottom.
  - Exit Operation:
  - Terminate the program.
  Step 6: Repeat the menu until the user selects Exit.

  Step 7: Stop.

4. Sample Input and Output
Sample Input
1
10
1
20
1
30
3
2
3
4

Sample Output
1.Push
2.Pop
3.Display
4.Exit
Enter choice: 1
Enter element: 10
Inserted: 10

Enter choice: 1
Enter element: 20
Inserted: 20

Enter choice: 1
Enter element: 30
Inserted: 30

Enter choice: 3
Stack elements: 30 20 10

Enter choice: 2
Deleted: 30

5. Test Cases
Test case	Input / Operation	       Expected output
  1	          Push 10	                Inserted: 10
  2           Push 20	                Inserted: 20
  3	          Display	                20 10
  4           Pop	                    Deleted: 20
  5	          Pop on empty stack	    Stack Underflow
  6	          Display on empty stack	Stack is Empty
  7	          Push 100 elements	        All inserted successfully
  8	          Push 101st element	    Stack Overflow
  9	          Enter choice 5	        Invalid Choice
  10	      Enter choice 4	        Program terminates

6. Time Complexity Analysis
Operation	  Time Complexity	  Explanation
Push	         O(1)	          Inserts one element
Pop	             O(1)	          Deletes one element
Display          O(n)	          Traverses all stack elements
Exit	         O(1)	          Terminates program
Here, n represents the number of elements in the stack.

7. Space Complexity Analysis
- Stack array requires O(MAX) space.
- The variable top, choice and element variables require O(1) auxiliary space.
- No additional dynamic memory is allocated.