#include <stdio.h>

int id[50], qty[50], sold[50];
char name[50][30];
float price[50];
int n = 0;
float sales = 0;

void addBook()
{
    printf("Enter Book ID: ");
    scanf("%d", &id[n]);

    printf("Enter Book Name: ");
    scanf(" %29[^\n]", name[n]);

    printf("Enter Price: ");
    scanf("%f", &price[n]);

    printf("Enter Quantity: ");
    scanf("%d", &qty[n]);

    sold[n] = 0;
    n++;

    printf("Book Added!\n");
}

void display()
{
    for (int i = 0; i < n; i++)
    {
        printf("\nID: %d", id[i]);
        printf("\nName: %s", name[i]);
        printf("\nPrice: %.2f", price[i]);
        printf("\nQuantity: %d\n", qty[i]);
    }
}

void search()
{
    int key, found = 0;

    printf("Enter Book ID: ");
    scanf("%d", &key);

    for (int i = 0; i < n; i++)
    {
        if (id[i] == key)
        {
            printf("Book Found: %s\n", name[i]);
            found = 1;
            break;
        }
    }
    if (found == 0)
        printf("Book Not Found!\n");
}

void update()
{
    int key;

    printf("Enter Book ID: ");
    scanf("%d", &key);

    for (int i = 0; i < n; i++)
    {
        if (id[i] == key)
        {
            printf("Enter New Price: ");
            scanf("%f", &price[i]);

            printf("Enter New Quantity: ");
            scanf("%d", &qty[i]);

            printf("Updated Successfully!\n");
            return;
        }
    }
    printf("Book Not Found!\n");
}

void purchase()
{
    int key, q;

    printf("Enter Book ID: ");
    scanf("%d", &key);

    for (int i = 0; i < n; i++)
    {
        if (id[i] == key)
        {
            printf("Enter Quantity: ");
            scanf("%d", &q);

            if (q > 0 && q <= qty[i])
            {
                float bill = price[i] * q;

                if (bill >= 1000)
                    bill = bill - bill * 0.10;

                qty[i] -= q;
                sold[i] += q;
                sales += bill;

                printf("Final Bill: %.2f\n", bill);
                return;
            }
            else
                printf("Not Enough Stock!\n");
            return;
        }
    }
    printf("Book Not Found!\n");
}

void sort()
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (price[j] > price[j + 1])
            {
                float temp = price[j];
                price[j] = price[j + 1];
                price[j + 1] = temp;

                temp = id[j];
                id[j] = id[j + 1];
                id[j + 1] = temp;

                int t = qty[j];
                qty[j] = qty[j + 1];
                qty[j + 1] = t;

                t = sold[j];
                sold[j] = sold[j + 1];
                sold[j + 1] = t;

                char tempName[30];
                for (int k = 0; k < 30; k++)
                {
                    tempName[k] = name[j][k];
                    name[j][k] = name[j + 1][k];
                    name[j + 1][k] = tempName[k];
                }
            }
        }
    }
    printf("Books Sorted!\n");
    display();
}

void popular()
{
    if (n == 0)
    {
        printf("No books available!\n");
        return;
    }
    int max = 0;
    for (int i = 1; i < n; i++)
    {
        if (sold[i] > sold[max])
            max = i;
    }
    printf("Popular Book: %s\n", name[max]);
    printf("Copies Sold: %d\n", sold[max]);
}

void report()
{
    int stock = 0;

    for (int i = 0; i < n; i++)
        stock += qty[i];

    printf("Total Sales: %.2f\n", sales);
    printf("Remaining Stock: %d\n", stock);
}

int main()
{
    int choice;
    do
    {
        printf("\n--- BOOKSTORE SYSTEM ---\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Update Book\n");
        printf("5. Purchase Book\n");
        printf("6. Sort by Price\n");
        printf("7. Popular Book\n");
        printf("8. Sales Report\n");
        printf("0. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: addBook(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: update(); break;
            case 5: purchase(); break;
            case 6: sort(); break;
            case 7: popular(); break;
            case 8: report(); break;
            case 0: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while (choice != 0);
    return 0;
}



