#include <stdio.h>
#include <string.h>

struct Directory {
    char dname[20];
    char fname[20][20];
    int fcount;
};

int main() {
    struct Directory dir;
    int choice;
    char filename[20];

    dir.fcount = 0;

    printf("Enter Directory Name: ");
    scanf("%s", dir.dname);

    while (1) {
        printf("\n--- Single Level Directory ---\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Search File\n");
        printf("4. Display Files\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: 
            printf("Enter file name to create: ");
            scanf("%s", filename);

            strcpy(dir.fname[dir.fcount], filename);
            dir.fcount++;

            printf("File created successfully!\n");
            break;

        case 2:
            printf("Enter file name to delete: ");
            scanf("%s", filename);

            int found = 0;
            for (int i = 0; i < dir.fcount; i++) {
                if (strcmp(filename, dir.fname[i]) == 0) {
                    found = 1;
                    strcpy(dir.fname[i], dir.fname[dir.fcount - 1]);
                    dir.fcount--;
                    printf("File deleted successfully!\n");
                    break;
                }
            }
            if (!found)
                printf("File not found!\n");
            break;

        case3:
            printf("Enter file name to search: ");
            scanf("%s", filename);

            found = 0;
            for (int i = 0; i < dir.fcount; i++) {
                if (strcmp(filename, dir.fname[i]) == 0) {
                    printf("File found in directory!\n");
                    found = 1;
                    break;
                }
            }
            if (!found)
                printf("File not found!\n");
            break;

        case4:
            printf("\nDirectory: %s", dir.dname);
            printf("\nFiles:\n");
            if (dir.fcount == 0)
                printf("No files in directory\n");
            else {
                for (int i = 0; i < dir.fcount; i++)
                    printf("%s\n", dir.fname[i]);
            }
            break;

        case5:
            return 0;

        
            printf("Invalid choice!\n");
        }
    }
}

