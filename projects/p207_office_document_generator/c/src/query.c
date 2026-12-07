#include "app.h"

int paginate_pages(const Doc *doc, int *pages, int max_pages) {
    int capacity = page_capacity(doc);
    int count = 0;
    int current = 0;
    int index = 0;
    while (index < doc->block_count) {
        const Block *block = &doc->blocks[index];
        int cost = block_cost(block->kind, block->units);
        if (strcmp(block->kind, "TEXT") == 0) {
            int left = cost;
            while (left > 0) {
                int space = capacity - current;
                if (space == 0) {
                    if (count < max_pages) {
                        pages[count] = current;
                        count += 1;
                    }
                    current = 0;
                    continue;
                }
                int take = left > space ? space : left;
                current += take;
                left -= take;
                if (left > 0) {
                    if (count < max_pages) {
                        pages[count] = current;
                        count += 1;
                    }
                    current = 0;
                }
            }
        } else {
            if (current > 0 && cost > capacity - current) {
                if (count < max_pages) {
                    pages[count] = current;
                    count += 1;
                }
                current = 0;
            }
            int left = cost;
            while (left > capacity) {
                if (count < max_pages) {
                    pages[count] = capacity;
                    count += 1;
                }
                left -= capacity;
            }
            current += left;
        }
        index += 1;
    }
    if (current > 0 && count < max_pages) {
        pages[count] = current;
        count += 1;
    }
    return count;
}

char *format_page(const Doc *doc) {
    int max_pages = doc->block_count * 420 + 2;
    int *pages = (int *)malloc((size_t)max_pages * sizeof(int));
    if (pages == NULL) {
        return NULL;
    }
    int count = paginate_pages(doc, pages, max_pages);
    size_t size = (size_t)count * 8 + 96;
    char *out = (char *)malloc(size);
    if (out == NULL) {
        free(pages);
        return NULL;
    }
    int used = snprintf(out, size, "PAGE %s pages=%d used=%d fill=",
                        doc->id, count, doc_cost(doc));
    if (count == 0) {
        snprintf(out + used, size - (size_t)used, "-");
    } else {
        int i = 0;
        while (i < count) {
            int wrote = snprintf(out + used, size - (size_t)used, i == 0 ? "%d" : ",%d", pages[i]);
            if (wrote > 0) {
                used += wrote;
            }
            i += 1;
        }
    }
    free(pages);
    return out;
}

int collect_costs(State *state, int *costs, int max_costs) {
    int count = 0;
    int i = 0;
    while (i < state->doc_count) {
        Doc *doc = &state->docs[i];
        int j = 0;
        while (j < doc->block_count) {
            if (count < max_costs) {
                costs[count] = block_cost(doc->blocks[j].kind, doc->blocks[j].units);
                count += 1;
            }
            j += 1;
        }
        i += 1;
    }
    return count;
}

int docs_of_type(State *state, const char *type, Doc **out, int max_docs) {
    int count = 0;
    int i = 0;
    while (i < state->doc_count) {
        if (strcmp(state->docs[i].type, type) == 0) {
            if (count < max_docs) {
                out[count] = &state->docs[i];
                count += 1;
            }
        }
        i += 1;
    }
    return count;
}
