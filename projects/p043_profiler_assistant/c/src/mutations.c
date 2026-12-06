#include "app.h"

static const long long FID_LO = 0;
static const long long FID_HI = 1000000;
static const long long SELF_HI = 100000;
static const long long CPU_HI = 100000;
static const long long MEM_HI = 1000000;
static const long long IO_HI = 100000;

void cmd_open(World *world, const TokenList *tokens) {
    char sid[MAX_NAME];
    char name[MAX_NAME];
    if (tokens->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_ident_arg(tokens->items[1], sid, MAX_NAME) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_ident_arg(tokens->items[2], name, MAX_NAME) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (store_session(world, sid) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (store_new_session(world, sid, name) == NULL) {
        printf("ERR RANGE\n");
        return;
    }
    printf("OK OPEN %s %s\n", sid, name);
}

void cmd_frame(World *world, const TokenList *tokens) {
    char sid[MAX_NAME];
    char name[MAX_NAME];
    long long fid_raw = 0;
    long long pid_raw = 0;
    long long self_ms = 0;
    if (tokens->count != 6) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_ident_arg(tokens->items[1], sid, MAX_NAME) == 0 ||
        parse_int_arg(tokens->items[2], FID_LO, FID_HI, &fid_raw) == 0 ||
        parse_int_arg(tokens->items[3], -1, FID_HI, &pid_raw) == 0 ||
        parse_ident_arg(tokens->items[4], name, MAX_NAME) == 0 ||
        parse_int_arg(tokens->items[5], 0, SELF_HI, &self_ms) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    Session *session = store_session(world, sid);
    if (session == NULL) {
        printf("ERR NO_SESSION\n");
        return;
    }
    int fid = (int)fid_raw;
    int pid = (int)pid_raw;
    if (store_frame(session, fid) != NULL) {
        printf("ERR DUP_FRAME\n");
        return;
    }
    if (pid != -1 && store_frame(session, pid) == NULL) {
        printf("ERR NO_PARENT\n");
        return;
    }
    if (session->count >= MAX_FRAMES) {
        printf("ERR RANGE\n");
        return;
    }
    store_init_frame(&session->frames[session->count], fid, pid, name, self_ms);
    session->count += 1;
    history_record_frame(session, fid);
    printf("OK FRAME %d\n", fid);
}

void cmd_rec(World *world, const TokenList *tokens) {
    char sid[MAX_NAME];
    long long fid_raw = 0;
    long long cpu = 0;
    long long mem = 0;
    long long io_ops = 0;
    if (tokens->count != 6) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_ident_arg(tokens->items[1], sid, MAX_NAME) == 0 ||
        parse_int_arg(tokens->items[2], FID_LO, FID_HI, &fid_raw) == 0 ||
        parse_int_arg(tokens->items[3], 0, CPU_HI, &cpu) == 0 ||
        parse_int_arg(tokens->items[4], 0, MEM_HI, &mem) == 0 ||
        parse_int_arg(tokens->items[5], 0, IO_HI, &io_ops) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    Session *session = store_session(world, sid);
    if (session == NULL) {
        printf("ERR NO_SESSION\n");
        return;
    }
    Frame *frame = store_frame(session, (int)fid_raw);
    if (frame == NULL) {
        printf("ERR NO_FRAME\n");
        return;
    }
    history_record_rec(session, frame->fid, frame->cpu_ms, frame->mem_kb, frame->io_ops);
    frame->cpu_ms += cpu;
    frame->mem_kb += mem;
    frame->io_ops += io_ops;
    printf("OK REC %d %lld\n", frame->fid, frame->cpu_ms);
}

static int in_list(const int *ids, int count, int value) {
    int i = 0;
    while (i < count) {
        if (ids[i] == value) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

void cmd_del(World *world, const TokenList *tokens) {
    char sid[MAX_NAME];
    long long fid_raw = 0;
    if (tokens->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_ident_arg(tokens->items[1], sid, MAX_NAME) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_int_arg(tokens->items[2], FID_LO, FID_HI, &fid_raw) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    Session *session = store_session(world, sid);
    if (session == NULL) {
        printf("ERR NO_SESSION\n");
        return;
    }
    int fid = (int)fid_raw;
    if (store_frame(session, fid) == NULL) {
        printf("ERR NO_FRAME\n");
        return;
    }
    int *ids = (int *)malloc(sizeof(int) * (size_t)MAX_FRAMES);
    Frame *copies = (Frame *)malloc(sizeof(Frame) * (size_t)MAX_FRAMES);
    if (ids == NULL || copies == NULL) {
        if (ids != NULL) {
            free(ids);
        }
        if (copies != NULL) {
            free(copies);
        }
        printf("ERR RANGE\n");
        return;
    }
    int doomed = store_subtree(session, fid, ids, MAX_FRAMES);
    int i = 0;
    while (i < doomed) {
        const Frame *node = store_frame_const(session, ids[i]);
        if (node != NULL) {
            copies[i] = *node;
        }
        i += 1;
    }
    history_record_del(session, copies, doomed, fid);
    int read = 0;
    int write = 0;
    while (read < session->count) {
        if (in_list(ids, doomed, session->frames[read].fid) == 0) {
            session->frames[write] = session->frames[read];
            write += 1;
        }
        read += 1;
    }
    session->count = write;
    printf("OK DEL %d\n", doomed);
    free(ids);
    free(copies);
}
