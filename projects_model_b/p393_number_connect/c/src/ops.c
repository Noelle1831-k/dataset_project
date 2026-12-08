#include "common.h"

StatusCode ops_init(OperationEngine *eng, int64_t cap) {
    jrn_clear(&eng->journal);
    reg_reset(&eng->reg, cap);
    printf("OK INIT %" PRId64 "\n", cap);
    return ST_OK;
}

StatusCode ops_add(OperationEngine *eng, int64_t tid, int64_t num, int64_t x, int64_t y) {
    Snapshot snap;
    Tile tile;
    if (reg_find(&eng->reg, tid) != NULL) {
        puts(ERR_DUP);
        return ST_DUP;
    }
    if (reg_is_full(&eng->reg)) {
        puts(ERR_FULL);
        return ST_FULL;
    }
    reg_snapshot(&eng->reg, &snap);
    jrn_record(&eng->journal, &snap);
    tile.tid = tid;
    tile.num = num;
    tile.x = x;
    tile.y = y;
    tile.path = 0;
    reg_insert(&eng->reg, &tile);
    printf("OK ADD %" PRId64 "\n", tid);
    return ST_OK;
}

StatusCode ops_undo(OperationEngine *eng, int64_t count) {
    Snapshot snap;
    if (!jrn_replay(&eng->journal, count, &snap)) {
        puts(ERR_EMPTY);
        return ST_EMPTY;
    }
    reg_restore(&eng->reg, &snap);
    snap_free(&snap);
    printf("OK UNDO %" PRId64 " %" PRId64 "\n", count, jrn_size(&eng->journal));
    return ST_OK;
}

StatusCode ops_link(OperationEngine *eng, int64_t tid, int64_t nid) {
    Tile *head;
    Tile *next;
    Snapshot snap;
    if (tid == nid) {
        puts(ERR_SELF);
        return ST_SELF;
    }
    head = reg_find(&eng->reg, tid);
    next = reg_find(&eng->reg, nid);
    if (head == NULL || next == NULL) {
        puts(ERR_NOT_FOUND);
        return ST_NOT_FOUND;
    }
    if (next->path != 0) {
        puts(ERR_USED);
        return ST_USED;
    }
    if (head->path != 0) {
        Path *chain = &eng->reg.paths[head->path - 1];
        if (chain->count == 0 || chain->tiles[chain->count - 1].tid != tid) {
            puts(ERR_STATE);
            return ST_STATE;
        }
        if (!dom_chain_ok(head->num, next->num)) {
            puts(ERR_CHAIN);
            return ST_CHAIN;
        }
        reg_snapshot(&eng->reg, &snap);
        jrn_record(&eng->journal, &snap);
        dom_path_push(chain, next);
        next->path = head->path;
        eng->reg.links++;
        printf("OK LINK %" PRId64 " %" PRId64 " %" PRId64 "\n",
               tid, chain->count, chain->score);
        return ST_OK;
    }
    reg_snapshot(&eng->reg, &snap);
    jrn_record(&eng->journal, &snap);
    {
        Path chain;
        dom_path_init(&chain, tid, head);
        dom_path_push(&chain, next);
        eng->reg.paths[eng->reg.path_count] = chain;
        eng->reg.path_count++;
        head->path = eng->reg.path_count;
        next->path = head->path;
        eng->reg.links++;
        printf("OK LINK %" PRId64 " %" PRId64 " %" PRId64 "\n",
               tid, chain.count, chain.score);
    }
    return ST_OK;
}

StatusCode ops_inspect(OperationEngine *eng, int64_t tid) {
    Tile *tile = reg_find(&eng->reg, tid);
    Path *chain;
    int64_t pos = 0;
    int64_t len = 0;
    int64_t index;
    if (tile == NULL) {
        puts(ERR_NOT_FOUND);
        return ST_NOT_FOUND;
    }
    chain = reg_path_of(&eng->reg, tile);
    if (chain != NULL) {
        len = chain->count;
        for (index = 0; index < chain->count; index++) {
            if (chain->tiles[index].tid == tid) {
                pos = index + 1;
                break;
            }
        }
    }
    printf("OK INSPECT id=%" PRId64 " num=%" PRId64 " x=%" PRId64 " y=%" PRId64 \
           " path=%" PRId64 " pos=%" PRId64 " len=%" PRId64 "\n",
           tile->tid, tile->num, tile->x, tile->y, tile->path, pos, len);
    return ST_OK;
}
