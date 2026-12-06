#include "app.h"

bool q_edge_exists(const Store *st, const char *from, const char *to) {
    return store_edge_index(st, from, to) >= 0;
}

size_t q_out_neighbors(const Store *st, int idx, int *out, size_t cap) {
    size_t n = 0;
    size_t i = 0;
    const char *mid = st->mods[idx].id;
    while (i < st->count) {
        if (q_edge_exists(st, mid, st->mods[i].id)) {
            if (n < cap) {
                out[n] = (int)i;
            }
            n += 1;
        }
        i += 1;
    }
    return n;
}

size_t q_in_neighbors(const Store *st, int idx, int *out, size_t cap) {
    size_t n = 0;
    size_t i = 0;
    const char *mid = st->mods[idx].id;
    while (i < st->count) {
        if (q_edge_exists(st, st->mods[i].id, mid)) {
            if (n < cap) {
                out[n] = (int)i;
            }
            n += 1;
        }
        i += 1;
    }
    return n;
}

bool q_bfs(const Store *st, int a, int b, int *path, size_t *plen, size_t cap) {
    size_t n = st->count;
    size_t i;
    *plen = 0;
    if (a == b) {
        if (cap < 1) {
            return false;
        }
        path[0] = a;
        *plen = 1;
        return true;
    }
    int *prev = (int *)malloc(n * sizeof(int));
    int *queue = (int *)malloc(n * sizeof(int));
    int *nbs = (int *)malloc(n * sizeof(int));
    bool *seen = (bool *)malloc(n * sizeof(bool));
    if (prev == NULL || queue == NULL || nbs == NULL || seen == NULL) {
        free(prev);
        free(queue);
        free(nbs);
        free(seen);
        return false;
    }
    for (i = 0; i < n; i += 1) {
        prev[i] = -1;
        seen[i] = false;
    }
    seen[a] = true;
    queue[0] = a;
    size_t head = 0;
    size_t tail = 1;
    bool found = false;
    while (head < tail) {
        int cur = queue[head];
        head += 1;
        size_t nn = q_out_neighbors(st, cur, nbs, n);
        for (i = 0; i < nn; i += 1) {
            int nb = nbs[i];
            if (seen[nb]) {
                continue;
            }
            seen[nb] = true;
            prev[nb] = cur;
            if (nb == b) {
                found = true;
                break;
            }
            queue[tail] = nb;
            tail += 1;
        }
        if (found) {
            break;
        }
    }
    if (found) {
        size_t len = 1;
        int node = b;
        while (node != a) {
            node = prev[node];
            len += 1;
        }
        if (len <= cap) {
            node = b;
            size_t k = len;
            while (k > 0) {
                k -= 1;
                path[k] = node;
                if (node == a) {
                    break;
                }
                node = prev[node];
            }
            *plen = len;
        } else {
            found = false;
        }
    }
    free(prev);
    free(queue);
    free(nbs);
    free(seen);
    return found;
}

size_t q_impact(const Store *st, int idx, int *out, size_t cap) {
    size_t n = st->count;
    size_t i;
    int *queue = (int *)malloc(n * sizeof(int));
    int *nbs = (int *)malloc(n * sizeof(int));
    bool *seen = (bool *)malloc(n * sizeof(bool));
    if (queue == NULL || nbs == NULL || seen == NULL) {
        free(queue);
        free(nbs);
        free(seen);
        return 0;
    }
    for (i = 0; i < n; i += 1) {
        seen[i] = false;
    }
    seen[idx] = true;
    queue[0] = idx;
    size_t head = 0;
    size_t tail = 1;
    while (head < tail) {
        int cur = queue[head];
        head += 1;
        size_t nn = q_in_neighbors(st, cur, nbs, n);
        for (i = 0; i < nn; i += 1) {
            int nb = nbs[i];
            if (seen[nb]) {
                continue;
            }
            seen[nb] = true;
            queue[tail] = nb;
            tail += 1;
        }
    }
    size_t count = 0;
    for (i = 0; i < n; i += 1) {
        if (seen[i] && (int)i != idx) {
            if (count < cap) {
                out[count] = (int)i;
            }
            count += 1;
        }
    }
    free(queue);
    free(nbs);
    free(seen);
    return count;
}

void q_degrees(const Store *st, int idx, int *ind, int *outd) {
    int in_deg = 0;
    int out_deg = 0;
    size_t i = 0;
    const Module *m = &st->mods[idx];
    while (i < st->edge_count) {
        if (strcmp(st->edges[i].to, m->id) == 0) {
            in_deg += 1;
        }
        if (strcmp(st->edges[i].from, m->id) == 0) {
            out_deg += 1;
        }
        i += 1;
    }
    *ind = in_deg;
    *outd = out_deg;
}
