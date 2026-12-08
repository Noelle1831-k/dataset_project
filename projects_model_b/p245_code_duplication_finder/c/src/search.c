#include "common.h"

void srch_reset(DomScan *scan) {
    scan->count = 0;
    scan->truncated = false;
}

void srch_detect(const Registry *reg, int min_len, DomScan *out) {
    const DomFile *files[MAX_FILES];
    const int nfiles = reg_order(reg, files, MAX_FILES);
    srch_reset(out);
    for (int left = 0; left < nfiles; ++left) {
        const DomFile *a = files[left];
        for (int right = left + 1; right < nfiles; ++right) {
            const DomFile *b = files[right];
            for (int p = 0; p < a->ntok; ++p) {
                for (int q = 0; q < b->ntok; ++q) {
                    if (a->token_ids[p] != b->token_ids[q]) continue;
                    if (p > 0 && q > 0 &&
                        a->token_ids[p - 1] == b->token_ids[q - 1]) {
                        continue;
                    }
                    int run = 1;
                    while (p + run < a->ntok && q + run < b->ntok &&
                           a->token_ids[p + run] == b->token_ids[q + run]) {
                        run += 1;
                    }
                    if (run < min_len) continue;
                    if (out->count >= out->capacity) {
                        out->truncated = true;
                        continue;
                    }
                    DomBlock *block = &out->items[out->count];
                    memset(block, 0, sizeof(*block));
                    block->length = run;
                    snprintf(block->a_name, sizeof(block->a_name), "%s", a->name);
                    block->a_line = p + 1;
                    snprintf(block->b_name, sizeof(block->b_name), "%s", b->name);
                    block->b_line = q + 1;
                    snprintf(block->first, sizeof(block->first), "%s",
                             reg_word(reg, a->token_ids[p]));
                    out->count += 1;
                }
            }
        }
    }
}

int srch_filter(const DomScan *scan, const char *name, int min_len,
                DomBlock *out, int cap) {
    int count = 0;
    for (int index = 0; index < scan->count; ++index) {
        const DomBlock *block = &scan->items[index];
        const bool touches = strcmp(block->a_name, name) == 0 ||
                             strcmp(block->b_name, name) == 0;
        if (!touches || block->length < min_len) continue;
        if (count < cap) {
            out[count] = *block;
            count += 1;
        }
    }
    qsort(out, (size_t)count, sizeof(DomBlock), dom_block_cmp);
    return count;
}

int srch_top(const DomScan *scan, int top, DomBlock *out, int cap) {
    int count = 0;
    for (int index = 0; index < scan->count; ++index) {
        if (count >= cap) break;
        out[count] = scan->items[index];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(DomBlock), dom_block_cmp);
    if (count > top) count = top;
    return count;
}
