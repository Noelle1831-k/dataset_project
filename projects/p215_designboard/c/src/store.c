#include "app.h"

void canvas_init(Canvas *canvas) {
    canvas->width = 0;
    canvas->height = 0;
    canvas->count = 0;
    canvas->next_layer = 0;
    canvas->link_count = 0;
}

int canvas_ready(const Canvas *canvas) {
    return canvas->width > 0 && canvas->height > 0;
}

void canvas_reset(Canvas *canvas, int width, int height) {
    canvas->width = width;
    canvas->height = height;
    canvas->count = 0;
    canvas->next_layer = 0;
    canvas->link_count = 0;
}

Element *find_element(Canvas *canvas, const char *id) {
    int index = 0;
    while (index < canvas->count) {
        if (strcmp(canvas->elems[index].id, id) == 0) {
            return &canvas->elems[index];
        }
        index++;
    }
    return NULL;
}

int has_element(const Canvas *canvas, const char *id) {
    int index = 0;
    while (index < canvas->count) {
        if (strcmp(canvas->elems[index].id, id) == 0) {
            return 1;
        }
        index++;
    }
    return 0;
}

void insert_element(Canvas *canvas, const Element *elem) {
    if (canvas->count >= MAX_ELEMS) {
        return;
    }
    canvas->elems[canvas->count] = *elem;
    canvas->count += 1;
    canvas->next_layer += 1;
}

int count_link_pairs(const Canvas *canvas) {
    int total = 0;
    int index = 0;
    while (index < canvas->link_count) {
        if (canvas->links[index].src[0] != '\0') {
            total += 1;
        }
        index++;
    }
    return total;
}

int remove_element(Canvas *canvas, const char *id) {
    int pos = -1;
    int index = 0;
    while (index < canvas->count) {
        if (strcmp(canvas->elems[index].id, id) == 0) {
            pos = index;
            break;
        }
        index++;
    }
    if (pos < 0) {
        return 0;
    }
    int shift = pos;
    while (shift + 1 < canvas->count) {
        canvas->elems[shift] = canvas->elems[shift + 1];
        shift++;
    }
    canvas->count -= 1;
    int dropped = 0;
    int write = 0;
    index = 0;
    while (index < canvas->link_count) {
        int touch = strcmp(canvas->links[index].src, id) == 0 ||
                    strcmp(canvas->links[index].dst, id) == 0;
        if (touch) {
            dropped += 1;
        } else {
            if (write != index) {
                canvas->links[write] = canvas->links[index];
            }
            write += 1;
        }
        index++;
    }
    canvas->link_count = write;
    canvas->link_count = count_link_pairs(canvas);
    return dropped;
}

int has_link(const Canvas *canvas, const char *src, const char *dst) {
    int index = 0;
    while (index < canvas->link_count) {
        if (strcmp(canvas->links[index].src, src) == 0 &&
            strcmp(canvas->links[index].dst, dst) == 0) {
            return 1;
        }
        index++;
    }
    return 0;
}

int add_link(Canvas *canvas, const char *src, const char *dst) {
    if (canvas->link_count >= MAX_LINKS) {
        return 0;
    }
    strncpy(canvas->links[canvas->link_count].src, src, ID_LEN - 1);
    canvas->links[canvas->link_count].src[ID_LEN - 1] = '\0';
    strncpy(canvas->links[canvas->link_count].dst, dst, ID_LEN - 1);
    canvas->links[canvas->link_count].dst[ID_LEN - 1] = '\0';
    canvas->link_count += 1;
    return 1;
}

int out_degree(const Canvas *canvas, const char *id) {
    int total = 0;
    int index = 0;
    while (index < canvas->link_count) {
        if (strcmp(canvas->links[index].src, id) == 0) {
            total += 1;
        }
        index++;
    }
    return total;
}

int in_degree(const Canvas *canvas, const char *id) {
    int total = 0;
    int index = 0;
    while (index < canvas->link_count) {
        if (strcmp(canvas->links[index].dst, id) == 0) {
            total += 1;
        }
        index++;
    }
    return total;
}
