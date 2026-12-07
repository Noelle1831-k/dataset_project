#include "common.h"

static void op_register(Registry *registry, Journal *journal, char **args,
                        int count, Output *output) {
    Athlete athlete;
    char error[16];
    if (dom_decode(args, count, &athlete, error) != ST_OK) {
        char bad[LINE_CHARS];
        snprintf(bad, sizeof(bad), "ERR %s", error);
        out_add(output, bad);
        return;
    }
    if (reg_find(registry, athlete.id) >= 0) {
        out_add(output, "ERR EXISTS");
        return;
    }
    Snapshot snapshot = reg_snapshot(registry);
    jrn_record(journal, snapshot);
    reg_add(registry, &athlete);
    char line[LINE_CHARS];
    snprintf(line, sizeof(line), "OK REGISTER %" PRId64 " %s %s %" PRId64 " %" PRId64,
             athlete.id, athlete.name, athlete.sport, athlete.skill, athlete.avail);
    out_add(output, line);
}

static void op_update(Registry *registry, Journal *journal, char **args,
                      int count, Output *output) {
    if (count != 2) {
        out_add(output, "ERR SYNTAX");
        return;
    }
    int64_t aid = 0;
    char *field = NULL;
    char *raw = NULL;
    if (!lex_int(args[0], 1, 9999, &aid) || !lex_assignment(args[1], &field, &raw)) {
        out_add(output, "ERR ARG");
        return;
    }
    Athlete *athlete = reg_get(registry, aid);
    if (athlete == NULL) {
        out_add(output, "ERR NOT_FOUND");
        return;
    }
    Athlete candidate = *athlete;
    char error[16];
    if (dom_apply(&candidate, field, raw, error) != ST_OK) {
        char line[LINE_CHARS];
        snprintf(line, sizeof(line), "ERR %s", error);
        out_add(output, line);
        return;
    }
    Snapshot snapshot = reg_snapshot(registry);
    jrn_record(journal, snapshot);
    athlete->name[0] = '\0';
    snprintf(athlete->name, sizeof(athlete->name), "%s", candidate.name);
    snprintf(athlete->sport, sizeof(athlete->sport), "%s", candidate.sport);
    athlete->skill = candidate.skill;
    athlete->avail = candidate.avail;
    char line[LINE_CHARS];
    snprintf(line, sizeof(line), "OK UPDATE %" PRId64 " %s=%s", aid, field, raw);
    out_add(output, line);
}

static void op_remove(Registry *registry, Journal *journal, char **args,
                      int count, Output *output) {
    if (count != 1) {
        out_add(output, "ERR SYNTAX");
        return;
    }
    int64_t aid = 0;
    if (!lex_int(args[0], 1, 9999, &aid)) {
        out_add(output, "ERR ARG");
        return;
    }
    if (reg_get(registry, aid) == NULL) {
        out_add(output, "ERR NOT_FOUND");
        return;
    }
    Snapshot snapshot = reg_snapshot(registry);
    jrn_record(journal, snapshot);
    reg_remove(registry, aid);
    char line[LINE_CHARS];
    snprintf(line, sizeof(line), "OK REMOVE %" PRId64, aid);
    out_add(output, line);
}

static void op_match(Registry *registry, Journal *journal, char **args,
                     int count, Output *output) {
    if (count != 1) {
        out_add(output, "ERR SYNTAX");
        return;
    }
    int64_t aid = 0;
    if (!lex_int(args[0], 1, 9999, &aid)) {
        out_add(output, "ERR ARG");
        return;
    }
    Athlete *subject = reg_get(registry, aid);
    if (subject == NULL) {
        out_add(output, "ERR NOT_FOUND");
        return;
    }
    int64_t partner = 0, avail_gap = 0, skill_gap = 0;
    if (!srch_best(registry, subject, &partner, &avail_gap, &skill_gap)) {
        out_add(output, "ERR EMPTY");
        return;
    }
    int64_t score = 1000 - 40 * skill_gap - 8 * avail_gap;
    if (score < 0) score = 0;
    Snapshot snapshot = reg_snapshot(registry);
    jrn_record(journal, snapshot);
    subject->matches += 1;
    Athlete *other = reg_get(registry, partner);
    if (other != NULL) other->matches += 1;
    char line[LINE_CHARS];
    snprintf(line, sizeof(line),
             "MATCH %" PRId64 " %" PRId64 " avail_gap=%" PRId64
             " skill_gap=%" PRId64 " score=%" PRId64,
             aid, partner, avail_gap, skill_gap, score);
    out_add(output, line);
}

