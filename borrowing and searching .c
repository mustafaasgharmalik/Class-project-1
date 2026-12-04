// Borrow Book function
void borrow() {
    FILE *file = fopen("books.txt", "r");
    FILE *tempfile = fopen("temp.txt", "w");
    struct book book;
    int reg, found = 0;

    if (file == NULL ) {
        printf("Error opening file books.txt.");
        return;
    }
    if (tempfile == NULL ) {
        printf("Error opening file temp.txt.");
        return;
    }

    printf("Enter registration number: ");
    scanf("%d", &reg);
    getchar(); // Consume newline

    while (fscanf(file, "%d|%49[^|]|%19[^|]|%d|%d|%d\n", &book.registration, book.title, book.author, &book.status, &book.quantity,&book.maxquantity) != EOF) {
        if (book.registration == reg) {
            found = 1;
            if (book.quantity > 0) {
                book.quantity--; // Decrease quantity
                if (book.quantity == 0) {
                    book.status = false; // Mark as unavailable when quantity is 0
                }
                printf("Book borrowed successfully!\nEnjoy!\n");
            } else {
                printf("No copies available for borrowing.\n");
            }
        }
        fprintf(tempfile, "%d|%s|%s|%d|%d|%d\n", book.registration, book.title, book.author, book.status, book.quantity,book.maxquantity);
    }

    fclose(file);
    fclose(tempfile);

    if (found) {
        remove("books.txt");
        rename("temp.txt", "books.txt");
    } else {
        remove("temp.txt");
        printf("No results matching registration number.\n");
    }
}

// Return Book function
void returnbook() {
    FILE *file = fopen("books.txt", "r");
    FILE *tempfile = fopen("temp.txt", "w");
    struct book book;
    int reg, found = 0;

    if (file == NULL || tempfile == NULL) {
        printf("Error opening file.");
        return;
    }

    printf("Enter registration number: ");
    scanf("%d", &reg);
    getchar(); // Consume newline

    while (fscanf(file, "%d|%49[^|]|%19[^|]|%d|%d|%d\n", &book.registration, book.title, book.author, &book.status, &book.quantity,&book.maxquantity) != EOF) {
        if (book.registration == reg) {
            found = 1;
            if (book.quantity<book.maxquantity ) {
                book.status = true; // Mark as returned
                book.quantity++; // Increase quantity
                printf("Book returned successfully!\n");
            } else {
                printf("All copies already returned.\n");
            }
        }
        fprintf(tempfile, "%d|%s|%s|%d|%d|%d\n", book.registration, book.title, book.author, book.status, book.quantity,book.maxquantity);
    }

    fclose(file);
    fclose(tempfile);

    if (found) {
        remove("books.txt");
        rename("temp.txt", "books.txt");
    } else {
        remove("temp.txt");
        printf("No results matching registration number.\n");
    }
}

