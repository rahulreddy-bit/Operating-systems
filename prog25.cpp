#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>

int main() {
    int fd;
    char buffer[50];
    struct stat fileStat;

   
    fd = open("demo.txt", O_CREAT | O_RDWR, 0777);
    if (fd < 0) {
        printf("Error opening file!\n");
        return 1;
    }
    printf("File opened successfully.\n");

   
    write(fd, "Hello UNIX System Calls!", 25);
    printf("Data written.\n");

   
    lseek(fd, 0, SEEK_SET); 

    
    read(fd, buffer, 25);
    buffer[25] = '\0';
    printf("Read Data: %s\n", buffer);

    
    int flags = fcntl(F_GETFL);
    printf("File Flags: %d\n", flags);

    
    if (stat("demo.txt", &fileStat) < 0) {
        printf("stat failed!\n");
        return 1;
    }

    printf("\n--- File Information ---\n");
    printf("File Size: %ld bytes\n", fileStat.st_size);
    printf("Permissions: %o\n", fileStat.st_mode & 0777);
    printf("Inode Number: %lu\n", fileStat.st_ino);

    close(fd);

   
    DIR *d;
    struct dirent *dir;

    d = opendir(".");
    if (d) {
        printf("\n--- Directory Listing ---\n");
        while ((dir = readdir(d)) != NULL) {
            printf("%s\n", dir->d_name);
        }
        closedir(d);
    } else {
        printf("Unable to open directory.\n");
    }

    return 0;
}

