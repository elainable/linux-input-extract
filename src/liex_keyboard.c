#include "liex_keyboard.h"

#include <fcntl.h>
#include <glob.h>
#include <linux/input.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define DEV_INPUT_EVENTS "/dev/input/event*"

static int has_key(const unsigned char *bits, int key) {
    return !!(bits[key / 8] & (1 << (key % 8)));
}

static int is_keyboard(const char *path) {
    unsigned char bits[KEY_MAX / 8 + 1] = {0};
    int fd = open(path, O_RDONLY);

    if (fd < 0) {
        perror(path);
        return 0;
    }

    int err = ioctl(fd, EVIOCGBIT(EV_KEY, sizeof bits), bits);
    close(fd);

    return err >= 0 && has_key(bits, KEY_A) && has_key(bits, KEY_SPACE);
}

struct liex_keyboard_list_data *liex_keyboard_list(void) {
    glob_t found;

    if (glob(DEV_INPUT_EVENTS, 0, NULL, &found) != 0)
        return NULL;

    char **list = calloc(found.gl_pathc + 1, sizeof *list);
    char **next = list;

    for (char **path = found.gl_pathv; list && *path; path++)
        if (is_keyboard(*path) && (*next = strdup(*path)))
            next++;

    globfree(&found);

    struct liex_keyboard_list_data *data = malloc(sizeof(struct liex_keyboard_list_data));

    if (list == NULL || data == NULL) {
        free(list);
        free(data);
        return NULL;
    }

    data->keyboard_paths = list;
    data->length = next - list;

    return data;
}

void liex_keyboard_list_free(struct liex_keyboard_list_data *data) {
    for (unsigned int i = 0; i < data->length; i++)
        free(data->keyboard_paths[i]);

    free(data->keyboard_paths);
    free(data);
}