// Search function
void search() {
    int found = 0;
    FILE *file = fopen("books.txt", "r");
    struct book book;
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    int search, reg, av;
    char t[50], auth[20];
    printf("Search for book by:\n1. Registration number\n2. Title\n3. Author\n4. Availability\n");
    printf("Enter Your Choice: ");
    scanf("%d", &search);
    getchar(); // Consume newline
        switch (search) {
        case 1:
            printf("Enter Book Registration Number: ");
            scanf("%d", &reg);
            getchar();
            fseek(file, 0, SEEK_SET);
            found = 0;
            printf("\n%-10s | %-49s | %-19s | %-12s | %-8s | %-12s\n", "Reg No", "Title", "Author", "Status", "Quantity","MAX Quantity");
            printf("------------------------------------------------------------------------------------------------------------------------------\n");
            while (fscanf(file, "%d|%49[^|]|%19[^|]|%d|%d|%d\n", &book.registration, book.title, book.author, &book.status, &book.quantity,&book.maxquantity) != EOF) {
                if (book.registration == reg) {
                    found = 1;
                    printf("%-10d | %-49s | %-19s | %-12s | %-8d | %-12d\n", book.registration, book.title, book.author, book.status?"Available":"Unavailable", book.quantity,book.maxquantity);
                }
            }
            break;
        case 2:
            printf("Enter Book Title: ");
            fgets(t, sizeof(t), stdin);
            t[strcspn(t, "\n")] = '\0';
            fseek(file, 0, SEEK_SET);
            found = 0;
            printf("\n%-10s | %-49s | %-19s | %-12s | %-8s | %-12s\n", "Reg No", "Title", "Author", "Status", "Quantity","MAX Quantity");
            printf("------------------------------------------------------------------------------------------------------------------------------\n");
            while (fscanf(file, "%d|%49[^|]|%19[^|]|%d|%d|%d\n", &book.registration, book.title, book.author, &book.status, &book.quantity,&book.maxquantity) != EOF) {
                if (strcmp(book.title, t) == 0) {
                    found = 1;
                    printf("%-10d | %-49s | %-19s | %-12s | %-8d | %-12d\n", book.registration, book.title, book.author, book.status?"Available":"Unavailable", book.quantity,book.maxquantity);
                }
            }
            break;
        case 3:
            printf("Enter Book Author: ");
            fgets(auth, sizeof(auth), stdin);
            auth[strcspn(auth, "\n")] = '\0';
            fseek(file, 0, SEEK_SET);
            found = 0;
            printf("\n%-10s | %-49s | %-19s | %-12s | %-8s | %-12s\n", "Reg No", "Title", "Author", "Status", "Quantity","MAX Quantity");
            printf("------------------------------------------------------------------------------------------------------------------------------\n");
            while (fscanf(file, "%d|%49[^|]|%19[^|]|%d|%d|%d\n", &book.registration, book.title, book.author, &book.status, &book.quantity,&book.maxquantity) != EOF) {
                if (strcmp(book.author, auth) == 0) {
                    found = 1;
					printf("%-10d | %-49s | %-19s | %-12s | %-8d | %-12d\n", book.registration, book.title, book.author,book.status? "Available" :"Unavailable", book.quantity,book.maxquantity);                }
            }
            break;
        case 4:
            printf("Enter Availability (1 for Available, 0 for Unavailable): ");
            scanf("%d", &av);
            fseek(file, 0, SEEK_SET);
            found = 0;
            printf("\n%-10s | %-49s | %-19s | %-12s | %-8s | %-12s\n", "Reg No", "Title", "Author", "Status", "Quantity","MAX Quantity");
            printf("------------------------------------------------------------------------------------------------------------------------------\n");
            while (fscanf(file, "%d|%49[^|]|%19[^|]|%d|%d|%d\n", &book.registration, book.title, book.author, &book.status, &book.quantity,&book.maxquantity) != EOF) {
                if (book.status == av) {
                    found = 1;
					printf("%-10d | %-49s | %-19s | %-12s | %-8d | %-12d\n", book.registration, book.title, book.author,book.status?"Available":"Unavailable", book.quantity,book.maxquantity);}
            break;
        default:
            printf("Invalid search option.\n");
            break;
        }
    }

    if (!found) {
        printf("No books found matching the criteria.\n");
    }

    fclose(file);
}

// View all books
void view() {
    FILE *file = fopen("books.txt", "r");
    struct book book;
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("\n%-10s | %-49s | %-19s | %-12s | %-8s | %-12s\n", "Reg No", "Title", "Author", "Status", "Quantity","MAX Quantity");
    printf("------------------------------------------------------------------------------------------------------------------------------\n");

    while (fscanf(file, "%d|%49[^|]|%19[^|]|%d|%d|%d\n", &book.registration, book.title, book.author, &book.status, &book.quantity,&book.maxquantity) != EOF) {
        printf("%-10d | %-49s | %-19s | %-12s | %-8d | %-12d\n", book.registration, book.title, book.author,book.status?"Available":"Unavailable", book.quantity,book.maxquantity);
    }

    fclose(file);
}
int main(){
	mainmenu();
	return 0;
}
