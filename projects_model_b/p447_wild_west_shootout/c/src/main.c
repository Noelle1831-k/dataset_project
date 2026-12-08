#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", status_text(status));
}

static StatusCode run_filter(Registry *reg, const Parsed *parsed) {
    Combatant rows[REG_MAX];
    int total = reg_all(reg, rows, REG_MAX);
    int selected = 0;
    StatusCode status = srch_filter(rows, total, parsed, rows, REG_MAX, &selected);
    if (status != ST_OK) return status;
    char output[OUTPUT_CAP];
    met_format_filter(rows, selected, output, sizeof(output));
    printf("%s", output);
    return ST_OK;
}

static StatusCode run_leaderboard(Registry *reg, const Parsed *parsed) {
    char metric[16];
    StatusCode status = dom_read_text(parsed, "metric", metric, sizeof(metric));
    if (status != ST_OK) return status;
    dom_lower(metric, sizeof(metric), metric);
    int64_t limit = 5;
    if (lex_key_index(parsed, "limit") >= 0) {
        status = dom_read_int(parsed, "limit", 1, 50, false, 0, &limit);
        if (status != ST_OK) return status;
    }
    Combatant rows[REG_MAX];
    int total = reg_all(reg, rows, REG_MAX);
    int selected = 0;
    status = srch_leaderboard(rows, total, metric, limit, rows, REG_MAX, &selected);
    if (status != ST_OK) return status;
    char output[OUTPUT_CAP];
    met_format_leaderboard(metric, rows, selected, output, sizeof(output));
    printf("%s", output);
    return ST_OK;
}

static StatusCode run_command(Registry *reg, Journal *journal,
                              const Parsed *parsed, bool *stop) {
    const char *command = parsed->command;
    StatusCode status;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (parsed->argc != 0) return ST_SYNTAX;
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        static const char *const required[] = {
            "id", "name", "role", "hp", "ammo", "acc", "bounty"
        };
        static const char *const optional[] = {"weapon"};
        status = lex_require(parsed, required, 7, optional, 1);
        if (status != ST_OK) return status;
        Combatant entity;
        status = ops_register(reg, journal, parsed, &entity);
        if (status != ST_OK) return status;
        printf("OK REGISTER %s role=%s score=%" PRId64 "\n",
               entity.ident, entity.role, dom_score(&entity));
        return ST_OK;
    }
    if (strcmp(command, "ENGAGE") == 0) {
        static const char *const required[] = {
            "id", "target", "weapon", "shots", "distance"
        };
        status = lex_require(parsed, required, 5, NULL, 0);
        if (status != ST_OK) return status;
        EngageResult duel;
        status = ops_engage(reg, journal, parsed, &duel);
        if (status != ST_OK) return status;
        printf("OK ENGAGE %s->%s shots=%" PRId64 " hits=%" PRId64
               " damage=%" PRId64 " target_hp=%" PRId64 " status=%s\n",
               duel.attacker, duel.target, duel.shots, duel.hits, duel.damage,
               duel.target_hp, duel.status);
        return ST_OK;
    }
    if (strcmp(command, "UPDATE") == 0) {
        static const char *const required[] = {"id", "field", "value"};
        status = lex_require(parsed, required, 3, NULL, 0);
        if (status != ST_OK) return status;
        UpdateResult update;
        status = ops_update(reg, journal, parsed, &update);
        if (status != ST_OK) return status;
        printf("OK UPDATE %s %s=%s\n", update.ident, update.field, update.value);
        return ST_OK;
    }
    if (strcmp(command, "REMOVE") == 0) {
        static const char *const required[] = {"id"};
        status = lex_require(parsed, required, 1, NULL, 0);
        if (status != ST_OK) return status;
        char ident[20];
        status = ops_remove(reg, journal, parsed, ident, sizeof(ident));
        if (status != ST_OK) return status;
        printf("OK REMOVE %s\n", ident);
        return ST_OK;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        static const char *const required[] = {"steps"};
        status = lex_require(parsed, required, 1, NULL, 0);
        if (status != ST_OK) return status;
        char raw[24];
        status = dom_read_text(parsed, "steps", raw, sizeof(raw));
        if (status != ST_OK) return status;
        int64_t steps = 0;
        status = lex_parse_i64(raw, 1, 100, &steps);
        if (status != ST_OK) return status;
        int64_t remaining = 0;
        status = jrn_rollback(journal, steps, reg, &remaining);
        if (status != ST_OK) return status;
        printf("OK ROLLBACK steps=%" PRId64 " remaining=%" PRId64 "\n",
               steps, remaining);
        return ST_OK;
    }
    if (strcmp(command, "FILTER") == 0) {
        static const char *const optional[] = {
            "role", "weapon", "status", "min_hp", "max_hp", "sort", "order", "limit"
        };
        status = lex_require(parsed, NULL, 0, optional, 8);
        if (status != ST_OK) return status;
        return run_filter(reg, parsed);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        static const char *const required[] = {"metric"};
        static const char *const optional[] = {"limit"};
        status = lex_require(parsed, required, 1, optional, 1);
        if (status != ST_OK) return status;
        return run_leaderboard(reg, parsed);
    }
    return ST_CMD;
}

int run_cli(void) {
    Registry reg;
    memset(&reg, 0, sizeof(reg));
    Journal journal;
    jrn_init(&journal);
    char line[LINE_MAX_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        StatusCode status = lex_command(line, &parsed);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (!parsed.actionable) {
            continue;
        }
        bool stop = false;
        status = run_command(&reg, &journal, &parsed, &stop);
        if (status != ST_OK) {
            print_error(status);
        }
        if (stop) {
            break;
        }
    }
    jrn_clear(&journal);
    return 0;
}

int main(void) {
    return run_cli();
}
