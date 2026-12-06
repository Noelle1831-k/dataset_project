#include "app.h"

static void history_push(Session *session, const Action *action) {
    if (session->undo_count >= MAX_UNDO) {
        if (session->undo[0].copies != NULL) {
            free(session->undo[0].copies);
        }
        int i = 1;
        while (i < session->undo_count) {
            session->undo[i - 1] = session->undo[i];
            i += 1;
        }
        session->undo_count -= 1;
    }
    session->undo[session->undo_count] = *action;
    session->undo_count += 1;
}

void history_record_frame(Session *session, int fid) {
    Action action;
    action.kind = 1;
    action.fid = fid;
    action.cpu = 0;
    action.mem = 0;
    action.io_ops = 0;
    action.count = 0;
    action.copies = NULL;
    history_push(session, &action);
}

void history_record_rec(Session *session, int fid, long long cpu, long long mem,
                        long long io_ops) {
    Action action;
    action.kind = 2;
    action.fid = fid;
    action.cpu = cpu;
    action.mem = mem;
    action.io_ops = io_ops;
    action.count = 0;
    action.copies = NULL;
    history_push(session, &action);
}

void history_record_del(Session *session, const Frame *copies, int count, int root) {
    Action action;
    action.kind = 3;
    action.fid = root;
    action.cpu = 0;
    action.mem = 0;
    action.io_ops = 0;
    action.count = count;
    action.copies = NULL;
    if (count > 0) {
        action.copies = (Frame *)malloc(sizeof(Frame) * (size_t)count);
        if (action.copies != NULL) {
            memcpy(action.copies, copies, sizeof(Frame) * (size_t)count);
        } else {
            action.count = 0;
        }
    }
    history_push(session, &action);
}

static void history_remove_frame(Session *session, int fid) {
    int read = 0;
    int write = 0;
    while (read < session->count) {
        if (session->frames[read].fid != fid) {
            session->frames[write] = session->frames[read];
            write += 1;
        }
        read += 1;
    }
    session->count = write;
}

void history_undo_last(Session *session, char *kind, int cap) {
    kind[0] = '\0';
    if (session->undo_count == 0) {
        return;
    }
    Action action = session->undo[session->undo_count - 1];
    session->undo_count -= 1;
    if (action.kind == 1) {
        history_remove_frame(session, action.fid);
        snprintf(kind, (size_t)cap, "FRAME");
        return;
    }
    if (action.kind == 2) {
        Frame *frame = store_frame(session, action.fid);
        if (frame != NULL) {
            frame->cpu_ms = action.cpu;
            frame->mem_kb = action.mem;
            frame->io_ops = action.io_ops;
        }
        snprintf(kind, (size_t)cap, "REC");
        return;
    }
    if (action.kind == 3) {
        int i = 0;
        while (i < action.count && session->count < MAX_FRAMES) {
            session->frames[session->count] = action.copies[i];
            session->count += 1;
            i += 1;
        }
        if (action.copies != NULL) {
            free(action.copies);
        }
        snprintf(kind, (size_t)cap, "DEL");
        return;
    }
}

void cmd_undo(World *world, const TokenList *tokens) {
    char kind[MAX_NAME];
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    Session *session = store_session(world, tokens->items[1]);
    if (session == NULL) {
        printf("ERR NO_SESSION\n");
        return;
    }
    history_undo_last(session, kind, MAX_NAME);
    if (kind[0] == '\0') {
        printf("ERR EMPTY_UNDO\n");
        return;
    }
    printf("OK UNDO %s\n", kind);
}
