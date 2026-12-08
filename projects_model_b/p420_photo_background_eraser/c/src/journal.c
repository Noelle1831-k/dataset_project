#include "common.h"

bool jrn_record(Image *image, const char *kind, int x, int y, int w, int h, int bg)
{
    if (image->journal_count == image->journal_cap) {
        int next_cap = image->journal_cap == 0 ? 8 : image->journal_cap * 2;
        JournalEntry *next = (JournalEntry *)realloc(
            image->journal, (size_t)next_cap * sizeof(JournalEntry));
        if (next == NULL) {
            err_set("INTERNAL");
            return false;
        }
        image->journal = next;
        image->journal_cap = next_cap;
    }
    JournalEntry *entry = &image->journal[image->journal_count++];
    memset(entry, 0, sizeof(*entry));
    strcpy(entry->kind, kind);
    entry->x = x;
    entry->y = y;
    entry->w = w;
    entry->h = h;
    entry->bg = bg;
    return true;
}

StatusCode jrn_rewind(Image *image, int steps,
                      void (*repaint)(Image *, const JournalEntry *),
                      int *old_revision)
{
    int target = image->journal_count - steps;
    if (target < 0) {
        err_set("ROLLBACK_RANGE");
        return ST_ERROR;
    }
    *old_revision = image->journal_count;
    memset(image->mask, 0, (size_t)image->area);
    image->bg = image->base_bg;
    for (int index = 0; index < target; index++) {
        repaint(image, &image->journal[index]);
    }
    image->journal_count = target;
    return ST_OK;
}

int jrn_geometric_count(const Image *image)
{
    int count = 0;
    for (int index = 0; index < image->journal_count; index++) {
        const char *kind = image->journal[index].kind;
        if (strcmp(kind, "ERASE") == 0 || strcmp(kind, "RESTORE") == 0) {
            count++;
        }
    }
    return count;
}

const char *jrn_last_kind(const Image *image)
{
    static char lowered[10];
    if (image->journal_count == 0) {
        return "none";
    }
    const char *kind = image->journal[image->journal_count - 1].kind;
    size_t length = strlen(kind);
    if (length >= sizeof(lowered)) {
        length = sizeof(lowered) - 1;
    }
    for (size_t index = 0; index < length; index++) {
        lowered[index] = (char)tolower((unsigned char)kind[index]);
    }
    lowered[length] = '\0';
    return lowered;
}
