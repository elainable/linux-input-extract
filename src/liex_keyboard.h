#ifndef LIEX_KEYBOARD_HEADER
#define LIEX_KEYBOARD_HEADER

struct keyboard_list_data {
    char **keyboard_paths;
    unsigned int length;
};

struct keyboard_list_data *liex_keyboard_list(void);
void liex_keyboard_list_free(struct keyboard_list_data *data);

#endif
