#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <string.h>

volatile sig_atomic_t running = 1;
time_t start_time;  // for simple uptime calculation

// Signal handler for SIGINT (Ctrl+C) - graceful shutdown
static void handle_sigint(int sig) {
    (void)sig;  // explicitly mark parameter as unused
    printf("\n[Monitor Service] SIGINT received → Shutting down safely...\n");
    fflush(stdout);
    running = 0;
}

// Signal handler for SIGUSR1 - status request
static void handle_sigusr1(int sig) {
    (void)sig;
    time_t now = time(NULL);
    char *time_str = ctime(&now);
    time_str[strlen(time_str) - 1] = '\0';  // remove trailing newline

    time_t uptime = now - start_time;

    printf("[Monitor Service] SIGUSR1 received → System status requested.\n");
    printf("  Current time: %s\n", time_str);
    printf("  Uptime: %ld seconds\n", uptime);
    printf("  Status: Running normally\n");
    fflush(stdout);
}

// Signal handler for SIGTERM - emergency shutdown
static void handle_sigterm(int sig) {
    (void)sig;
    printf("\n[Monitor Service] SIGTERM received → Emergency shutdown!\n");
    fflush(stdout);
    running = 0;
}

int main(void) {
    struct sigaction sa;

    // ────────────────────────────────────────────────
    // Set up signal handlers using sigaction (preferred over signal())
    // ────────────────────────────────────────────────

    // SIGINT
    sa.sa_handler = handle_sigint;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction SIGINT");
        exit(EXIT_FAILURE);
    }

    // SIGUSR1
    sa.sa_handler = handle_sigusr1;
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction SIGUSR1");
        exit(EXIT_FAILURE);
    }

    // SIGTERM
    sa.sa_handler = handle_sigterm;
    if (sigaction(SIGTERM, &sa, NULL) == -1) {
        perror("sigaction SIGTERM");
        exit(EXIT_FAILURE);
    }

    // Ignore SIGCHLD (good practice if we ever fork)
    signal(SIGCHLD, SIG_IGN);

    start_time = time(NULL);

    printf("[Monitor Service] Started. PID = %d\n", getpid());
    printf("  Send signals with: kill -<signal> %d\n", getpid());
    printf("  Supported: SIGINT, SIGUSR1, SIGTERM\n\n");

    // Main loop
    while (running) {
        time_t now = time(NULL);
        time_t uptime = now - start_time;

        printf("[Monitor Service] System running normally... (uptime: %ld s)\n", uptime);
        fflush(stdout);
        sleep(5);
    }

    printf("[Monitor Service] Main loop exited. Goodbye.\n");
    fflush(stdout);

    return 0;
}