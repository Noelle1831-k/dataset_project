#include "common.h"

void met_clear(OutputLines *out)
{
    out->count = 0;
}

int met_add_text(OutputLines *out, const char *text)
{
    if (out->count >= OUTPUT_ROWS) {
        return 0;
    }
    snprintf(out->rows[out->count], LINE_CAP, "%s", text);
    ++out->count;
    return 1;
}

PlanTotals met_plan_totals(const Plan *plan)
{
    PlanTotals totals;
    int index;
    totals.count = plan->session_count;
    totals.volume = 0;
    totals.strain = 0;
    for (index = 0; index < plan->session_count; ++index) {
        totals.volume += plan->sessions[index].volume;
        totals.strain += plan->sessions[index].strain;
    }
    totals.average = totals.count > 0 ? totals.strain / totals.count : 0;
    return totals;
}

const Session *met_best_session(const Plan *plan)
{
    const Session *best = NULL;
    int index;
    for (index = 0; index < plan->session_count; ++index) {
        const Session *session = &plan->sessions[index];
        if (best == NULL || session->volume > best->volume) {
            best = session;
        } else if (session->volume == best->volume && session->seq < best->seq) {
            best = session;
        }
    }
    return best;
}

void met_report(const Plan *plan, OutputLines *out)
{
    PlanTotals totals = met_plan_totals(plan);
    const Session *best = met_best_session(plan);
    char text[LINE_CAP];
    snprintf(text, sizeof(text),
             "OK REPORT id=%s sport=%s goal=%s weeks=%d weekly=%d"
             " sessions=%d capacity=%" PRId64,
             plan->id, plan->sport, plan->goal, plan->weeks, plan->weekly,
             totals.count, dom_capacity(plan));
    met_add_text(out, text);
    snprintf(text, sizeof(text),
             "TOTALS volume=%" PRId64 " strain=%" PRId64 " avg_strain=%" PRId64,
             totals.volume, totals.strain, totals.average);
    met_add_text(out, text);
    if (best == NULL) {
        met_add_text(out, "BEST seq=0 volume=0 strain=0");
    } else {
        snprintf(text, sizeof(text),
                 "BEST seq=%d volume=%" PRId64 " strain=%" PRId64,
                 best->seq, best->volume, best->strain);
        met_add_text(out, text);
    }
    snprintf(text, sizeof(text), "STATUS %s", dom_status(plan));
    met_add_text(out, text);
    snprintf(text, sizeof(text), "TIP %s", dom_tip(plan));
    met_add_text(out, text);
}

void met_rank(const char *sport, const char *metric, const RankRow *rows,
              int count, OutputLines *out)
{
    char text[LINE_CAP];
    int index;
    snprintf(text, sizeof(text), "OK RANK sport=%s metric=%s count=%d", sport,
             metric, count);
    met_add_text(out, text);
    for (index = 0; index < count; ++index) {
        snprintf(text, sizeof(text), "RANK pos=%d id=%s value=%" PRId64,
                 index + 1, rows[index].plan->id, rows[index].value);
        met_add_text(out, text);
    }
}
