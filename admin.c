void update()
{
    FILE *file = fopen("books.txt", "r");
    if (file == NULL)
    {
        printf("Error opening books.txt.\n");
        return;
    }

    FILE *tempfile = fopen("temp.txt", "w");
    if (tempfile == NULL)
    {
        printf("Error opening temporary file.\n");
        fclose(file);  // **Close the original file if error occurs**
        return;
    }

    int r, found = 0;
    char quantityInput[50];

    printf("Enter registration number of the book to be updated: \n");
    scanf("%d", &r);
    getchar();  // **Clear the newline character from the buffer**

    while (fscanf(file, "%d|%49[^|]|%19[^|]|%d|%d|%d\n", &book.registration, book.title, book.author, &book.status, &book.quantity, &book.maxquantity) != EOF)
    {
        if (book.registration == r)
        {
            found = 1;
            char safetitle[50],safeauthor[20];
            strcpy(safetitle, book.title); // Copy the book title to safetitle
			strcpy(safeauthor, book.author); // Copy the book author to safeauthor
            printf("Enter updated book title: ");
            fgets(book.title, sizeof(book.title), stdin);
            book.title[strcspn(book.title, "\n")] = '\0'; // Remove trailing newline
			if(book.title[0]=='\0')
			{
				strcpy(book.title,safetitle);
			 } 

            printf("Enter updated book author: ");
            fgets(book.author, sizeof(book.author), stdin);
            book.author[strcspn(book.author, "\n")] = '\0';  // Remove trailing newline
            if(book.author[0]=='\0')
			{
				strcpy(book.author,safeauthor);
			 } 

            while (1) 
            {
            	int safequantity=book.quantity;
                printf("Enter updated book quantity: ");
                fgets(quantityInput, sizeof(quantityInput), stdin);  // Read the input as a string

                // Check if the input is a valid integer
                if (sscanf(quantityInput, "%d", &book.quantity) != 1) 
                {
                    printf("Invalid input. Please enter an integer.\n");
                    continue;  // Repeat the loop until valid input is given
                }

                // Validate the range of the quantity
                if (book.quantity < 0 || book.quantity > 999)
                {
                    printf("Invalid quantity. Please enter a number between 0 and 999.\n");
                    continue;  // Repeat the loop until valid input is given
                }

                book.maxquantity = book.quantity;
                book.status = (book.quantity > 0) ? true : false;
                break;  // Exit the loop once valid input is given
            }

            // Write updated book information to the temporary file
            fprintf(tempfile, "%d|%s|%s|%d|%d|%d\n", book.registration, book.title, book.author, book.status, book.quantity, book.maxquantity);
        }
        else
        {
            // If the book is not found, copy it as-is to the temporary file
            fprintf(tempfile, "%d|%s|%s|%d|%d|%d\n", book.registration, book.title, book.author, book.status, book.quantity, book.maxquantity);
        }
    }

    fclose(file);
    fclose(tempfile);

    if (found)
    {
        remove("books.txt");
        rename("temp.txt", "books.txt");
        printf("Book updated successfully!\n");
    }
    else
    {
        remove("temp.txt");
        printf("No results matching provided registration number.\n");
    }
}

void addbook() 
{
    struct book book;
    FILE *file = fopen("books.txt", "a");
    if (file == NULL) {
        printf("Error while opening books.txt.\n");
        return;
    }

    int reg;
	char quantityInput[50];
    book.registration = getnewregistrationn(&reg);
    getchar(); // Consume newline

    printf("Enter book title: ");
    fgets(book.title, sizeof(book.title), stdin);
    book.title[strcspn(book.title, "\n")] = '\0';  // Remove trailing newline

    printf("Enter book author: ");
    fgets(book.author, sizeof(book.author), stdin);//author[50]
    book.author[strcspn(book.author, "\n")] = '\0';  // Remove trailing newline
    
    while (1) 
            {
                printf("Enter quantity of books: ");
                fgets(quantityInput, sizeof(quantityInput), stdin);  // Read the input as a string

                // Check if the input is a valid integer
                if (sscanf(quantityInput, "%d", &book.quantity) != 1) 
                {
                    printf("Invalid input. Please enter an integer.\n");
                    continue;  // Repeat the loop until valid input is given
                }

                // Validate the range of the quantity
                if (book.quantity < 0 || book.quantity > 999)
                {
                    printf("Invalid quantity. Please enter a number between 0 and 999.\n");
                    continue;  // Repeat the loop until valid input is given
                }

                book.maxquantity = book.quantity;
                book.status = (book.quantity > 0) ? true : false;
                break;  // Exit the loop once valid input is given
            }
    fprintf(file, "%d|%s|%s|%d|%d|%d\n", book.registration, book.title, book.author, book.status, book.quantity, book.maxquantity);
    fclose(file);
    printf("Book added successfully!\n");
}

void deletebook() {
    int reg, found = 0;
    struct book book;
    FILE *file = fopen("books.txt", "r");
    if (file == NULL) {
        printf("Error while opening file books.txt.\n");
        return;
    }

    FILE *tempfile = fopen("temp.txt", "w");
    if (tempfile == NULL) {
        printf("Error while opening temporary file.\n");
        fclose(file);
        return;
    }

    printf("Enter registration number of the book to be deleted: ");
    scanf("%d", &reg);
    getchar(); // Consume the newline character

    while (fscanf(file, "%d|%49[^|]|%19[^|]|%d|%d|%d\n", &book.registration, book.title, book.author, &book.status, &book.quantity,&book.maxquantity)!= EOF) {
        if (book.registration == reg) {
            found = 1;  // Found the book to delete
        } else {
            // Write all non-matching books to the temporary file
            if(found!=1)
            fprintf(tempfile, "%d|%s|%s|%d|%d|%d\n", book.registration, book.title, book.author, book.status, book.quantity,book.maxquantity);
            else if(found==1)
            {
           	   fprintf(tempfile, "%d|%s|%s|%d|%d|%d\n", book.registration-1, book.title, book.author, book.status, book.quantity,book.maxquantity);

			}
        }
    }

    fclose(tempfile);
    fclose(file);

    if (found) {
        // Remove the og file and rename the tempo file to replace it
        remove("books.txt");
        rename("temp.txt", "books.txt");
        printf("Book removed successfully!\n");
    } else {
        // If book not found, remove the temporary file
        remove("temp.txt");
        printf("No book found with the provided registration number.\n");
    }
}
