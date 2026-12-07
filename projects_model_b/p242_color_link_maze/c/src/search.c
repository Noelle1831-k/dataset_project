#include "common.h"

static int rank_cmp(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->links != b->links) return b->links - a->links;
    if (a->score != b->score) return a->score < b->score ? 1 : -1;
    return strcmp(a->color, b->color);
}

int srch_blocks(const Registry *reg, int color, Block out[], int cap) {
    int count = reg->nblocks < cap ? reg->nblocks : cap;
    memcpy(out, reg->blocks, sizeof(Block) * (size_t)count);
    qsort(out, (size_t)count, sizeof(Block), dom_block_cmp);
    if (color >= 0) {
        int kept = 0;
        for (int i = 0; i < count; i++) {
            if (out[i].color == color) out[kept++] = out[i];
        }
        count = kept;
    }
    return count;
}

int srch_links(const Registry *reg, Link out[], int cap) {
    int count = reg->nlinks < cap ? reg->nlinks : cap;
    memcpy(out, reg->links, sizeof(Link) * (size_t)count);
    qsort(out, (size_t)count, sizeof(Link), dom_link_cmp);
    return count;
}

int srch_leaderboard(const Registry *reg, int limit, RankRow out[], int cap) {
    int counts[4];
    int link_counts[4] = {0, 0, 0, 0};
    reg_color_counts(reg, counts);
    for (int i = 0; i < reg->nlinks; i++) link_counts[reg->links[i].color]++;
    int count = 0;
    for (int code = 0; code < 4; code++) {
        if (counts[code] == 0 || count >= cap) continue;
        out[count].color = dom_color_name(code);
        out[count].links = link_counts[code];
        out[count].score = link_counts[code] * 10LL + counts[code] * 5LL;
        count++;
    }
    qsort(out, (size_t)count, sizeof(RankRow), rank_cmp);
    if (count > limit) count = limit;
    return count;
}
