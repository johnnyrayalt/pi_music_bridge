#include <stdio.h>
#include <sys/timerfd.h>
#include <poll.h>
#include <unistd.h>
#include <stdint.h>
#include <inttypes.h>

int main(void) {
    uint64_t tick_total = 0;

    int timer_fd = timerfd_create(CLOCK_MONOTONIC, 0);
    if (timer_fd == -1) {
        perror("timerfd_create");
        return 1;
    }

    struct itimerspec new_value = {0};
    new_value.it_value.tv_sec = 1;
    new_value.it_value.tv_nsec = 0;
    new_value.it_interval.tv_sec = 1;
    new_value.it_interval.tv_nsec = 0;

    int timer_ret = timerfd_settime(timer_fd, 0, &new_value, NULL);
    if (timer_ret == -1) {
        perror("timerfd_settime");
        return 1;
    }

    struct pollfd fds[1];
    fds[0].fd = timer_fd;
    fds[0].events = POLLIN;

    while (1) {
        poll(fds, 1, -1);
        if (fds[0].revents & POLLIN) {
            uint64_t counter;
            ssize_t s = read(fds[0].fd, &counter, sizeof(counter));

            if (s == -1) {
                perror("read");
                return 1;
            } else if (s != sizeof(counter)) {
                fprintf(stderr, "read: expected %zu bytes, got %zd\n", sizeof(counter), s);
                return 1;
            }

            tick_total += counter;
            printf("Tick total: %" PRIu64 "\n", tick_total);
        }
    }
}