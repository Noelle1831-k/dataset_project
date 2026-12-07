#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

Report met_report(const Registry *registry) {
    Report report;
    Folder items[MAX_FOLDERS];
    int64_t sizes[MAX_FOLDERS];
    int count;
    int i;
    memset(&report, 0, sizeof(report));
    count = reg_entries(registry, NULL, items, MAX_FOLDERS);
    report.count = (int64_t)count;
    report.total_bytes = reg_total_bytes(registry);
    report.total_files = reg_total_files(registry);
    strcpy(report.max_id, "-");
    if (count > 0) {
        report.mean = report.total_bytes / report.count;
        for (i = 0; i < count; ++i) {
            sizes[i] = items[i].size;
        }
        qsort(sizes, (size_t)count, sizeof(int64_t), met_compare_i64);
        report.median = sizes[(count - 1) / 2];
        report.max_bytes = items[0].size;
        strcpy(report.max_id, items[0].fid);
        for (i = 1; i < count; ++i) {
            if (items[i].size > report.max_bytes ||
                (items[i].size == report.max_bytes &&
                 strcmp(items[i].fid, report.max_id) < 0)) {
                report.max_bytes = items[i].size;
                strcpy(report.max_id, items[i].fid);
            }
        }
    }
    for (i = 0; i < count; ++i) {
        if (dom_alerting(&items[i])) {
            report.big += 1;
        }
    }
    return report;
}

void met_print_filter(const Folder *rows, int n, const Registry *registry) {
    int i;
    (void)registry;
    printf("OK FILTER matched=%d\n", n);
    for (i = 0; i < n; ++i) {
        printf("F id=%s size=%" PRId64 " files=%" PRId64 " parent=%s\n",
               rows[i].fid, rows[i].size, rows[i].files, rows[i].parent);
    }
}

void met_print_leaderboard(const Ranked *ranked, int n, int64_t k) {
    int i;
    printf("OK LEADERBOARD k=%" PRId64 " returned=%d\n", k, n);
    for (i = 0; i < n; ++i) {
        printf("L rank=%" PRId64 " id=%s size=%" PRId64 " files=%" PRId64
               " share_bp=%" PRId64 "\n", ranked[i].rank, ranked[i].folder.fid,
               ranked[i].folder.size, ranked[i].folder.files, ranked[i].share);
    }
}

void met_print_report(const Registry *registry) {
    Report report = met_report(registry);
    printf("OK REPORT count=%" PRId64 " bytes=%" PRId64 " files=%" PRId64
           " mean_bytes=%" PRId64 " median_bytes=%" PRId64 " max_id=%s"
           " max_bytes=%" PRId64 " big=%" PRId64 "\n",
           report.count, report.total_bytes, report.total_files, report.mean,
           report.median, report.max_id, report.max_bytes, report.big);
}

void met_print_inspect(const Folder *folder, const Registry *registry) {
    int children = 0;
    int64_t bytes = 0;
    int64_t depth;
    reg_child_stats(registry, folder->fid, &children, &bytes);
    depth = dom_depth(registry, folder->parent);
    printf("OK INSPECT id=%s size=%" PRId64 " files=%" PRId64 " parent=%s"
           " children=%d child_bytes=%" PRId64 " depth=%" PRId64 "\n",
           folder->fid, folder->size, folder->files, folder->parent,
           children, bytes, depth);
}
