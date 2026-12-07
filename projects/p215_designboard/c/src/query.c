#include "app.h"

static const int MAX_NEAR = 5;

static int pos_before(const Element *left, const Element *right) {
    if (left->y != right->y) {
        return left->y < right->y;
    }
    if (left->x != right->x) {
        return left->x < right->x;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_positions(Canvas *canvas, int *indices, int count) {
    int i = 1;
    while (i < count) {
        int hold = indices[i];
        int j = i - 1;
        while (j >= 0) {
            const Element *prev = &canvas->elems[indices[j]];
            if (!pos_before(&canvas->elems[hold], prev)) {
                break;
            }
            indices[j + 1] = indices[j];
            j--;
        }
        indices[j + 1] = hold;
        i++;
    }
}

static void query_id(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (nargs != 1) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    Element *elem = find_element(canvas, args[0]);
    if (elem == NULL) {
        out_add(out, "ERR NO_ID");
        return;
    }
    out_add(out, "OK QUERY %s %s %d %d %d %d %d %d %d %d", elem->id,
            kind_name(elem->kind), elem->x, elem->y, elem->w, elem->h, elem->style,
            elem->layer, out_degree(canvas, args[0]), in_degree(canvas, args[0]));
}

static void query_box(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (nargs != 4) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    long long bx = 0;
    long long by = 0;
    long long bw = 0;
    long long bh = 0;
    if (!parse_bounded(args[0], 0, 5000, &bx) || !parse_bounded(args[1], 0, 5000, &by) ||
        !parse_bounded(args[2], 0, 5000, &bw) || !parse_bounded(args[3], 0, 5000, &bh)) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    int indices[MAX_ELEMS];
    int hits = 0;
    int index = 0;
    while (index < canvas->count) {
        if (inside_box(&canvas->elems[index], (int)bx, (int)by, (int)bw, (int)bh)) {
            indices[hits] = index;
            hits += 1;
        }
        index++;
    }
    sort_positions(canvas, indices, hits);
    out_add(out, "OK QUERY %d", hits);
    index = 0;
    while (index < hits) {
        const Element *elem = &canvas->elems[indices[index]];
        out_add(out, "%s %d %d", elem->id, elem->x, elem->y);
        index++;
    }
}

static void query_layer(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (nargs != 1) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    long long layer = 0;
    if (!parse_bounded(args[0], 0, 100000, &layer)) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    char ids[MAX_ELEMS][ID_LEN];
    int hits = 0;
    int index = 0;
    while (index < canvas->count) {
        if (canvas->elems[index].layer == (int)layer) {
            strncpy(ids[hits], canvas->elems[index].id, ID_LEN - 1);
            ids[hits][ID_LEN - 1] = '\0';
            hits += 1;
        }
        index++;
    }
    int i = 1;
    while (i < hits) {
        char hold[ID_LEN];
        strncpy(hold, ids[i], ID_LEN - 1);
        hold[ID_LEN - 1] = '\0';
        int j = i - 1;
        while (j >= 0 && strcmp(ids[j], hold) > 0) {
            strncpy(ids[j + 1], ids[j], ID_LEN - 1);
            ids[j + 1][ID_LEN - 1] = '\0';
            j--;
        }
        strncpy(ids[j + 1], hold, ID_LEN - 1);
        ids[j + 1][ID_LEN - 1] = '\0';
        i++;
    }
    out_add(out, "OK QUERY %d", hits);
    index = 0;
    while (index < hits) {
        out_add(out, "%s", ids[index]);
        index++;
    }
}

static void query_kind(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (nargs != 1) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    int kind = 0;
    if (!parse_kind(args[0], &kind)) {
        out_add(out, "ERR BAD_KIND");
        return;
    }
    int indices[MAX_ELEMS];
    int hits = 0;
    int index = 0;
    while (index < canvas->count) {
        if (canvas->elems[index].kind == kind) {
            indices[hits] = index;
            hits += 1;
        }
        index++;
    }
    int i = 1;
    while (i < hits) {
        int hold = indices[i];
        int j = i - 1;
        while (j >= 0) {
            const Element *prev = &canvas->elems[indices[j]];
            const Element *now = &canvas->elems[hold];
            int parea = area_of(prev);
            int narea = area_of(now);
            if (parea > narea) {
                break;
            }
            if (parea == narea && strcmp(prev->id, now->id) < 0) {
                break;
            }
            indices[j + 1] = indices[j];
            j--;
        }
        indices[j + 1] = hold;
        i++;
    }
    out_add(out, "OK QUERY %d", hits);
    index = 0;
    while (index < hits) {
        const Element *elem = &canvas->elems[indices[index]];
        out_add(out, "%s %d", elem->id, area_of(elem));
        index++;
    }
}

static void query_near(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (nargs != 2) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    long long px = 0;
    long long py = 0;
    if (!parse_bounded(args[0], 0, 5000, &px) || !parse_bounded(args[1], 0, 5000, &py)) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    int indices[MAX_ELEMS];
    long long dists[MAX_ELEMS];
    int hits = 0;
    int index = 0;
    while (index < canvas->count) {
        indices[hits] = index;
        dists[hits] = squared_distance((int)px, (int)py, 0, 0, canvas->elems[index].x,
                                       canvas->elems[index].y, canvas->elems[index].w,
                                       canvas->elems[index].h);
        hits += 1;
        index++;
    }
    int i = 1;
    while (i < hits) {
        int hold = indices[i];
        long long hold_dist = dists[i];
        int j = i - 1;
        while (j >= 0) {
            if (dists[j] < hold_dist) {
                break;
            }
            if (dists[j] == hold_dist &&
                strcmp(canvas->elems[indices[j]].id, canvas->elems[hold].id) <= 0) {
                break;
            }
            indices[j + 1] = indices[j];
            dists[j + 1] = dists[j];
            j--;
        }
        indices[j + 1] = hold;
        dists[j + 1] = hold_dist;
        i++;
    }
    int cap = MAX_NEAR;
    if (hits < cap) {
        cap = hits;
    }
    out_add(out, "OK QUERY %d", cap);
    index = 0;
    while (index < cap) {
        out_add(out, "%s %lld", canvas->elems[indices[index]].id, dists[index]);
        index++;
    }
}

void query_dispatch(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (nargs == 0) {
        out_add(out, "ERR BAD_MODE");
        return;
    }
    char mode[MAX_TOKEN];
    size_t i = 0;
    while (args[0][i] != '\0' && i < MAX_TOKEN - 1) {
        char ch = args[0][i];
        mode[i] = (ch >= 'a' && ch <= 'z') ? (char)(ch - 'a' + 'A') : ch;
        i++;
    }
    mode[i] = '\0';
    if (strcmp(mode, "ID") == 0) {
        query_id(canvas, args + 1, nargs - 1, out);
        return;
    }
    if (strcmp(mode, "BOX") == 0) {
        query_box(canvas, args + 1, nargs - 1, out);
        return;
    }
    if (strcmp(mode, "LAYER") == 0) {
        query_layer(canvas, args + 1, nargs - 1, out);
        return;
    }
    if (strcmp(mode, "KIND") == 0) {
        query_kind(canvas, args + 1, nargs - 1, out);
        return;
    }
    if (strcmp(mode, "NEAR") == 0) {
        query_near(canvas, args + 1, nargs - 1, out);
        return;
    }
    out_add(out, "ERR BAD_MODE");
}
