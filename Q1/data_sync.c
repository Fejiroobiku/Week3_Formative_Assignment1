#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

void copy_file(const char *src_path, const char *dest_path) {
    FILE *src = fopen(src_path, "rb");
    FILE *dst = fopen(dest_path, "wb");
    
    if (!src || !dst) {
        perror("File open error");
        if (src) fclose(src);
        if (dst) fclose(dst);
        return;
    }

    char buffer[4096];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        fwrite(buffer, 1, bytes_read, dst);
    }

    fclose(src);
    fclose(dst);
    printf("[SYNC] Copied: %s -> %s\n", src_path, dest_path);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_directory> <destination_directory>\n", argv[0]);
        return 1;
    }

    DIR *dir = opendir(argv[1]);
    if (!dir) {
        perror("Cannot open source directory");
        return 1;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        // Skip . and .. entries
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Build full source path
        char src_path[1024];
        snprintf(src_path, sizeof(src_path), "%s/%s", argv[1], entry->d_name);

        // Check if it's a regular file (works on Windows + Linux)
        struct stat st;
        if (stat(src_path, &st) == 0 && S_ISREG(st.st_mode)) {
            // Build destination path
            char dst_path[1024];
            snprintf(dst_path, sizeof(dst_path), "%s/%s", argv[2], entry->d_name);

            copy_file(src_path, dst_path);
        }
    }

    closedir(dir);
    printf("Data synchronization completed.\n");
    return 0;
}