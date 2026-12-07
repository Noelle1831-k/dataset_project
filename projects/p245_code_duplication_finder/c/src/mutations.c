#include "app.h"

static void make_block(Block *block, int block_id, const char *file, long long line,
                       char tokens[MAX_TOKENS][TOKEN_LEN + 1]) {
    memset(block, 0, sizeof(Block));
    block->id = block_id;
    snprintf(block->file, sizeof(block->file), "%s", file);
    block->line = line;
    block->ntok = 0;
    for (int index = 0; index < MAX_TOKENS; index += 1) {
        if (tokens[index][0] == '\0') {
            break;
        }
        snprintf(block->tokens[index], TOKEN_LEN + 1, "%s", tokens[index]);
        block->ntok += 1;
    }
}

const char *add_block(Store *store, int block_id, const char *file, long long line,
                      char tokens[MAX_TOKENS][TOKEN_LEN + 1]) {
    if (find_block(store, block_id) != NULL) {
        return "ERR DUP_ID";
    }
    Block block;
    make_block(&block, block_id, file, line, tokens);
    if (!insert_block(store, &block)) {
        return "ERR CAPACITY";
    }
    record_history(store, "ADD", &block);
    return NULL;
}

const char *update_block(Store *store, int block_id, const char *file, long long line,
                         char tokens[MAX_TOKENS][TOKEN_LEN + 1]) {
    Block *old = find_block(store, block_id);
    if (old == NULL) {
        return "ERR NOT_FOUND";
    }
    Block saved;
    clone_block(&saved, old);
    record_history(store, "UPDATE", &saved);
    Block changed;
    make_block(&changed, block_id, file, line, tokens);
    replace_block(store, &changed);
    return NULL;
}

const char *delete_block(Store *store, int block_id) {
    Block *old = find_block(store, block_id);
    if (old == NULL) {
        return "ERR NOT_FOUND";
    }
    Block saved;
    clone_block(&saved, old);
    remove_block(store, block_id);
    record_history(store, "DELETE", &saved);
    return NULL;
}
