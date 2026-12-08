#include "common.h"

static void ops_repaint(Image *image, const JournalEntry *entry)
{
    if (strcmp(entry->kind, "REPLACE") == 0) {
        image->bg = entry->bg;
        return;
    }
    unsigned char value = strcmp(entry->kind, "ERASE") == 0 ? 1 : 0;
    for (int row = entry->y; row < entry->y + entry->h; row++) {
        for (int col = entry->x; col < entry->x + entry->w; col++) {
            image->mask[row * image->width + col] = value;
        }
    }
}

static bool ops_check_rect(const Image *image, int x, int y, int w, int h)
{
    if (!dom_valid_rect(image, x, y, w, h)) {
        err_set("OUT_OF_BOUNDS");
        return false;
    }
    return true;
}

Image *ops_lookup(Registry *registry, const char *id)
{
    Image *image = reg_find(registry, id);
    if (image == NULL) {
        err_set("NOT_FOUND");
    }
    return image;
}

Image *ops_create(Registry *registry, const char *id, int width, int height, int bg)
{
    Image *image = dom_create(id, width, height, bg);
    if (image == NULL) {
        return NULL;
    }
    if (!reg_add(registry, image)) {
        if (strcmp(g_error, "INTERNAL") != 0) {
            err_set("DUPLICATE_ID");
        }
        dom_free(image);
        return NULL;
    }
    return image;
}

Image *ops_erase(Registry *registry, const char *id, int x, int y, int w, int h,
                 int *changed)
{
    Image *image = ops_lookup(registry, id);
    int added = 0;
    if (image == NULL || !ops_check_rect(image, x, y, w, h)) {
        return NULL;
    }
    for (int row = y; row < y + h; row++) {
        for (int col = x; col < x + w; col++) {
            int index = row * image->width + col;
            if (image->mask[index] == 0) {
                image->mask[index] = 1;
                added++;
            }
        }
    }
    if (!jrn_record(image, "ERASE", x, y, w, h, 0)) {
        return NULL;
    }
    *changed = added;
    return image;
}

Image *ops_restore(Registry *registry, const char *id, int x, int y, int w, int h,
                   int *changed)
{
    Image *image = ops_lookup(registry, id);
    int removed = 0;
    if (image == NULL || !ops_check_rect(image, x, y, w, h)) {
        return NULL;
    }
    for (int row = y; row < y + h; row++) {
        for (int col = x; col < x + w; col++) {
            int index = row * image->width + col;
            if (image->mask[index] == 1) {
                image->mask[index] = 0;
                removed++;
            }
        }
    }
    if (!jrn_record(image, "RESTORE", x, y, w, h, 0)) {
        return NULL;
    }
    *changed = removed;
    return image;
}

Image *ops_replace(Registry *registry, const char *id, int bg)
{
    Image *image = ops_lookup(registry, id);
    if (image == NULL) {
        return NULL;
    }
    if (dom_coverage(image) < REPLACE_MIN_BP) {
        err_set("LOW_COVERAGE");
        return NULL;
    }
    image->bg = bg;
    if (!jrn_record(image, "REPLACE", 0, 0, 0, 0, bg)) {
        return NULL;
    }
    return image;
}

Image *ops_rollback(Registry *registry, const char *id, int steps, int *old_revision)
{
    Image *image = ops_lookup(registry, id);
    if (image == NULL) {
        return NULL;
    }
    if (steps < 1 || steps > image->journal_count) {
        err_set("ROLLBACK_RANGE");
        return NULL;
    }
    if (jrn_rewind(image, steps, ops_repaint, old_revision) != ST_OK) {
        return NULL;
    }
    return image;
}
