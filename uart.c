#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

static int uart_fd = -1;

void uart_init(const char * device) {
    uart_fd = open(device, O_RDWR | O_NOCTTY | O_NDELAY);
    if(uart_fd == -1) {
        perror("Failed to open UART");
        return;
    }

    struct termios options;
    tcgetattr(uart_fd, &options);
    cfsetispeed(&options, B9600); // CRITICAL: Must be 9600
    cfsetospeed(&options, B9600);
    
    options.c_cflag |= (CLOCAL | CREAD | CS8);
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options.c_iflag &= ~(IXON | IXOFF | IXANY | ICRNL | INLCR);
    options.c_oflag &= ~OPOST;

    tcsetattr(uart_fd, TCSANOW, &options);
    
    // Set to non-blocking so it doesn't freeze LVGL
    fcntl(uart_fd, F_SETFL, FNDELAY);
}

int uart_read_data(char * buffer, int max_len) {
    if (uart_fd < 0) return -1;
    return read(uart_fd, buffer, max_len);
}