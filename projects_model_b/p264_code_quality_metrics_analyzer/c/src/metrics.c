#include "common.h"

int64_t met_score(const Project *project) {
    int64_t complexity_score = 10000 - project->complexity * 10;
    int64_t raw = project->coverage * 35 + project->style * 25 +
                  (10000 - project->duplication) * 25 + complexity_score * 15;
    return raw / 1000;
}

const char *met_grade(int64_t score) {
    if (score >= 850) {
        return "excellent";
    }
    if (score >= 700) {
        return "healthy";
    }
    if (score >= 500) {
        return "watch";
    }
    return "critical";
}

static void alert_text(const Project *project, char *buffer, size_t size) {
    size_t used = 0;
    buffer[0] = '\0';
    const char *codes[4];
    int count = 0;
    if (project->duplication >= 3000) {
        codes[count++] = "DUP";
    }
    if (project->coverage < 7000) {
        codes[count++] = "COV";
    }
    if (project->style < 7500) {
        codes[count++] = "STYLE";
    }
    if (project->complexity >= 750) {
        codes[count++] = "CMPLX";
    }
    for (int index = 0; index < count; ++index) {
        int written = snprintf(buffer + used, size - used, "%s%s",
                               index == 0 ? "" : ",", codes[index]);
        if (written < 0 || (size_t)written >= size - used) {
            break;
        }
        used += (size_t)written;
    }
    if (count == 0) {
        snprintf(buffer, size, "NONE");
    }
}

void met_mutation_line(char *buffer, size_t size, const char *action,
                       const Project *project, const char *field_name,
                       int64_t value, int has_field) {
    int64_t score = met_score(project);
    if (has_field) {
        snprintf(buffer, size,
                 "OK %s id=%s field=%s value=%" PRId64 " score=%" PRId64 " grade=%s",
                 action, project->id, field_name, value, score, met_grade(score));
    } else {
        snprintf(buffer, size, "OK %s id=%s score=%" PRId64 " grade=%s",
                 action, project->id, score, met_grade(score));
    }
}

void met_report_line(char *buffer, size_t size, const Project *project) {
    char alerts[64];
    alert_text(project, alerts, sizeof(alerts));
    int64_t score = met_score(project);
    snprintf(buffer, size,
             "REPORT id=%s complexity=%" PRId64 " duplication=%" PRId64
             " coverage=%" PRId64 " style=%" PRId64 " score=%" PRId64
             " grade=%s alerts=%s",
             project->id, project->complexity, project->duplication,
             project->coverage, project->style, score, met_grade(score), alerts);
}

void met_project_line(char *buffer, size_t size, const Project *project) {
    int64_t score = met_score(project);
    snprintf(buffer, size,
             "PROJECT id=%s complexity=%" PRId64 " duplication=%" PRId64
             " coverage=%" PRId64 " style=%" PRId64 " score=%" PRId64 " grade=%s",
             project->id, project->complexity, project->duplication,
             project->coverage, project->style, score, met_grade(score));
}

void met_rank_line(char *buffer, size_t size, int rank, const Project *project) {
    snprintf(buffer, size, "RANK %d id=%s score=%" PRId64,
             rank, project->id, met_score(project));
}

void met_rollback_line(char *buffer, size_t size, int applied, int remaining) {
    snprintf(buffer, size, "ROLLBACK applied=%d history=%d", applied, remaining);
}
