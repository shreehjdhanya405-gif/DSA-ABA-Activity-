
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
