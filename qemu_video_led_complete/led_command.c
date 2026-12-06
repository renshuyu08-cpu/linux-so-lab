#define _POSIX_C_SOURCE 200809L
#include "led_command.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/qemu_video_led.sock"
#define STATE_PATH "/tmp/qemu_video_led.state"

/* Video's on.c/off.c equivalents. GPIO mode sends a command to the
   persistent GPIO agent, which must keep the GPIO line requested. */
int led_command(int on)
{
    const char *backend = getenv("LED_BACKEND");
    if (backend && strcmp(backend, "gpio") == 0) {
        int fd = socket(AF_UNIX, SOCK_STREAM, 0);
        if (fd < 0) { perror("socket"); return 1; }

        struct sockaddr_un sa = {0};
        sa.sun_family = AF_UNIX;
        snprintf(sa.sun_path, sizeof(sa.sun_path), "%s", SOCKET_PATH);

        if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
            perror("GPIO agent connection (run ./gpio_agent first)");
            close(fd); return 1;
        }
        const char *cmd = on ? "1\n" : "0\n";
        if (write(fd, cmd, 2) != 2) {
            perror("GPIO agent write"); close(fd); return 1;
        }
        char response[16] = {0};
        ssize_t n = read(fd, response, sizeof(response)-1);
        close(fd);
        if (n <= 0 || strncmp(response, "OK", 2) != 0) {
            fprintf(stderr, "GPIO agent did not confirm output\n");
            return 1;
        }
    } else {
        /* Learning/demo mode: no hardware; stores ON/OFF in a file. */
        FILE *fp = fopen(STATE_PATH, "w");
        if (!fp) { perror(STATE_PATH); return 1; }
        fprintf(fp, "%d\n", on ? 1 : 0);
        if (fclose(fp) != 0) { perror("fclose"); return 1; }
    }
    printf("LED %s\n", on ? "ON" : "OFF");
    return 0;
}
