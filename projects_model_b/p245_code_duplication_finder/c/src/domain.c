#include "common.h"

StatusCode dom_make_file(const char *name, const int *ids, int ntok,
                         DomFile *out) {
    if (ntok < 1 || ntok > MAX_TOKENS) return ST_RANGE;
    memset(out, 0, sizeof(*out));
    memcpy(out->name, name, strlen(name) + 1);
    for (int index = 0; index < ntok; ++index) out->token_ids[index] = ids[index];
    out->ntok = ntok;
    return ST_OK;
}

void dom_render_block(const DomBlock *block, char *out, size_t cap) {
    snprintf(out, cap, "BLOCK len=%d a=%s:%d b=%s:%d first=%s",
             block->length, block->a_name, block->a_line,
             block->b_name, block->b_line, block->first);
}

int dom_block_cmp(const void *lhs, const void *rhs) {
    const DomBlock *left = (const DomBlock *)lhs;
    const DomBlock *right = (const DomBlock *)rhs;
    if (left->length != right->length) return right->length - left->length;
    const int by_a = strcmp(left->a_name, right->a_name);
    if (by_a != 0) return by_a;
    if (left->a_line != right->a_line) {
        return left->a_line < right->a_line ? -1 : 1;
    }
    const int by_b = strcmp(left->b_name, right->b_name);
    if (by_b != 0) return by_b;
    if (left->b_line != right->b_line) {
        return left->b_line < right->b_line ? -1 : 1;
    }
    return 0;
}
