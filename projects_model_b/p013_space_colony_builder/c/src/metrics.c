#include "common.h"

static int score_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Summary met_summarize(const int64_t *scores, int n) {
    Summary summary = {0, 0, 0};
    if (n <= 0) {
        return summary;
    }
    int64_t ordered[REG_CAP];
    int64_t total = 0;
    for (int i = 0; i < n; i++) {
        ordered[i] = scores[i];
        total += scores[i];
    }
    qsort(ordered, (size_t)n, sizeof(int64_t), score_compare);
    summary.count = n;
    summary.mean = total / n;
    if (n % 2 == 1) {
        summary.median = ordered[n / 2];
    } else {
        summary.median = (ordered[n / 2 - 1] + ordered[n / 2]) / 2;
    }
    return summary;
}

void met_structure_summary(const Colony *colony, char *out, size_t cap) {
    static const char *order[] = {"extractor", "farm", "habitat", "lab", "solar"};
    char joined[128] = "";
    size_t used = 0;
    for (int i = 0; i < 5; i++) {
        int64_t level = dom_structure_level(colony, order[i]);
        if (level <= 0) {
            continue;
        }
        int written = snprintf(joined + used, sizeof(joined) - used,
                               "%s%s:%" PRId64, used > 0 ? "," : "",
                               order[i], level);
        if (written > 0) {
            used += (size_t)written;
        }
    }
    snprintf(out, cap, "%s", used > 0 ? joined : "none");
}

void met_status_line(const Colony *colony, char *out, size_t cap) {
    char structures[128];
    met_structure_summary(colony, structures, sizeof(structures));
    snprintf(out, cap,
             "STATUS id=%s planet=%s tick=%" PRId64 " pop=%" PRId64 "/%" PRId64
             " credits=%" PRId64 " minerals=%" PRId64 " food=%" PRId64
             " oxygen=%" PRId64 " research=%" PRId64 " structures=%s score=%" PRId64,
             colony->id, colony->planet, colony->tick, colony->pop,
             dom_capacity(colony), colony->credits, colony->minerals, colony->food,
             colony->oxygen, colony->research, structures, dom_score(colony));
}

void met_rank_header(Colony **colonies, int n, char *out, size_t cap) {
    int64_t scores[REG_CAP];
    for (int i = 0; i < n; i++) {
        scores[i] = dom_score(colonies[i]);
    }
    Summary summary = met_summarize(scores, n);
    snprintf(out, cap, "RANK count=%" PRId64 " mean=%" PRId64 " median=%" PRId64,
             summary.count, summary.mean, summary.median);
}

void met_rank_entry(int position, const Colony *colony, char *out, size_t cap) {
    snprintf(out, cap, "#%d %s score=%" PRId64, position, colony->id,
             dom_score(colony));
}
