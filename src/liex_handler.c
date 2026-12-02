#include "liex_handler.h"

#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>
#include <linux/input.h>

struct liex_handler *liex_handler_create(char *ev_path) {
    int fd = open(ev_path, O_RDONLY | O_NONBLOCK);

    if (fd < 0) {
        return NULL;
    }

    struct liex_handler *reader = malloc(sizeof(struct liex_handler));

    if (reader == NULL) {
        close(fd);
        return NULL;
    }

    reader->fd = fd;

    return reader;
}

void liex_handler_free(struct liex_handler *reader) {
    close(reader->fd);
    free(reader);
}

int liex_handler_extract_once(struct liex_handler* reader, struct liex_data *out) {
    struct input_event ev;

    for (;;) {
        ssize_t n = read(reader->fd, &ev, sizeof ev);

        if (n < 0) {
            break;
        }

        if (n != sizeof ev)
            break;

        if (ev.type != EV_KEY)
            continue;

        out->trig_sec = ev.time.tv_sec;
        out->trig_usec = ev.time.tv_usec;

        return 0;
    }

    return 1;
}

