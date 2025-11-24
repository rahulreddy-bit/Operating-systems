#include <stdio.h>
#include <string.h>

struct Directory {
    char dname[20];
    char fname[20][20];
    int fcount;
};

int main() {
    struct Directory dir[10];
    int userCount = 0;
    int choice, i, j;
    char dirname[20], filename[20];

    while (1) {
        printf("\n--- TWO LEVEL DIRECTORY STRUCTURE ---\n");
        printf("1. Create User Directory\n");
        printf("2. Create File in User Directory\n");
        printf("3. Search File in User Directory\n");
        printf("4. Display All Directories & Files\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1: // Create user directory
            printf("Enter user directory name: ");
            scanf("%s", dirname);

            strcpy(dir[userCount].dname, dirname);
            dir[userCount].fcount = 0;
            userCount++;

            printf("User directory created successfully!\n");
            break;

        case 2: // Create file inside directory
            printf("Enter user directory name: ");
            scanf("%s", dirname);

            for (i = 0; i < userCount; i++) {
                if (strcmp(dirname, dir[i].dname) == 0) {
                    printf("Enter file name to create: ");
                    scanf("%s", filename);

                    strcpy(dir[i].fname[dir[i].fcount], filename);
                    dir[i].fcount++;

                    printf("File created successfully!\n");
                    break;
                }
            }
            if (i == userCount)
                printf("User directory not found!\n");
            break;

        case 3: // Search file
            printf("Enter user directory name: ");
            scanf("%s", dirname);

            printf("Enter file name to search: ");
            scanf("%s", filename);

            for (i = 0; i < userCount; i++) {
                if (strcmp(dirname, dir[i].dname) == 0) {

                    for (j = 0; j < dir[i].fcount; j++) {
                        if (strcmp(filename, dir[i].fname[j]) == 0) {
                            printf("File found under user directory!\n");
                            goto end_search;
                        }
                    }
                    printf("File not found in this user directory.\n");
                    goto end_search;
                }
            }
            printf("User directory not found!\n");

        end_search:
            break;

        case 4: // Display all directories
            printf("\n--- TWO LEVEL DIRECTORY CONTENTS ---\n");
            for (i = 0; i < userCount; i++) {
                printf("\nUser Directory: %s\n", dir[i].dname);
                printf("Files:\n");

                if (dir[i].fcount == 0)
                    printf("  No files\n");
                else {
                    for (j = 0; j < dir[i].fcount; j++)
                        printf("  %s\n", dir[i].fname[j]);
                }
            }
            break;

        case 5:
            return 0;

        default:
            printf("Invalid choice!\n");
        }
    }
}

