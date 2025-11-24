#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main() {

    int fd;
    char buffer[100];

    // --- CREATE / OPEN FILE ---
    fd = creat("sample.txt", 0777);   // create a file
    if (fd < 0) {
        printf("Error creating file!\n");
        return 1;
    }
    printf("File created successfully.\n");

    close(fd);

    // Open file for writing
    fd = open("sample.txt", O_WRONLY);
    if (fd < 0) {
        printf("Error opening file!\n");
        return 1;
    }

    // --- WRITE TO FILE ---
    write(fd, "Hello from UNIX system calls!\n", 31);
    printf("Data written successfully.\n");
    close(fd);

    // --- READ FROM FILE ---
    fd = open("sample.txt", O_RDONLY);
    if (fd < 0) {
        printf("Error opening file for reading!\n");
        return 1;
    }

    read(fd, buffer, sizeof(buffer));
    printf("File Content:\n%s\n", buffer);
    close(fd);

    // --- DELETE FILE ---
    if (unlink("sample.txt") == 0)
        printf("File deleted successfully.\n");
    else
        printf("Error deleting file.\n");

    return 0;
}

