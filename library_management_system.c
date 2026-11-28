
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void display_books();
void issue_book();
void return_book();
void add_book();
void delete_book();
int book_id_exists(int id);

struct bookrec
{
    int bid;
    char bname[100];
    char bauthor[100];
    char bstatus;
} book;

FILE *librec;

/* Check whether a Book ID already exists */
int book_id_exists(int id)
{
    char info[500];
    int bid;

    librec = fopen("library.txt", "rb");

    if(librec == NULL)
        return 0;

    while(fgets(info, sizeof(info), librec) != NULL)
    {
        if(sscanf(info, "%d", &bid) == 1 && bid == id)
        {
            fclose(librec);
            return 1;
        }
    }

    fclose(librec);
    return 0;
}

/* Main function */
int main()
{
    int choice = 0;

    printf("\n------- LIBRARY MANAGEMENT SYSTEM -------");

    do
    {
        printf("\n\nMENU:");
        printf("\n1. Add a book");
        printf("\n2. Remove a book");
        printf("\n3. Display books");
        printf("\n4. Issue a book");
        printf("\n5. Return a book");
        printf("\n6. Exit");

        printf("\n\nEnter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input!");
            return 1;
        }

        switch(choice)
        {
            case 1:
                add_book();
                break;

            case 2:
                delete_book();
                break;

            case 3:
                display_books();
                break;

            case 4:
                issue_book();
                break;

            case 5:
                return_book();
                break;

            case 6:
                printf("\nThank you for using Library Management System!");
                break;

            default:
                printf("\nInvalid input!");
        }

    } while(choice != 6);

    return 0;
}

/* Display all books */
void display_books()
{
    char info[500];

    librec = fopen("library.txt", "rb");

    if(librec == NULL)
    {
        printf("\nNo books available!");
        return;
    }

    printf("\n");
    printf("%-8s %-30s %-25s %-12s\n","BOOK ID", "BOOK NAME", "AUTHOR NAME", "STATUS");
    printf("\n");

    while(fgets(info, sizeof(info), librec) != NULL)
    {
        if(sscanf(info, "%d\t%99[^\t]\t%99[^\t]\t %c",
                  &book.bid, book.bname,
                  book.bauthor, &book.bstatus) == 4)
        {
            printf("%-8d %-30.30s %-25.25s %-12s\n",
                   book.bid,
                   book.bname,
                   book.bauthor,
                   book.bstatus == 'A' ? "Available" : "Issued");
        }
    }

    fclose(librec);
}

/* Add a new book */
void add_book()
{
    printf("\nEnter the Book ID: ");
    scanf("%d", &book.bid);

    if(book_id_exists(book.bid))
    {
        printf("\nBook ID already exists!");
        return;
    }

    printf("\nEnter the book name: ");
    scanf(" %99[^\n]", book.bname);

    printf("\nEnter the author name: ");
    scanf(" %99[^\n]", book.bauthor);

    book.bstatus = 'A';

    librec = fopen("library.txt", "a");

    if(librec == NULL)
    {
        printf("\nUnable to open file!");
        return;
    }

    fprintf(librec, "%d\t%s\t%s\t%c\n",
            book.bid, book.bname,
            book.bauthor, book.bstatus);

    fclose(librec);

    printf("\nNew book added successfully!");
}
/* Issue a book */
void issue_book()
{
    char info[500];
    int id, Found = 0;
    long line_start, pos;

    librec = fopen("library.txt", "r+b");

    if(librec == NULL)
    {
        printf("\nLibrary file not found!");
        return;
    }

    printf("\nEnter the Book ID to issue: ");
    scanf("%d", &id);

    while(1)
    {
        line_start = ftell(librec);

        if(fgets(info, sizeof(info), librec) == NULL)
            break;

        if(sscanf(info, "%d\t%99[^\t]\t%99[^\t]\t%c",
                  &book.bid, book.bname,
                  book.bauthor, &book.bstatus) != 4)
            continue;

        if(book.bid == id)
        {
            Found = 1;

            if(book.bstatus == 'I')
            {
                printf("\nBook is already issued!");
            }
            else if(book.bstatus == 'A')
            {
                char *last_tab = strrchr(info, '\t');

                pos = line_start + (last_tab - info) + 1;

                fseek(librec, pos, SEEK_SET);
                fputc('I', librec);

                printf("\nBook issued successfully!");
            }

            break;
        }
    }

    if(Found == 0)
        printf("\nBook ID not found!");

    fclose(librec);
}

/* Return a book */
void return_book()
{
    char info[500];
    int id, Found = 0;
    long line_start, pos;

    librec = fopen("library.txt", "r+b");

    if(librec == NULL)
    {
        printf("\nLibrary file not found!");
        return;
    }

    printf("\nEnter the Book ID to return: ");
    scanf("%d", &id);

    while(1)
    {
        line_start = ftell(librec);

        if(fgets(info, sizeof(info), librec) == NULL)
            break;

        if(sscanf(info, "%d\t%99[^\t]\t%99[^\t]\t%c",
                  &book.bid, book.bname,
                  book.bauthor, &book.bstatus) != 4)
            continue;

        if(book.bid == id)
        {
            Found = 1;

            if(book.bstatus == 'A')
            {
                printf("\nBook is already available!");
            }
            else if(book.bstatus == 'I')
            {
                char *last_tab = strrchr(info, '\t');

                pos = line_start + (last_tab - info) + 1;

                fseek(librec, pos, SEEK_SET);
                fputc('A', librec);

                printf("\nBook returned successfully!");
            }

            break;
        }
    }

    if(Found == 0)
        printf("\nBook ID not found!");

    fclose(librec);
}

/* Delete a book */
void delete_book()
{
    char info[500];
    int id, Found = 0;

    FILE *temp;

    librec = fopen("library.txt", "rb");

    if(librec == NULL)
    {
        printf("\nLibrary file not found!");
        return;
    }

    temp = fopen("temp.txt", "wb");

    if(temp == NULL)
    {
        printf("\nUnable to create temporary file!");
        fclose(librec);
        return;
    }

    printf("\nEnter the Book ID to delete: ");
    scanf("%d", &id);

    while(fgets(info, sizeof(info), librec) != NULL)
    {
        if(sscanf(info, "%d", &book.bid) == 1 &&
           book.bid == id)
        {
            Found = 1;
        }
        else
        {
            fputs(info, temp);
        }
    }

    fclose(librec);
    fclose(temp);

    if(Found == 1)
    {
        remove("library.bak");

        if(rename("library.txt", "library.bak") != 0)
        {
            remove("temp.txt");
            printf("\nUnable to replace library file!");
            return;
        }

        if(rename("temp.txt", "library.txt") != 0)
        {
            rename("library.bak", "library.txt");
            remove("temp.txt");

            printf("\nUnable to update library file!");
            return;
        }

        remove("library.bak");

        printf("\nBook deleted successfully!");
    }
    else
    {
        remove("temp.txt");
        printf("\nBook ID not found!");
    }
}
