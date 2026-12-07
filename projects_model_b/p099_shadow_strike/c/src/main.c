#include "common.h"

static char *trim_line(char *line)
{
    char *end;
    while (*line != '\0' && isspace((unsigned char)*line)) {
        line++;
    }
    end = line + strlen(line);
    while (end > line && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';
    return line;
}

static const char *arg_text(const Parsed *parsed, const char *key,
                            const char *fallback)
{
    int index;
    for (index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            return parsed->args[index].value;
        }
    }
    return fallback;
}

static void print_error(const char *error)
{
    printf("ERR %s\n", error);
}

static void handle_filter(Engine *engine, const Parsed *parsed)
{
    const char *allowed[] = {"kind", "status", "sort", "limit"};
    char kind[MAX_ID + 1];
    const char *status;
    const char *sort_key;
    int64_t limit;
    const char *error = lex_ensure_keys(parsed, allowed, 4);
    if (error != NULL) {
        print_error(error);
        return;
    }
    error = lex_require_id(parsed, "kind", kind);
    if (error != NULL) {
        print_error(error);
        return;
    }
    if (strcmp(kind, "agents") != 0 && strcmp(kind, "targets") != 0) {
        print_error("ARG");
        return;
    }
    status = arg_text(parsed, "status", "all");
    sort_key = arg_text(parsed, "sort", "id");
    error = lex_optional_int(parsed, "limit", 1, 50, 10, &limit);
    if (error != NULL) {
        print_error(error);
        return;
    }
    if (!engine->initialized) {
        print_error("STATE");
        return;
    }
    if (strcmp(kind, "agents") == 0) {
        Agent rows[MAX_AGENTS];
        int count = srch_filter_agents(&engine->registry, status, sort_key,
                                       limit, rows);
        int index;
        if (count < 0) {
            print_error("ARG");
            return;
        }
        printf("FILTER kind=agents count=%d\n", count);
        for (index = 0; index < count; ++index) {
            printf("AGENT id=%s stealth=%" PRId64 " skill=%" PRId64
                   " strikes=%" PRId64 " detections=%" PRId64
                   " score=%" PRId64 "\n",
                   rows[index].agent_id, rows[index].stealth, rows[index].skill,
                   rows[index].strikes, rows[index].detections, rows[index].score);
        }
        return;
    }
    {
        Target rows[MAX_TARGETS];
        int count = srch_filter_targets(&engine->registry, status, sort_key,
                                        limit, rows);
        int index;
        if (count < 0) {
            print_error("ARG");
            return;
        }
        printf("FILTER kind=targets count=%d\n", count);
        for (index = 0; index < count; ++index) {
            printf("TARGET id=%s guard=%" PRId64 " value=%" PRId64
                   " status=%s\n",
                   rows[index].target_id, rows[index].guard, rows[index].value,
                   rows[index].active ? "active" : "eliminated");
        }
    }
}

static void handle_report(Engine *engine, const Parsed *parsed)
{
    const char *allowed[] = {"section", "limit"};
    char section[MAX_ID + 1];
    int64_t limit;
    const char *error = lex_ensure_keys(parsed, allowed, 2);
    if (error != NULL) {
        print_error(error);
        return;
    }
    error = lex_require_id(parsed, "section", section);
    if (error != NULL) {
        print_error(error);
        return;
    }
    error = lex_optional_int(parsed, "limit", 1, 50, 5, &limit);
    if (error != NULL) {
        print_error(error);
        return;
    }
    if (!engine->initialized) {
        print_error("STATE");
        return;
    }
    if (strcmp(section, "state") == 0) {
        char out[512];
        met_format_state(&engine->registry, &engine->mission, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(section, "metrics") == 0) {
        char out[512];
        met_format_metrics(&engine->registry, &engine->mission, out, sizeof(out));
        printf("%s\n", out);
        return;
    }
    if (strcmp(section, "leaderboard") == 0) {
        Agent rows[MAX_AGENTS];
        char lines[MAX_AGENTS + 1][256];
        int count = srch_leaderboard(&engine->registry, limit, rows);
        int line_count = met_format_leaderboard(rows, count, lines, 256);
        int index;
        for (index = 0; index < line_count; ++index) {
            printf("%s\n", lines[index]);
        }
        return;
    }
    print_error("ARG");
}

static void handle_command(Engine *engine, const Parsed *parsed)
{
    const char *error;
    if (strcmp(parsed->command, "INIT") == 0) {
        error = ops_initialize(engine, parsed);
        if (error != NULL) {
            print_error(error);
            return;
        }
        printf("OK INIT mission=%s security=%" PRId64
               " alert_limit=%" PRId64 " turn_limit=%" PRId64 "\n",
               engine->mission.mission_id, engine->mission.security,
               engine->mission.alert_limit, engine->mission.turn_limit);
        return;
    }
    if (strcmp(parsed->command, "DEPLOY") == 0) {
        DeployResult result;
        error = ops_deploy(engine, parsed, &result);
        if (error != NULL) {
            print_error(error);
            return;
        }
        if (result.is_agent) {
            printf("OK DEPLOY agent=%s stealth=%" PRId64 " skill=%" PRId64 "\n",
                   result.agent.agent_id, result.agent.stealth, result.agent.skill);
        } else {
            printf("OK DEPLOY target=%s guard=%" PRId64 " value=%" PRId64 "\n",
                   result.target.target_id, result.target.guard,
                   result.target.value);
        }
        return;
    }
    if (strcmp(parsed->command, "STRIKE") == 0) {
        StrikeResult result;
        error = ops_strike(engine, parsed, &result);
        if (error != NULL) {
            print_error(error);
            return;
        }
        printf("OK STRIKE agent=%s target=%s result=%s silent=%d"
               " points=%" PRId64 " alert=%" PRId64 " turn=%" PRId64
               " status=%s\n",
               result.agent_id, result.target_id, result.hit ? "hit" : "miss",
               result.silent ? 1 : 0, result.points, result.alert, result.turn,
               dom_status_name(result.status));
        return;
    }
    if (strcmp(parsed->command, "FILTER") == 0) {
        handle_filter(engine, parsed);
        return;
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        handle_report(engine, parsed);
        return;
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        const char *allowed[] = {"steps"};
        int64_t steps;
        RollbackResult result;
        error = lex_ensure_keys(parsed, allowed, 1);
        if (error == NULL) {
            error = lex_optional_int(parsed, "steps", 1, 64, 1, &steps);
        }
        if (error != NULL) {
            print_error(error);
            return;
        }
        error = ops_rollback(engine, (int)steps, &result);
        if (error != NULL) {
            print_error(error);
            return;
        }
        printf("OK ROLLBACK steps=%" PRId64 " reverted=%d alert=%" PRId64
               " turn=%" PRId64 " score=%" PRId64 " status=%s\n",
               steps, result.reverted, result.mission.alert, result.mission.turn,
               reg_total_score(&engine->registry),
               dom_status_name(result.mission.status));
        return;
    }
    print_error("UNKNOWN_COMMAND");
}

int main(void)
{
    Engine engine;
    char line[MAX_LINE];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *text = trim_line(line);
        Parsed parsed;
        const char *error;
        if (*text == '\0') {
            continue;
        }
        error = lex_tokenize(text, &parsed);
        if (error != NULL) {
            print_error(error);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.argc > 0) {
                print_error("SYNTAX");
                continue;
            }
            break;
        }
        handle_command(&engine, &parsed);
    }
    return 0;
}
