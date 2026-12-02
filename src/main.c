#include "liex_handler.h"
#include "liex_keyboard.h"

#include <poll.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    struct liex_keyboard_list_data *keyboards = liex_keyboard_list();

    if (keyboards == NULL || keyboards->length == 0) {
        fprintf(stderr, "no keyboards\n");
        return 1;
    }

    unsigned int length = keyboards->length;
    struct liex_handler **handlers = calloc(length, sizeof *handlers);
    struct pollfd *fds = calloc(length, sizeof *fds);

    if (handlers == NULL || fds == NULL)
        return 1;

    for (unsigned int i = 0; i < length; i++) {
        handlers[i] = liex_handler_create(keyboards->keyboard_paths[i]);

        fds[i].fd = handlers[i] ? handlers[i]->fd : -1;
        fds[i].events = POLLIN;
    }

    while (poll(fds, length, -1) > 0) {
        for (unsigned int i = 0; i < length; i++) {
            struct liex_data data;

            if (fds[i].revents & POLLIN)
                while (liex_handler_extract_once(handlers[i], &data) == 0)
                    printf("%s sec: %zd usec: %zd\n", keyboards->keyboard_paths[i],
                           data.trig_sec, data.trig_usec);

            if (fds[i].revents & (POLLERR | POLLHUP | POLLNVAL))
                fds[i].fd = -1;
        }
    }

    for (unsigned int i = 0; i < length; i++)
        if (handlers[i] != NULL)
            liex_handler_free(handlers[i]);

    free(fds);
    free(handlers);
    liex_keyboard_list_free(keyboards);

    return 0;
}
