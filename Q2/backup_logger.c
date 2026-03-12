#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

int main() {
    printf("=== Backup Logger Started ===\n");

    // 1. File creation – create directory
    if (mkdir("backup_logs", 0755) == 0) {
        printf("Directory 'backup_logs' created.\n");
    } else {
        perror("mkdir");
    }

    // 2. Create and write log file (writing logs)
    FILE *log = fopen("backup_logs/backup.log", "w");
    if (log) {
        time_t now = time(NULL);
        fprintf(log, "Backup started at: %s", ctime(&now));
        fprintf(log, "Files backed up: document.txt, config.ini, image.jpg\n");
        fprintf(log, "Status: SUCCESS\n");
        fclose(log);
        printf("Log file written successfully.\n");
    }

    // 3. Create another file (config.ini)
    FILE *config = fopen("backup_logs/config.ini", "w");
    if (config) {
        fprintf(config, "[backup]\npath=/home/user/data\ninterval=30\n");
        fclose(config);
        printf("Config file created.\n");
    }

    // 4. Read the log file back (reading files)
    FILE *read_log = fopen("backup_logs/backup.log", "r");
    if (read_log) {
        char line[256];
        printf("\n=== Content of backup.log ===\n");
        while (fgets(line, sizeof(line), read_log)) {
            printf("%s", line);
        }
        fclose(read_log);
    }

    printf("\nBackup logger completed.\n");
    return 0;
}