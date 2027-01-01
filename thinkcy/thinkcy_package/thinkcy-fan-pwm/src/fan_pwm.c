cat << 'EOF' > package/fan-pwm/src/fan_pwm.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>

static volatile int keep_running = 1;
void int_handler(int dummy) { keep_running = 0; }

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <gpio_num> <duty_0_to_100> [freq_hz]\n", argv[0]);
        return 1;
    }
    int gpio = atoi(argv[1]);
    int duty = atoi(argv[2]);
    int freq = (argc >= 4) ? atoi(argv[3]) : 25;

    if (duty < 0) duty = 0;
    if (duty > 100) duty = 100;

    char path[64];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d/value", gpio);
    int fd = open(path, O_WRONLY);
    if (fd < 0) { perror("open gpio value"); return 1; }

    signal(SIGINT, int_handler);
    signal(SIGTERM, int_handler);

    int period_us = 1000000 / freq;
    int on_us = (period_us * duty) / 100;
    int off_us = period_us - on_us;

    while (keep_running) {
        if (duty == 0) {
            write(fd, "0", 1);
            usleep(500000);
        } else if (duty == 100) {
            write(fd, "1", 1);
            usleep(500000);
        } else {
            write(fd, "1", 1);
            usleep(on_us);
            write(fd, "0", 1);
            usleep(off_us);
        }
    }
    write(fd, "0", 1);
    close(fd);
    return 0;
}
EOF