static void op_filter(Registry *registry, char **args, int count, Output *output) {
    FilterSpec spec;
    if (srch_parse_filter(args, count, &spec) != ST_OK) {
        out_add(output, "ERR ARG");
        return;
    }
    Athlete rows[50];
    int kept = srch_filter(registry, &spec, rows, 50);
    char line[LINE_CHARS];
    snprintf(line, sizeof(line), "FILTER %d", kept);
    out_add(output, line);
    for (int i = 0; i < kept; i += 1) {
        snprintf(line, sizeof(line), "ROW %" PRId64 " %s %s %" PRId64 " %" PRId64 " %" PRId64,
                 rows[i].id, rows[i].name, rows[i].sport, rows[i].skill,
                 rows[i].avail, rows[i].matches);
        out_add(output, line);
    }
}

static void op_rollback(Registry *registry, Journal *journal, char **args,
                        int count, Output *output) {
    if (count != 1) {
        out_add(output, "ERR SYNTAX");
        return;
    }
    int64_t steps = 0;
    if (!lex_int(args[0], 1, 1000, &steps)) {
        out_add(output, "ERR ARG");
        return;
    }
    if (jrn_rollback(journal, registry, steps) != ST_OK) {
        out_add(output, "ERR EMPTY");
        return;
    }
    char line[LINE_CHARS];
    snprintf(line, sizeof(line), "ROLLBACK %" PRId64 " %zu", steps, jrn_size(journal));
    out_add(output, line);
}

int ops_execute(Registry *registry, Journal *journal, char **tokens,
                int count, Output *output, bool *stop) {
    *stop = false;
    if (count == 0) return 0;
    char command[16];
    size_t length = strlen(tokens[0]);
    if (length >= sizeof(command)) return -1;
    for (size_t i = 0; i <= length; i += 1) {
        command[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        *stop = true;
        return 0;
    }
    if (strcmp(command, "REGISTER") == 0) op_register(registry, journal, tokens + 1, count - 1, output);
    else if (strcmp(command, "UPDATE") == 0) op_update(registry, journal, tokens + 1, count - 1, output);
    else if (strcmp(command, "REMOVE") == 0) op_remove(registry, journal, tokens + 1, count - 1, output);
    else if (strcmp(command, "MATCH") == 0) op_match(registry, journal, tokens + 1, count - 1, output);
    else if (strcmp(command, "FILTER") == 0) op_filter(registry, tokens + 1, count - 1, output);
    else if (strcmp(command, "ROLLBACK") == 0) op_rollback(registry, journal, tokens + 1, count - 1, output);
    else if (strcmp(command, "INSPECT") == 0) {
        if (count != 2) out_add(output, "ERR SYNTAX");
        else {
            int64_t aid = 0;
            if (!lex_int(tokens[1], 1, 9999, &aid)) out_add(output, "ERR ARG");
            else {
                Athlete *athlete = reg_get(registry, aid);
                if (athlete == NULL) out_add(output, "ERR NOT_FOUND");
                else {
                    char line[LINE_CHARS];
                    snprintf(line, sizeof(line), "ATHLETE %" PRId64 " %s %s %" PRId64 " %" PRId64 " %" PRId64,
                             athlete->id, athlete->name, athlete->sport,
                             athlete->skill, athlete->avail, athlete->matches);
                    out_add(output, line);
                }
            }
        }
    } else if (strcmp(command, "STATS") == 0) {
        if (count != 1) out_add(output, "ERR SYNTAX");
        else met_render(registry, output);
    } else {
        out_add(output, "ERR SYNTAX");
    }
    return 0;
}
