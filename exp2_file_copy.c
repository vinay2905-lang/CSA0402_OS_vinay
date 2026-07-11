#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main() {
    char source_path[256], dest_path[256];
    int src_fd, dest_fd;
    ssize_t bytes_read, bytes_written;
    char buffer[BUFFER_SIZE];

    // Get file paths from user
    printf("Enter the source file path: ");
    if (scanf("%255s", source_path) != 1) {
        printf("Error reading source path.\n");
        return 1;
    }
    printf("Enter the destination file path: ");
    if (scanf("%255s", dest_path) != 1) {
        printf("Error reading destination path.\n");
        return 1;
    }

    // Open source file for reading
    src_fd = open(source_path, O_RDONLY);
    if (src_fd < 0) {
        perror("Error opening source file");
        return 1;
    }

    // Open destination file for writing (create if it doesn't exist, truncate if it does)
    // Permission 0644 (Read/Write for owner, Read for group/others)
    dest_fd = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) {
        perror("Error opening/creating destination file");
        close(src_fd);
        return 1;
    }

    // Copy content in chunks
    printf("Copying content...\n");
    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("Error writing to destination file");
            close(src_fd);
            close(dest_fd);
            return 1;
        }
    }

    if (bytes_read < 0) {
        perror("Error reading from source file");
    } else {
        printf("File copy completed successfully!\n");
    }

    // Close both file descriptors
    close(src_fd);
    close(dest_fd);

    return 0;
}
