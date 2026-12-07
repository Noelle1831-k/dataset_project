#include "app.h"

void city_init(City *c, int w, int h, long long budget, int tax) {
    c->w = w;
    c->h = h;
    c->budget = budget;
    c->tax = tax;
    c->tick = 0;
    c->next_id = 1;
    c->total_rev = 0;
    c->total_upk = 0;
    c->count = 0;
    c->buildings = (Building *)calloc(MAX_BUILDINGS, sizeof(Building));
    c->grid = (int *)calloc((size_t)(w * h), sizeof(int));
}

void city_free(City *c) {
    if (c->buildings != NULL) {
        free(c->buildings);
        c->buildings = NULL;
    }
    if (c->grid != NULL) {
        free(c->grid);
        c->grid = NULL;
    }
    c->count = 0;
}

void city_copy(City *dst, const City *src) {
    city_init(dst, src->w, src->h, src->budget, src->tax);
    dst->tick = src->tick;
    dst->next_id = src->next_id;
    dst->total_rev = src->total_rev;
    dst->total_upk = src->total_upk;
    dst->count = src->count;
    if (src->count > 0) {
        memcpy(dst->buildings, src->buildings, sizeof(Building) * (size_t)src->count);
    }
    if (src->w * src->h > 0) {
        memcpy(dst->grid, src->grid, sizeof(int) * (size_t)(src->w * src->h));
    }
}

int city_cell(const City *c, int x, int y) {
    if (x < 0 || y < 0 || x >= c->w || y >= c->h) {
        return -1;
    }
    return c->grid[y * c->w + x];
}

Building *city_find(City *c, int id) {
    int i = 0;
    while (i < c->count) {
        if (c->buildings[i].id == id) {
            return &c->buildings[i];
        }
        i = i + 1;
    }
    return NULL;
}

Building *city_add(City *c, int type, int x, int y, int level) {
    Building *item;
    if (c->count >= MAX_BUILDINGS) {
        return NULL;
    }
    item = &c->buildings[c->count];
    item->id = c->next_id;
    item->type = type;
    item->x = x;
    item->y = y;
    item->level = level;
    c->next_id = c->next_id + 1;
    c->count = c->count + 1;
    c->grid[y * c->w + x] = item->id;
    return item;
}

int city_remove(City *c, int id) {
    int i = 0;
    while (i < c->count) {
        if (c->buildings[i].id == id) {
            int cell = c->buildings[i].y * c->w + c->buildings[i].x;
            int k = i;
            c->grid[cell] = 0;
            while (k + 1 < c->count) {
                c->buildings[k] = c->buildings[k + 1];
                k = k + 1;
            }
            c->count = c->count - 1;
            return 1;
        }
        i = i + 1;
    }
    return 0;
}

static void expand_cell(const City *c, int *dist, int *queue, int *tail, int idx, int step) {
    if (dist[idx] >= 0) {
        return;
    }
    if (c->grid[idx] != 0) {
        return;
    }
    dist[idx] = step;
    queue[*tail] = idx;
    *tail = *tail + 1;
}

int *road_distances(const City *c) {
    int total = c->w * c->h;
    int *dist = (int *)malloc(sizeof(int) * (size_t)total);
    int *queue = (int *)malloc(sizeof(int) * (size_t)total);
    int head = 0;
    int tail = 0;
    int i = 0;
    while (i < total) {
        dist[i] = -1;
        i = i + 1;
    }
    i = 0;
    while (i < c->count) {
        if (c->buildings[i].type == TYPE_ROAD) {
            int idx = c->buildings[i].y * c->w + c->buildings[i].x;
            dist[idx] = 0;
            queue[tail] = idx;
            tail = tail + 1;
        }
        i = i + 1;
    }
    while (head < tail) {
        int cur = queue[head];
        int cx = cur % c->w;
        int cy = cur / c->w;
        int step = dist[cur] + 1;
        head = head + 1;
        if (cx > 0) {
            expand_cell(c, dist, queue, &tail, cur - 1, step);
        }
        if (cx + 1 < c->w) {
            expand_cell(c, dist, queue, &tail, cur + 1, step);
        }
        if (cy > 0) {
            expand_cell(c, dist, queue, &tail, cur - c->w, step);
        }
        if (cy + 1 < c->h) {
            expand_cell(c, dist, queue, &tail, cur + c->w, step);
        }
    }
    free(queue);
    return dist;
}

int building_distance(const City *c, const int *dist, const Building *b) {
    int offsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int best = -1;
    int k = 0;
    if (b->type == TYPE_ROAD) {
        return 0;
    }
    while (k < 4) {
        int nx = b->x + offsets[k][0];
        int ny = b->y + offsets[k][1];
        int value;
        if (nx < 0 || ny < 0 || nx >= c->w || ny >= c->h) {
            k = k + 1;
            continue;
        }
        value = dist[ny * c->w + nx];
        if (value >= 0 && (best < 0 || value < best)) {
            best = value;
        }
        k = k + 1;
    }
    if (best < 0) {
        return -1;
    }
    return best + 1;
}
