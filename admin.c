// Admin menu function
void adminmenu() {
    while (1) {
        printColoredText("\nAdmin Menu\n", 5);
        printColoredText("1. Add Book\n", 8);
        printColoredText("2. Delete Book\n", 8);
        printColoredText("3. Borrow Book\n", 8);
        printColoredText("4. Return Book\n", 8);
        printColoredText("5. Update Book\n", 8);
        printColoredText("6. View All Books\n", 8);
        printColoredText("7. Search Books\n", 8);
        printColoredText("8. Back to Main Menu\n", 8);

        int choice = getvalidoption(1, 8);

        switch (choice) {
            case 1: 
			addbook(); 
			break;
            case 2: 
			deletebook(); 
			break;
            case 3: 
			borrow();
			break;
            case 4: 
			returnbook();
			break;
            case 5: 
			update(); 
			break;
            case 6:
			view(); 
			break;
            case 7: 
			search(); 
			break;
            case 8: 
			return;  // Return to main menu
            default: 
			printColoredText("Invalid choice. Please try again.\n", 4);
        }
    }
}

// User menu function
void usermenu() {
    while (1) {
        printColoredText("\nUser Menu\n", 5);
        printColoredText("1. Borrow Book\n", 8);
        printColoredText("2. Return Book\n", 8);
        printColoredText("3. View All Books\n", 8);
        printColoredText("4. Search Books\n", 8);
        printColoredText("5. Back to Main Menu\n", 8);

        int choice = getvalidoption(1, 5);

        switch (choice) {
            case 1: 
			borrow(); 
			break;
            case 2: 
			returnbook();
			break;
            case 3:
			view();
			break;
            case 4: 
			search();
			break;
            case 5:
			return;  // Return to main menu
            default: 
			printColoredText("Invalid choice. Please try again.\n", 4);
        }
    }
}

int login() {
    char enteredPassword[20];
    char storedPassword[20];
    int correctPassword = 0;
    int count = 0;

   // Read the password from the file
    if (!readPasswordFromFile(storedPassword)) {
        // If no password file, prompt the user to set a new password
        printf("New password for the admin: ");
        scanf("%s", &storedPassword);
        savePasswordToFile(storedPassword);  // Save the new password to file
        printf("New password saved.\n");
    }

    // Loop to attempt password entry
    while (count < 3) {
            printf("Enter password: ");
            scanf("%s", &enteredPassword);
            
            if (strcmp(enteredPassword, storedPassword) == 0) {
                printf("Login successful!\n");
                return 1; // Admin access granted
            } else {
                count++;
                printf("Incorrect password.Remaining Attempts %d\n", 3 - count);
            }
    }
    printf("\nToo many incorrect attempts. Returning to Main Menu.\n");
    return 0;
}

// Main menu function
void mainmenu() {
	printColoredText(" Welcome to the Library Management System\n", 9);
    while (1) {
        printColoredText("\n1. Admin Login\n", 8);
        printColoredText("2. User Access\n", 8);
        printColoredText("3. Logout\n", 8);

        int choice = getvalidoption(1, 3);

        switch (choice) {
            case 1:
                if (login()) {
                    adminmenu();
                }
                break;
            case 2:
                usermenu();
                break;
            case 3:
                printColoredText("Logging out... Goodbye!\n", 2);
                return;  // Exit program
            default:
                printColoredText("Invalid choice. Please try again.\n", 4);
        }
    }
}

