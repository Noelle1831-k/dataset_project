#include "common.h"

int64_t met_bmi(const Member *member)
{
    int64_t height = member->height_cm;
    return (member->weight10 * 10000) / (height * height);
}

int met_score(const Member *member)
{
    int score = 100;
    int64_t bmi = met_bmi(member);
    if (bmi >= 300) {
        score -= 20;
    } else if (bmi > 249) {
        int64_t penalty = ((bmi - 249) * 10) / 50;
        score -= penalty > 20 ? 20 : (int)penalty;
    } else if (bmi < 185) {
        int64_t penalty = ((185 - bmi) * 10) / 50;
        score -= penalty > 20 ? 20 : (int)penalty;
    }
    if (member->bp_sys >= 0) {
        score -= member->bp_sys >= 140 ? 20 : (member->bp_sys >= 130 ? 10 : 0);
    }
    if (member->bp_dia >= 0) {
        score -= member->bp_dia >= 90 ? 20 : (member->bp_dia >= 80 ? 10 : 0);
    }
    if (member->steps < 0) {
        score -= 5;
    } else if (member->goal > 0 && member->steps >= member->goal) {
        score += 10;
    } else if (member->goal > 0 && (int64_t)member->steps * 2 < member->goal) {
        score -= 10;
    }
    if (score < 0) return 0;
    if (score > 100) return 100;
    return score;
}

int64_t met_value(const Member *member, const char *metric)
{
    if (strcmp(metric, "score") == 0) return met_score(member);
    if (strcmp(metric, "bmi") == 0) return met_bmi(member);
    if (strcmp(metric, "steps") == 0) {
        return member->steps < 0 ? -1 : member->steps;
    }
    if (strcmp(metric, "weight") == 0) return member->weight10;
    return member->logs;
}

void met_format_tenths(int64_t value, char *out, size_t cap)
{
    snprintf(out, cap, "%" PRId64 ".%" PRId64, value / 10, value % 10);
}

void met_rank_line(int position, const Member *member, const char *metric,
                   char *out, size_t cap)
{
    char value[64];
    int score = met_score(member);
    if (strcmp(metric, "score") == 0) {
        snprintf(out, cap, "RANK pos=%d id=%s score=%d", position, member->id, score);
        return;
    }
    if (strcmp(metric, "bmi") == 0) {
        met_format_tenths(met_bmi(member), value, sizeof(value));
    } else if (strcmp(metric, "weight") == 0) {
        met_format_tenths(member->weight10, value, sizeof(value));
    } else {
        snprintf(value, sizeof(value), "%" PRId64, met_value(member, metric));
    }
    snprintf(out, cap, "RANK pos=%d id=%s %s=%s score=%d",
             position, member->id, metric, value, score);
}

void met_member_report(const Member *member, int appointments, int next_day,
                       char *out, size_t cap)
{
    char bp[64] = "--/--";
    char steps[32] = "--";
    char next[32] = "--";
    char bmi[32];
    char weight[32];
    if (member->bp_sys >= 0 && member->bp_dia >= 0) {
        snprintf(bp, sizeof(bp), "%d/%d", member->bp_sys, member->bp_dia);
    }
    if (member->steps >= 0) {
        snprintf(steps, sizeof(steps), "%d", member->steps);
    }
    if (next_day >= 0) {
        snprintf(next, sizeof(next), "%d", next_day);
    }
    met_format_tenths(met_bmi(member), bmi, sizeof(bmi));
    met_format_tenths(member->weight10, weight, sizeof(weight));
    snprintf(out, cap,
             "REPORT id=%s name=%s age=%d role=%s bmi=%s score=%d logs=%d "
             "goal=%" PRId64 " weight=%s height=%d bp=%s steps=%s "
             "next_appt=%s appts=%d",
             member->id, member->name, member->age, dom_role_name(member->role),
             bmi, met_score(member), member->logs, member->goal, weight,
             member->height_cm, bp, steps, next, appointments);
}

void met_summary(const Member *members, int count, char *out, size_t cap)
{
    if (count <= 0) {
        snprintf(out, cap,
                 "SUMMARY count=0 mean_score=0 median_score=0 p90_score=0 outliers=0");
        return;
    }
    int scores[MAX_MEMBERS];
    int64_t total = 0;
    for (int i = 0; i < count; i++) {
        scores[i] = met_score(&members[i]);
        total += scores[i];
    }
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (scores[j] < scores[i]) {
                int swap = scores[i];
                scores[i] = scores[j];
                scores[j] = swap;
            }
        }
    }
    int mean = (int)(total / count);
    int middle = count / 2;
    int median = scores[middle];
    if (count % 2 == 0) {
        median = (scores[middle - 1] + scores[middle]) / 2;
    }
    int p90 = scores[(9 * (count - 1)) / 10];
    int outliers = 0;
    for (int i = 0; i < count; i++) {
        if (scores[i] < 60) outliers++;
    }
    snprintf(out, cap,
             "SUMMARY count=%d mean_score=%d median_score=%d p90_score=%d "
             "outliers=%d", count, mean, median, p90, outliers);
}
