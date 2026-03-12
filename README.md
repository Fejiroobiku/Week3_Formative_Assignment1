Week 3 Formative Assignment 1 – Project Summary
Student: DR
Location: Kigali, Rwanda
Date: March 12, 2026
This document summarizes the four projects completed as part of Week 3 Formative Assignment 1. Each project focused on different aspects of systems programming, performance optimization, and low-level OS interaction.
Project 1: Investigating a Suspicious Binary
Objective
Investigate an unknown executable (data_sync) without executing it, by creating a similar program and performing static analysis.
Main Tasks

Wrote a simple file synchronization utility in C that copies regular files from a source directory to a destination directory
Handled portability issues (e.g. d_type / DT_REG not available on MinGW → switched to stat() + S_ISREG())
Compiled on Linux and performed static ELF analysis using:
file, readelf -h, readelf -S, nm -D, objdump -T, strings


Key Findings

Dynamically linked ELF 64-bit PIE executable depending only on libc.so.6
Imported functions limited to filesystem operations (opendir, readdir, stat, fopen, fread, fwrite, etc.)
No network, process creation, or suspicious imports → benign file-copy tool

Deliverables

Source: data_sync.c
Binary: data_sync.exe (Linux naming convention)
Test run logs showing correct file copying
Forensic report concluding the binary is a legitimate lightweight sync utility

Project 2: System Call Monitoring Tool
Objective
Understand OS interaction of a file backup/logging program using strace.
Main Tasks

Created backup_logger.c that:
Creates a directory (mkdir)
Writes log file with timestamp (fopen, fprintf, fclose)
Creates config file
Reads and prints log content

Ran under strace -o strace_output.log
Analyzed file-related and process-related system calls

Key System Calls Observed

File: mkdir, openat, write, read, close
Process: exit_group, brk/mmap (memory), clock_gettime (time)

Deliverables

Source: backup_logger.c
strace log: strace_output.log
Summary table explaining each relevant syscall and its purpose

Project 3: Building a Python Performance Extension
Objective
Optimize slow Python numeric computation using a CPython C extension.
Main Tasks

Pure Python benchmark: mean + sample variance on large float array (~20M elements)
C extension (faststats.c) using NumPy C-API for direct buffer access
Built with setup.py (or pyproject.toml) and pip install -e .
Compared performance: pure list loop vs NumPy vs C extension

Results (example run – 20 million elements)

Pure Python list: ~1.03 s
NumPy vectorized: ~0.062 s (~16.6× faster)
C extension: ~0.042 s (~24.5× faster than pure Python)

Deliverables

Pure Python: benchmark.py / stats.py
C extension: faststats.c + faststats*.so
Build script: setup.py
Benchmark results showing significant speedup
Explanation of why C is fastest (direct memory access, no Python overhead)

Project 4: Server Monitoring with Signal Handling
Objective
Create a background service that responds to Unix signals.
Main Tasks

monitor_service.c runs continuously, printing status every 5 seconds
Handles three signals using sigaction():
SIGINT  → graceful shutdown
SIGUSR1 → print status + uptime (continues running)
SIGTERM → emergency shutdown

Demonstrated with kill -USR1, kill -INT, kill -TERM

Demonstration Highlights

Started in background: ./monitor_service &
Periodic messages with uptime
SIGUSR1 → status report without stopping
SIGINT / SIGTERM → clean exit messages

Deliverables

Source: monitor_service.c
Compilation: gcc -o monitor_service monitor_service.c -Wall -Wextra
Terminal logs showing startup, periodic output, signal responses, and shutdown


Overall Summary
These four projects covered:

Static binary analysis & portability
System call tracing & interpretation
Performance optimization via C extensions
Signal handling in long-running processes