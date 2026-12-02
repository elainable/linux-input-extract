#ifndef LIEX_HANDLER_HEADER
#define LIEX_HANDLER_HEADER

#include <stdint.h>
#include <unistd.h>

struct liex_data {
    ssize_t trig_sec;
    ssize_t trig_usec;

    uint16_t code;
    int32_t value;
};

struct liex_handler {
    int fd;
};

struct liex_handler *liex_handler_create(char *ev_path);
void liex_handler_free(struct liex_handler *handler);

int liex_handler_extract_once(struct liex_handler* handler, struct liex_data *out);
void liex_handler_drain(struct liex_handler* handler);

#endif
