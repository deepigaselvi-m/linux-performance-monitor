CC = gcc

CFLAGS = -Wall -Wextra

TARGET = linux-monitor

SOURCES = main.c cpu_info.c cpu_usage.c read_cpu_times.c memory_usage.c system_uptime.c process_monitor.c live_monitor.c

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

install:
	sudo cp $(TARGET) /usr/local/bin/

uninstall:
	sudo rm -f /usr/local/bin/$(TARGET)