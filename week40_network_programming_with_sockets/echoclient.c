/* echoclient.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <errno.h>
#include <unistd.h>
#include <poll.h>
#include <sys/socket.h>
#include <netdb.h>

static ssize_t send_all(int fd, const void *data, size_t n)
{
    const char *p = data;
    size_t sent = 0;
    while (sent < n) {
        ssize_t s = send(fd, p + sent, n - sent, MSG_NOSIGNAL);
        if (s < 0) { if (errno == EINTR) continue; return -1; }
        sent += (size_t)s;
    }
    return (ssize_t)sent;
}

int main(int argc, char *argv[])
{
    const char *host = (argc > 1) ? argv[1] : "localhost";
    const char *port = (argc > 2) ? argv[2] : "8080";

    struct addrinfo hints;
    memset(&hints, 0, sizeof hints);
    hints.ai_family   = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    struct addrinfo *list;
    int rc = getaddrinfo(host, port, &hints, &list);
    if (rc != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rc));
        return EXIT_FAILURE;
    }

    int fd = -1;
    for (struct addrinfo *ai = list; ai != NULL; ai = ai->ai_next) {
        fd = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (fd < 0) continue;
        if (connect(fd, ai->ai_addr, ai->ai_addrlen) == 0) break;
        close(fd);
        fd = -1;
    }
    freeaddrinfo(list);

    if (fd < 0) { perror("connect"); return EXIT_FAILURE; }

    /* Wait on both the socket and the keyboard: the server speaks first
       ("ready") and may answer several lines in one recv, so "send one
       line, then read one reply" would fall out of step. */
    struct pollfd fds[2] = {
        { .fd = fd,           .events = POLLIN },
        { .fd = STDIN_FILENO, .events = POLLIN },
    };
    nfds_t watched = 2;          /* stop watching stdin once it is done */
    bool   input_ended = false;  /* stdin reached end of file */
    char   buf[4096];

    for (;;) {
        if (poll(fds, watched, -1) < 0) {
            if (errno == EINTR) continue;
            perror("poll");
            break;
        }

        if (fds[0].revents & (POLLIN | POLLHUP | POLLERR)) {   /* the server */
            ssize_t r = recv(fd, buf, sizeof buf, 0);
            if (r < 0 && errno == EINTR) continue;
            if (r <= 0) {                /* 0: closed; < 0: reset */
                if (!input_ended) puts("server closed the connection");
                break;
            }
            fwrite(buf, 1, (size_t)r, stdout);
            fflush(stdout);
        }

        if (watched == 2 && (fds[1].revents & (POLLIN | POLLHUP))) {  /* stdin */
            ssize_t n = read(STDIN_FILENO, buf, sizeof buf);
            if (n < 0 && errno == EINTR) continue;
            if (n <= 0) {                /* end of input: tell the server */
                input_ended = true;
                watched = 1;
                shutdown(fd, SHUT_WR);
            } else if (send_all(fd, buf, (size_t)n) < 0) {
                watched = 1;             /* keep reading what the server sent */
            }
        }
    }

    close(fd);
    return EXIT_SUCCESS;
}
