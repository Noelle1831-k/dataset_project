#include "common.h"

void out_add(Output *output, const char *format, ...) {
    if (output->count >= OUT_MAX_LINES) return;
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(output->lines[output->count], OUT_LINE_MAX, format, arguments);
    va_end(arguments);
    ++output->count;
}

void out_print(const Output *output) {
    for (int index = 0; index < output->count; ++index) printf("%s\n", output->lines[index]);
}

static int compare_i64(const void *left, const void *right) {
    const i64 a = *(const i64 *)left;
    const i64 b = *(const i64 *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_summarize(const Mission *missions, size_t count, Summary *summary) {
    summary->count = (i64)count;
    summary->total = 0;
    summary->maximum = 0;
    summary->mean = 0;
    summary->median = 0;
    if (count == 0) return;
    i64 *values = (i64 *)malloc(count * sizeof(i64));
    for (size_t index = 0; index < count; ++index) {
        summary->total += missions[index].science;
        if (missions[index].science > summary->maximum) summary->maximum = missions[index].science;
        if (values != NULL) values[index] = missions[index].science;
    }
    summary->mean = summary->total / (i64)count;
    if (values != NULL) {
        qsort(values, count, sizeof(i64), compare_i64);
        const size_t middle = count / 2;
        summary->median = count % 2 == 1 ? values[middle]
            : (values[middle - 1] + values[middle]) / 2;
        free(values);
    }
}

void met_add_summary(Output *output, const Summary *summary) {
    out_add(output, "SUMMARY missions=%" PRId64 " science_total=%" PRId64
            " science_mean=%" PRId64 " science_median=%" PRId64 " science_max=%" PRId64,
            summary->count, summary->total, summary->mean, summary->median, summary->maximum);
}

void met_add_mission(Output *output, const Mission *mission) {
    out_add(output, "MISSION id=%s at=%s fuel=%" PRId64 "/%" PRId64
            " hull=%" PRId64 "/%" PRId64 " credits=%" PRId64 " science=%" PRId64
            " scans=%" PRId64 " lab=%" PRId64 " alerts=%" PRId64,
            mission->mid, mission->at, mission->fuel, mission->fuel_max,
            mission->hull, mission->hull_max, mission->credits, mission->science,
            mission->scans, mission->lab, mission->alerts);
}

void met_add_rank(Output *output, size_t place, const Mission *mission) {
    out_add(output, "RANK rank=%zu id=%s science=%" PRId64 " fuel=%" PRId64
            " hull=%" PRId64 " at=%s", place, mission->mid, mission->science,
            mission->fuel, mission->hull, mission->at);
}

const char *status_code(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_DUP: return "DUP";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_FUEL: return "FUEL";
        case ST_CREDITS: return "CREDITS";
        case ST_HULL: return "HULL";
        case ST_ROLLBACK: return "ROLLBACK";
        case ST_STATE: return "STATE";
        default: return "STATE";
    }
}
