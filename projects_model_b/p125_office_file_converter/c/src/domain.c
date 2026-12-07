#include "common.h"

static const char *DOC_FORMATS[] = {"docx", "pdf"};
static const char *SHEET_FORMATS[] = {"xlsx", "csv"};
static const char *SLIDE_FORMATS[] = {"pptx", "pdf"};
static const char *IMAGE_FORMATS[] = {"png", "jpg"};
static const char *STATUSES[] = {"queued", "converted", "failed"};
static const char *PROFILES[] = {"fast", "balanced", "quality"};

int dom_kind_ok(const char *kind) {
    return strcmp(kind, "doc") == 0 || strcmp(kind, "sheet") == 0 ||
           strcmp(kind, "slide") == 0 || strcmp(kind, "image") == 0;
}

int dom_fmt_ok(const char *kind, const char *format) {
    const char **formats = NULL;
    int count = 0;
    if (strcmp(kind, "doc") == 0) { formats = DOC_FORMATS; count = 2; }
    else if (strcmp(kind, "sheet") == 0) { formats = SHEET_FORMATS; count = 2; }
    else if (strcmp(kind, "slide") == 0) { formats = SLIDE_FORMATS; count = 2; }
    else if (strcmp(kind, "image") == 0) { formats = IMAGE_FORMATS; count = 2; }
    else return 0;
    for (int index = 0; index < count; index++) {
        if (strcmp(format, formats[index]) == 0) return 1;
    }
    return 0;
}

int dom_all_fmt_ok(const char *format) {
    return dom_fmt_ok("doc", format) || dom_fmt_ok("sheet", format) ||
           dom_fmt_ok("slide", format) || dom_fmt_ok("image", format);
}

int dom_status_ok(const char *status) {
    for (int index = 0; index < 3; index++) if (strcmp(status, STATUSES[index]) == 0) return 1;
    return 0;
}

int dom_profile_ok(const char *profile) {
    for (int index = 0; index < 3; index++) if (strcmp(profile, PROFILES[index]) == 0) return 1;
    return 0;
}

int64_t dom_score(const char *kind, int64_t size, const char *profile) {
    int64_t base = strcmp(kind, "doc") == 0 ? 800 : strcmp(kind, "sheet") == 0 ? 850 :
                   strcmp(kind, "slide") == 0 ? 780 : 900;
    int64_t bonus = strcmp(profile, "fast") == 0 ? -80 : strcmp(profile, "quality") == 0 ? 120 : 0;
    int64_t efficiency = 100 - size / 1000;
    if (efficiency < 0) efficiency = 0;
    int64_t total = base + bonus + efficiency;
    if (total < 0) return 0;
    return total > 1000 ? 1000 : total;
}

void dom_build(Record *record, const char *id, const char *kind, const char *src,
               const char *dst, int64_t size, int64_t priority) {
    memset(record, 0, sizeof(Record));
    strcpy(record->id, id);
    strcpy(record->kind, kind);
    strcpy(record->src, src);
    strcpy(record->dst, dst);
    strcpy(record->status, "queued");
    record->size = size;
    record->priority = priority;
}
