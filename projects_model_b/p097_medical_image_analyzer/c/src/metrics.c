#include "common.h"

void met_reset(LineBuffer *buffer) {
    buffer->count = 0;
}

bool met_add(LineBuffer *buffer, const char *line) {
    if (buffer->count >= MAX_LINE_COUNT) {
        return false;
    }
    snprintf(buffer->items[buffer->count], MAX_LINE_LEN, "%s", line);
    buffer->count++;
    return true;
}

static void finding_line(int number, const Lesion *lesion, char *line,
                         size_t capacity) {
    snprintf(line, capacity,
             "FINDING n=%d type=%s size=%" PRId64 " confidence=%" PRId64
             " points=%" PRId64, number, lesion->kind, lesion->size,
             lesion->confidence, dom_lesion_points(lesion));
}

void met_inspect(const Study *study, LineBuffer *out) {
    int64_t score = dom_score(study);
    char alerts[96];
    char line[MAX_LINE_LEN];
    dom_alerts(study, alerts, sizeof(alerts));
    snprintf(line, sizeof(line),
             "OK INSPECT id=%s modality=%s region=%s quality=%" PRId64
             " status=%s lesions=%d score=%" PRId64 " grade=%s alerts=%s",
             study->ident, study->modality, study->region, study->quality,
             dom_status(study), study->lesion_count, score, dom_grade(score),
             alerts);
    met_add(out, line);
    for (int index = 0; index < study->lesion_count; index++) {
        finding_line(index + 1, &study->lesions[index], line, sizeof(line));
        met_add(out, line);
    }
}

void met_report(const Study *study, LineBuffer *out) {
    int64_t score = dom_score(study);
    char alerts[96];
    char line[MAX_LINE_LEN];
    dom_alerts(study, alerts, sizeof(alerts));
    snprintf(line, sizeof(line),
             "BEGIN_REPORT id=%s modality=%s region=%s quality=%" PRId64,
             study->ident, study->modality, study->region, study->quality);
    met_add(out, line);
    for (int index = 0; index < study->lesion_count; index++) {
        finding_line(index + 1, &study->lesions[index], line, sizeof(line));
        met_add(out, line);
    }
    snprintf(line, sizeof(line),
             "SUMMARY lesions=%d score=%" PRId64 " grade=%s alerts=%s",
             study->lesion_count, score, dom_grade(score), alerts);
    met_add(out, line);
    snprintf(line, sizeof(line), "END_REPORT id=%s status=%s",
             study->ident, dom_status(study));
    met_add(out, line);
}

const char *status_line(StatusCode status) {
    switch (status) {
    case ST_SYNTAX:
        return "ERR SYNTAX";
    case ST_BAD_ARG:
        return "ERR ARG";
    case ST_DUPLICATE:
        return "ERR DUPLICATE";
    case ST_NOT_FOUND:
        return "ERR NOT_FOUND";
    case ST_EMPTY:
        return "ERR EMPTY";
    case ST_RANGE:
        return "ERR RANGE";
    case ST_LIMIT:
        return "ERR LIMIT";
    case ST_STATE:
        return "ERR STATE";
    default:
        return "ERR SYNTAX";
    }
}
