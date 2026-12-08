# Linux Daemon Process Management in C

## 📌 Project Overview

This project demonstrates the creation and management of a Linux Daemon Process using C programming.

A daemon is a background process that runs independently of a terminal and performs tasks continuously without direct user interaction.

The project implements a custom daemon named `student_daemon` that runs in the background, periodically writes log messages, handles UNIX signals, manages its process ID (PID), and performs graceful shutdown.

## 🎯 Objectives

- Understand Linux process creation using `fork()`.
- Implement daemonization using `setsid()`.
- Detach a process from the controlling terminal.
- Run processes continuously in the background.
- Implement signal handling using `SIGTERM` and `SIGHUP`.
- Maintain and manage a PID file.
- Prevent multiple instances of the same daemon.
- Implement file handling and logging.
- Perform resource cleanup during termination.

## 🛠️ Technologies Used

- **Programming Language:** C
- **Operating System:** Linux (Ubuntu / WSL)
- **Compiler:** GCC
- **Concepts:** Linux System Programming, Process Management, Signals, File Handling, Daemon Processes

## ⚙️ Key Features

### 1. Process Creation and Daemonization
- Uses `fork()` to create a child process.
- Uses `setsid()` to create a new session.
- Uses a second `fork()` to complete traditional daemonization.
- Runs independently of the terminal.

### 2. Background Execution
- Runs continuously without user interaction.
- Performs periodic operations in the background.
- Writes log entries at regular intervals.

### 3. Signal Handling
- **SIGTERM:** Performs graceful shutdown.
- **SIGHUP:** Handles a reload-type event without terminating the daemon.

### 4. PID Management
- Stores the daemon process ID in a PID file.
- Allows process identification and monitoring.
- Removes the PID file during shutdown.

### 5. Logging
- Maintains a log file to monitor daemon activity.
- Records periodic status messages.
- Helps track daemon execution.

### 6. Duplicate Instance Prevention
- Prevents multiple instances from running simultaneously.
- Uses process/lock management to control daemon execution.

## 📂 Project Structure

```text
Linux-Daemon/
│
├── student_daemon.c
├── Makefile
└── README.md
```

## 🚀 Compilation and Execution

**Step 1: Clone the repository**

```bash
git clone <your-repository-url>
cd Linux-Daemon
```

**Step 2: Compile the program**

```bash
gcc -Wall -Wextra -O2 student_daemon.c -o student_daemon
```

**Step 3: Start the daemon**

```bash
./student_daemon
```

## 🧪 Testing and Monitoring

**Check whether the daemon is running:**

```bash
pgrep -a student_daemon
```

**Check the PID:**

```bash
cat /tmp/student_daemon.pid
```

**Monitor daemon logs:**

```bash
tail -f /tmp/student_daemon.log
```

**Send SIGHUP signal:**

```bash
kill -HUP $(cat /tmp/student_daemon.pid)
```

**Gracefully terminate the daemon:**

```bash
kill -TERM $(cat /tmp/student_daemon.pid)
```

**Verify process termination:**

```bash
pgrep student_daemon
```

## 📚 Concepts Learned

- Linux process creation and process hierarchy.
- Parent and child processes.
- `fork()` and `setsid()` system calls.
- Daemon process architecture.
- Process IDs (PID), Parent Process IDs (PPID), and Session IDs (SID).
- Signal handling and graceful termination.
- File descriptors and file operations.
- Background execution and process monitoring.
- Linux system programming.

## 🔮 Future Enhancements

- Implement a systemd-managed service.
- Add configurable logging levels.
- Improve error handling and recovery.
- Implement advanced process monitoring.
- Add configuration file support.
