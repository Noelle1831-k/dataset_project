#include "app.h"

void lines_clear(LineList *out) {
    out->count = 0;
}

void lines_add(LineList *out, const char *text) {
    if (out->count >= MAX_LINES) {
        return;
    }
    strncpy(out->lines[out->count], text, LINE_MAX - 1);
    out->lines[out->count][LINE_MAX - 1] = '\0';
    out->count += 1;
}

long long ratio_percent(long long part, long long whole) {
    if (whole <= 0) {
        return 0;
    }
    return (part * 100) / whole;
}

long long score_value(const Empire *emp) {
    long long base = emp->gold / 2 + emp->food / 3 + emp->wood / 4;
    base += attack_power(emp) * 10;
    base += defense_value(emp) * 5;
    base += emp->turn;
    return base;
}

void analytics_stats(const Empire *emp, int depth, LineList *out) {
    char line[LINE_MAX];
    snprintf(line, sizeof(line), "STAT gold %lld", emp->gold);
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT food %lld", emp->food);
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT wood %lld", emp->wood);
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT turn %lld", emp->turn);
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT power %lld", attack_power(emp));
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT defense %lld", defense_value(emp));
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT upkeep %lld", upkeep_value(emp));
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT buildings %lld", total_buildings(emp));
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT units %lld", total_units(emp));
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT score %lld", score_value(emp));
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT raids %lld", emp->raids);
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT wins %lld", emp->wins);
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT deserters %lld", emp->deserters);
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT winrate %lld",
             ratio_percent(emp->wins, emp->raids));
    lines_add(out, line);
    snprintf(line, sizeof(line), "STAT depth %d", depth);
    lines_add(out, line);
}
