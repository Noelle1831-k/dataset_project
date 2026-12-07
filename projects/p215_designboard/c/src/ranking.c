#include "app.h"

int rank_less(const Element *left, const Element *right) {
    int la = area_of(left);
    int ra = area_of(right);
    if (la != ra) {
        return la > ra;
    }
    if (left->style != right->style) {
        return left->style > right->style;
    }
    return strcmp(left->id, right->id) < 0;
}

void rank_order(const Canvas *canvas, int *indices) {
    int count = canvas->count;
    int index = 0;
    while (index < count) {
        indices[index] = index;
        index++;
    }
    int i = 1;
    while (i < count) {
        int hold = indices[i];
        int j = i - 1;
        while (j >= 0) {
            if (!rank_less(&canvas->elems[hold], &canvas->elems[indices[j]])) {
                break;
            }
            indices[j + 1] = indices[j];
            j--;
        }
        indices[j + 1] = hold;
        i++;
    }
}

void cmd_rank(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (!canvas_ready(canvas)) {
        out_add(out, "ERR NO_CANVAS");
        return;
    }
    if (nargs != 1) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    long long k = 0;
    if (!parse_bounded(args[0], 0, 100, &k)) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    int indices[MAX_ELEMS];
    rank_order(canvas, indices);
    int emit = (int)k;
    if (canvas->count < emit) {
        emit = canvas->count;
    }
    out_add(out, "OK RANK %d", emit);
    int index = 0;
    while (index < emit) {
        const Element *elem = &canvas->elems[indices[index]];
        out_add(out, "%s %d %d", elem->id, area_of(elem), elem->style);
        index++;
    }
}
