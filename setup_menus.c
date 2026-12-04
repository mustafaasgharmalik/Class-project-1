#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<windows.h>
#include<stdbool.h>
#define username "admin"

// Stock of books (int)
struct book{
    int registration;
    char title[50];
    char author[20];
    bool status; // 0 for unavailable, 1 for available
    int quantity; // Track the quantity of each book
    int maxquantity;// inorder to make sure stock does not increase its own value
};
struct book book;
// Function Declarations
int login();
void update();
void addbook();
void deletebook();
void borrow();
void returnbook();
void search();
void view();
int getnewregistrationn();
void SetColor();
void ResetColor();
void printColoredText();
void displaySeparator();
int getvalidoption();
void mainmenu();
void adminmenu();
void usermenu();
void logout();

// Function to read the password from a file
int readPasswordFromFile(char *password) {
    FILE *file = fopen("password.txt", "r");
    if (file == NULL) {
        printf("Password file not found. Please set a new password.\n");
        return 0; // Indicates password not found
    }
    fgets(password, 20, file);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character
    fclose(file);
    return 1; // Password found successfully
}

// Function to save the password to the file
void savePasswordToFile(const char *password) {
    FILE *file = fopen("password.txt", "w");
    if (file == NULL) {
        printf("Error saving password to file.\n");
        return;
    }
    fprintf(file, "%s\n", password); // Save password with a newline
    fclose(file);
}

int getnewregistrationn(int *reg) {
    FILE *regfile = fopen("reg.txt", "r");
    if(regfile==NULL)
    {
    	*reg=0;//file doesnt exists so starting form 0
	}
	else
	{
		fscanf(regfile, "%d", reg); // Read the last registration number
        fclose(regfile);
	}
	
	(*reg)++;

    regfile = fopen("reg.txt", "w");
    if(regfile==NULL)
    {
    	printf("ERROR: reg.txt cannot be opened.");
    	return 0;
	}
        fprintf(regfile, "%d", *reg);
        fclose(regfile);

    return *reg;
}

// Function to change console text color
void SetColor(int textColor, int bgColor) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (WORD)((bgColor << 4) | textColor));
}

// Function to reset console color to default
void ResetColor() {
    SetColor(7, 0);  // Reset to white text on blaack bg
}

// Function to print colored text
void printColoredText(const char *text, int textColor) {
    SetColor(textColor, 0);  // 0 is for black background
    printf("%s", text);
    ResetColor();
}

// Function to display a separator line
void displaySeparator() {
    printColoredText("------------------------------------------------------------------------------------------------------------------------------\n", 8);  // Gray color
}

// Function to ensure a valid integer input within a range
int getvalidoption(int min, int max) {
    int option;
    while (1) {
        printf("Enter your choice: ");
        if (scanf("%d", &option) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');  // Clear the input buffer
        } else if (option < min || option > max) {
            printf("Choice out of range. Please select between %d and %d.\n", min, max);
        } else {
            return option;
        }
    }
}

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
