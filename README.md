# Week 3 Formative Assignment 1 – Project Summary





## Project Overview

| Project | Title                                | Focus Area                          | Key Technologies / Tools              |
|-------|--------------------------------------|-------------------------------------|----------------------------------------|
| 1     | Investigating a Suspicious Binary    | Static binary analysis              | C, ELF, readelf, objdump, nm, strings  |
| 2     | System Call Monitoring Tool          | OS interaction & tracing            | C, strace                              |
| 3     | Building a Python Performance Extension | Performance optimization         | Python, C extension, NumPy C-API       |
| 4     | Server Monitoring with Signal Handling | Signal handling & daemon basics   | C, sigaction, kill                     |

---

## Project 1: Investigating a Suspicious Binary

**Objective**  
Statically analyze an unknown executable (`data_sync`) without running it by implementing a similar program and inspecting the resulting ELF binary.

**Key Work**
- Implemented a portable file synchronization tool in C  
- Handled cross-platform differences (`d_type` unavailable on MinGW → used `stat()` + `S_ISREG()`)  
- Performed static analysis on Linux with:  
  `file`, `readelf -h`, `readelf -S`, `nm -D`, `objdump -T`, `strings`

**Findings**
- Dynamically linked 64-bit PIE ELF executable  
- Depends only on `libc.so.6`  
- Imports limited to filesystem functions (`opendir`, `readdir`, `stat`, `fopen`, `fread`, `fwrite`, …)  
- No network, execution, or suspicious behavior → **benign lightweight sync utility**

**Deliverables**
- `data_sync.c`  
- Compiled binary `data_sync`  
- Test logs showing correct file copying  
- Forensic report (static analysis conclusion)

---

## Project 2: System Call Monitoring Tool

**Objective**  
Observe and document the system calls made by a simple file backup/logging program using `strace`.

**Key Work**
- Created `backup_logger.c` that:
  - Creates directory (`mkdir`)
  - Writes timestamped log file
  - Creates config file
  - Reads and displays log content
- Captured trace: `strace -o strace_output.log ./backup_logger`
- Analyzed file I/O and process-related syscalls

**Main System Calls Observed**

| Category   | Calls observed                          | Purpose                                      |
|------------|-----------------------------------------|----------------------------------------------|
| File       | `mkdir`, `openat`, `write`, `read`, `close` | Directory & file creation, writing, reading  |
| Process    | `exit_group`, `brk`/`mmap`, `clock_gettime` | Program exit, memory allocation, timestamps  |

**Deliverables**
- `backup_logger.c`
- `strace_output.log`
- Summary table of relevant system calls

---

## Project 3: Building a Python Performance Extension

**Objective**  
Accelerate slow Python numeric computation (mean + sample variance on large arrays) using a CPython C extension.

**Key Work**
- Pure Python reference implementation
- C extension (`faststats.c`) using NumPy C-API for direct buffer access
- Built with `setup.py` and `pip install -e .`
- Benchmarked on 20 million elements

**Benchmark Results** (20,000,000 elements)

| Implementation          | Time     | Speedup vs Pure Python |
|-------------------------|----------|------------------------|
| Pure Python (list loop) | ~1.03 s  | 1×                     |
| NumPy (vectorized)      | ~0.062 s | ~16.6×                 |
| C extension             | ~0.042 s | ~24.5×                 |

**Deliverables**
- `benchmark.py`
- `faststats.c` + compiled `.so`
- `setup.py`
- Performance explanation (direct memory access, no Python overhead)

---

## Project 4: Server Monitoring with Signal Handling

**Objective**  
Implement a long-running background service that responds to Unix signals.

**Key Work**
- `monitor_service.c` prints status every 5 seconds
- Uses `sigaction()` to handle:
  - `SIGINT`  → graceful shutdown
  - `SIGUSR1` → print status + uptime (non-terminating)
  - `SIGTERM` → emergency shutdown

**Demonstration Commands**

```bash
# Start in background
./monitor_service &

# Status request
kill -USR1 <pid>

# Graceful shutdown
kill -INT <pid>

# Emergency shutdown
kill -TERM <pid>
