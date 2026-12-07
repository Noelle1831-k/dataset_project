#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Product *a = *(const Product *const *)left;
    const Product *b = *(const Product *const *)right;
    if (a->revenue != b->revenue) {
        return a->revenue > b->revenue ? -1 : 1;
    }
    if (a->sold != b->sold) {
        return a->sold > b->sold ? -1 : 1;
    }
    return a->sku - b->sku;
}

void rank_products(const Product **products, int count, int limit, char *buf,
                   size_t size, size_t *used) {
    const Product *ordered[MAX_PRODUCTS];
    int index = 0;
    int keep = count;
    if (count <= 0) {
        emit_line(buf, size, used, "RANK EMPTY");
        return;
    }
    if (count > MAX_PRODUCTS) {
        count = MAX_PRODUCTS;
        keep = count;
    }
    for (index = 0; index < count; index += 1) {
        ordered[index] = products[index];
    }
    qsort((void *)ordered, (size_t)count, sizeof(const Product *), compare_rank);
    if (limit > 0 && limit < keep) {
        keep = limit;
    }
    for (index = 0; index < keep; index += 1) {
        emit_line(buf, size, used, "RANK %d %d %s %lld %d", index + 1,
                  ordered[index]->sku, ordered[index]->name,
                  ordered[index]->revenue, ordered[index]->sold);
    }
}

const Product *leader(const Product **products, int count) {
    const Product *best = NULL;
    int index = 0;
    if (count <= 0) {
        return NULL;
    }
    best = products[0];
    for (index = 1; index < count; index += 1) {
        const Product *product = products[index];
        if (product->revenue > best->revenue) {
            best = product;
        } else if (product->revenue == best->revenue && product->sku < best->sku) {
            best = product;
        }
    }
    return best;
}
