#include "app.h"

void store_init_frame(Frame *frame, int fid, int pid, const char *name, long long self_ms) {
    frame->fid = fid;
    frame->pid = pid;
    strcpy(frame->name, name);
    frame->self_ms = self_ms;
    frame->cpu_ms = 0;
    frame->mem_kb = 0;
    frame->io_ops = 0;
}

Session *store_new_session(World *world, const char *sid, const char *name) {
    if (world->count >= world->cap) {
        return NULL;
    }
    Session *session = &world->sessions[world->count];
    world->count += 1;
    strcpy(session->sid, sid);
    strcpy(session->name, name);
    session->count = 0;
    session->undo_count = 0;
    return session;
}

Session *store_session(World *world, const char *sid) {
    int i = 0;
    while (i < world->count) {
        if (strcmp(world->sessions[i].sid, sid) == 0) {
            return &world->sessions[i];
        }
        i += 1;
    }
    return NULL;
}

int store_frame_count(const Session *session) {
    return session->count;
}

int store_ids(const Session *session, int *out, int cap) {
    int total = session->count;
    if (total > cap) {
        total = cap;
    }
    int i = 0;
    while (i < total) {
        out[i] = session->frames[i].fid;
        i += 1;
    }
    int a = 0;
    while (a < total) {
        int b = a + 1;
        while (b < total) {
            if (out[b] < out[a]) {
                int swap = out[a];
                out[a] = out[b];
                out[b] = swap;
            }
            b += 1;
        }
        a += 1;
    }
    return total;
}

Frame *store_frame(Session *session, int fid) {
    int i = 0;
    while (i < session->count) {
        if (session->frames[i].fid == fid) {
            return &session->frames[i];
        }
        i += 1;
    }
    return NULL;
}

const Frame *store_frame_const(const Session *session, int fid) {
    int i = 0;
    while (i < session->count) {
        if (session->frames[i].fid == fid) {
            return &session->frames[i];
        }
        i += 1;
    }
    return NULL;
}

int store_children(const Session *session, int pid, int *out, int cap) {
    int found = 0;
    int i = 0;
    while (i < session->count) {
        if (session->frames[i].pid == pid) {
            if (found < cap) {
                out[found] = session->frames[i].fid;
            }
            found += 1;
        }
        i += 1;
    }
    return found < cap ? found : cap;
}

int store_subtree(const Session *session, int fid, int *out, int cap) {
    int found = 0;
    if (store_frame_const(session, fid) == NULL) {
        return 0;
    }
    int *queue = (int *)malloc(sizeof(int) * (size_t)MAX_FRAMES);
    int *kids = (int *)malloc(sizeof(int) * (size_t)MAX_FRAMES);
    if (queue == NULL || kids == NULL) {
        if (queue != NULL) {
            free(queue);
        }
        if (kids != NULL) {
            free(kids);
        }
        return 0;
    }
    int head = 0;
    int tail = 0;
    queue[tail] = fid;
    tail += 1;
    while (head < tail) {
        int cur = queue[head];
        head += 1;
        if (found < cap) {
            out[found] = cur;
        }
        found += 1;
        int kid_count = store_children(session, cur, kids, MAX_FRAMES);
        int k = 0;
        while (k < kid_count && tail < MAX_FRAMES) {
            queue[tail] = kids[k];
            tail += 1;
            k += 1;
        }
    }
    free(queue);
    free(kids);
    return found < cap ? found : cap;
}

int store_depth(const Session *session, int fid) {
    int depth = 0;
    int cur = fid;
    int guard = 0;
    int limit = session->count + 1;
    while (cur != -1 && guard <= limit) {
        const Frame *node = store_frame_const(session, cur);
        if (node == NULL) {
            break;
        }
        depth += 1;
        cur = node->pid;
        guard += 1;
    }
    return depth;
}

long long store_inclusive(const Session *session, int fid) {
    long long total = 0;
    int cur = fid;
    int guard = 0;
    int limit = session->count + 1;
    while (cur != -1 && guard <= limit) {
        const Frame *node = store_frame_const(session, cur);
        if (node == NULL) {
            break;
        }
        total += node->self_ms;
        cur = node->pid;
        guard += 1;
    }
    return total;
}

int store_metric(const Session *session, const Frame *frame, const char *metric,
                 long long *value) {
    if (strcmp(metric, "self") == 0) {
        *value = frame->self_ms;
        return 1;
    }
    if (strcmp(metric, "cpu") == 0) {
        *value = frame->cpu_ms;
        return 1;
    }
    if (strcmp(metric, "mem") == 0) {
        *value = frame->mem_kb;
        return 1;
    }
    if (strcmp(metric, "io") == 0) {
        *value = frame->io_ops;
        return 1;
    }
    if (strcmp(metric, "inclusive") == 0) {
        *value = store_inclusive(session, frame->fid);
        return 1;
    }
    return 0;
}
