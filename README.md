# Linux System Monitor

A lightweight command-line system monitoring tool written in C for Linux.

Linux System Monitor allows users to view important system information and monitor resource usage directly from the terminal.

## Features

- **CPU Information:** Displays CPU model and the number of logical processors.
- **CPU Usage:** Displays current CPU utilization.
- **Memory Usage:** Displays total, used, and available RAM.
- **System Uptime:** Shows how long the system has been running.
- **Process Monitoring:** Displays running processes, their PIDs, and memory usage.
- **Live Monitoring:** Continuously refreshes CPU and memory statistics.

## Requirements

- A Linux-based operating system.
- GCC compiler.
- GNU Make.

## Installation

### 1. Clone the repository

```bash
git clone YOUR_GITHUB_REPOSITORY_LINK
```

### 2. Open the project directory

```bash
cd linux-system-monitor
```

### 3. Build the project

```bash
make
```

### 4. Run the application

```bash
./linux-monitor
```

## How It Works

The application retrieves system information from Linux's `/proc` virtual filesystem.

Some of the files used include:

- `/proc/cpuinfo` – CPU information.
- `/proc/stat` – CPU statistics.
- `/proc/meminfo` – Memory information.
- `/proc/uptime` – System uptime.
- `/proc/[PID]/status` – Individual process information.

## Limitations

- This application is currently designed for Linux systems.
- Process information may be unavailable for processes that the current user cannot access.
- CPU usage is calculated over a sampling interval.

## Future Improvements

- Improved process sorting and filtering.
- More detailed CPU and memory statistics.
- Disk usage monitoring.
- Network monitoring.
- Easier installation through precompiled binaries.

## License

This project is licensed under the MIT License.
See the LICENSE file for details.
