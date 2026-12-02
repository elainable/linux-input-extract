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

    struct liex_handler *handler = malloc(sizeof(struct liex_handler));

    if (handler == NULL) {
        close(fd);
        return NULL;
    }

    handler->fd = fd;

    return handler;
}

void liex_handler_free(struct liex_handler *handler) {
    close(handler->fd);
    free(handler);
}

int liex_handler_extract_once(struct liex_handler* handler, struct liex_data *out) {
    struct input_event ev;

    for (;;) {
        ssize_t n = read(handler->fd, &ev, sizeof ev);

        if (n < 0) {
            break;
        }

        if (n != sizeof ev)
            break;

        if (ev.type != EV_KEY)
            continue;

        out->trig_sec = ev.time.tv_sec;
        out->trig_usec = ev.time.tv_usec;
        out->code = ev.code;
        out->value = ev.value;

        return 0;
    }

    return 1;
}

void liex_handler_drain(struct liex_handler* handler) {
    struct input_event ev;

    while (read(handler->fd, &ev, sizeof ev) > 0);
}
