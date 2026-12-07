#include "common.h"

const char *const DOM_CATEGORIES[CAT_COUNT] = {
    "DEEP", "MEET", "ADMIN", "REVIEW", "OPS"
};

const char *dom_status_name(StatusCode code)
{
    switch (code) {
    case ST_OK:
        return "OK";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_BAD_ARG:
        return "ARG";
    case ST_RANGE:
        return "RANGE";
    case ST_NOT_FOUND:
        return "NOTFOUND";
    case ST_DUP:
        return "DUP";
    case ST_STATE:
        return "STATE";
    case ST_EMPTY:
        return "EMPTY";
    default:
        return "UNKNOWN";
    }
}

void dom_init(DomTask *task, const char *tid, const char *cat, int64_t est,
              int64_t due)
{
    memset(task, 0, sizeof(*task));
    memcpy(task->tid, tid, strlen(tid) + 1);
    memcpy(task->cat, cat, strlen(cat) + 1);
    task->est = est;
    task->due = due;
    task->spent = 0;
    task->weighted = 0;
    task->logs = 0;
    task->done = false;
    task->done_at = 0;
}

void dom_add_time(DomTask *task, int64_t minutes, int64_t focus)
{
    task->spent += minutes;
    task->weighted += minutes * focus;
    task->logs += 1;
}

int64_t dom_focus_avg(const DomTask *task)
{
    if (task->spent <= 0) {
        return 0;
    }
    return task->weighted / task->spent;
}

int64_t dom_time_bps(const DomTask *task)
{
    int64_t ratio;
    if (task->est <= 0 || task->spent <= 0) {
        return 0;
    }
    ratio = (task->est * 10000) / task->spent;
    return ratio > DOM_TIME_CAP ? DOM_TIME_CAP : ratio;
}

int64_t dom_due_bps(const DomTask *task)
{
    int64_t late;
    int64_t penalty;
    if (!task->done) {
        return 0;
    }
    late = task->done_at - task->due;
    if (late <= 0) {
        return 10000;
    }
    penalty = DOM_LATE_STEP * late;
    return penalty >= 10000 ? 0 : 10000 - penalty;
}

int64_t dom_score(const DomTask *task)
{
    int64_t raw;
    if (!task->done) {
        return 0;
    }
    raw = (dom_time_bps(task) * 5 + dom_focus_avg(task) * 3
           + dom_due_bps(task) * 2) / 10;
    return raw > DOM_SCORE_CAP ? DOM_SCORE_CAP : raw;
}

StatusCode dom_category(const char *text, char out[WORD_MAX])
{
    char name[LEX_TOKEN_MAX];
    size_t len;
    int i;
    len = strlen(text);
    if (len == 0 || len >= sizeof(name)) {
        return ST_BAD_ARG;
    }
    memcpy(name, text, len + 1);
    lex_upper(name);
    for (i = 0; i < CAT_COUNT; i++) {
        if (strcmp(name, DOM_CATEGORIES[i]) == 0) {
            memcpy(out, name, strlen(name) + 1);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

bool dom_alert(const DomTask *task, char *out, size_t cap)
{
    int64_t score = dom_score(task);
    if (score < DOM_ALERT_FLOOR) {
        snprintf(out, cap, "ALERT LOW score=%" PRId64, score);
        return true;
    }
    if (task->spent > task->est * 2) {
        snprintf(out, cap, "ALERT OVERSPEND spent=%" PRId64, task->spent);
        return true;
    }
    return false;
}
