#include "common.h"

typedef struct {
    State state;
    Registry registry;
    Journal journal;
    OpsEngine engine;
} TycoonCLI;

static const char *const INIT_REQUIRED[] = {"capital"};
static const char *const HIRE_REQUIRED[] = {"id", "role", "skill", "salary"};
static const char *const UPDATE_REQUIRED[] = {"id"};
static const char *const UPDATE_OPTIONAL[] = {"skill", "salary"};
static const char *const REMOVE_REQUIRED[] = {"id"};
static const char *const STEP_REQUIRED[] = {"demand", "price", "marketing"};
static const char *const ROLLBACK_REQUIRED[] = {"steps"};
static const char *const REPORT_OPTIONAL[] = {"role", "sort", "top"};
static const char *const ROLE_CHOICES[] = {"ENG", "SALES", "OPS"};

static void emit_error(StatusCode status) {
    printf("ERR %s\n", status_name(status));
}

static void emit_output(const OutputLines *out) {
    for (int index = 0; index < out->count; ++index) {
        printf("%s\n", out->lines[index]);
    }
}

static bool known_sort_key(const char *key) {
    return strcmp(key, "skill") == 0 || strcmp(key, "salary") == 0 ||
           strcmp(key, "id") == 0;
}

static void run_command(TycoonCLI *cli, const LexLine *line, bool *stop) {
    OutputLines out;
    StatusCode status;
    out.count = 0;
    if (strcmp(line->command, "INIT") == 0) {
        status = lex_require_fields(line, INIT_REQUIRED, 1, NULL, 0);
        if (status != ST_OK) {
            emit_error(status);
            return;
        }
        int64_t capital = dom_validate_capital(lex_get(line, "capital"), &status);
        if (status != ST_OK) {
            emit_error(status);
            return;
        }
        dom_reset(&cli->state, capital);
        jrn_clear(&cli->journal);
        printf("OK INIT capital=%" PRId64 " turn=0 staff=0\n", capital);
    } else if (strcmp(line->command, "HIRE") == 0) {
        status = lex_require_fields(line, HIRE_REQUIRED, 4, NULL, 0);
        if (status == ST_OK) {
            Employee employee;
            status = dom_create_employee(lex_get(line, "id"), lex_get(line, "role"),
                                         lex_get(line, "skill"),
                                         lex_get(line, "salary"), &employee);
            if (status == ST_OK) {
                status = ops_hire(&cli->state, &cli->registry, &cli->engine,
                                  &employee, &out);
            }
        }
        if (status != ST_OK) {
            emit_error(status);
        } else {
            emit_output(&out);
        }
    } else if (strcmp(line->command, "UPDATE") == 0) {
        char id[MAX_ID_LEN + 1];
        int64_t skill = 0;
        int64_t salary = 0;
        const char *skill_text;
        const char *salary_text;
        status = lex_require_fields(line, UPDATE_REQUIRED, 1, UPDATE_OPTIONAL, 2);
        if (status == ST_OK) {
            status = lex_parse_id(lex_get(line, "id"), id);
        }
        skill_text = lex_get(line, "skill");
        salary_text = lex_get(line, "salary");
        if (status == ST_OK && skill_text != NULL) {
            status = lex_parse_int(skill_text, 0, 100, &skill);
        }
        if (status == ST_OK && salary_text != NULL) {
            status = lex_parse_int(salary_text, 0, 100000, &salary);
        }
        if (status == ST_OK) {
            status = ops_update(&cli->state, &cli->registry, &cli->engine, id,
                                skill_text != NULL, skill, salary_text != NULL,
                                salary, &out);
        }
        if (status != ST_OK) {
            emit_error(status);
        } else {
            emit_output(&out);
        }
    } else if (strcmp(line->command, "REMOVE") == 0) {
        char id[MAX_ID_LEN + 1];
        status = lex_require_fields(line, REMOVE_REQUIRED, 1, NULL, 0);
        if (status == ST_OK) {
            status = lex_parse_id(lex_get(line, "id"), id);
        }
        if (status == ST_OK) {
            status = ops_remove(&cli->state, &cli->registry, &cli->engine, id, &out);
        }
        if (status != ST_OK) {
            emit_error(status);
        } else {
            emit_output(&out);
        }
    } else if (strcmp(line->command, "STEP") == 0) {
        int64_t demand = 0;
        int64_t price = 0;
        int64_t marketing = 0;
        status = lex_require_fields(line, STEP_REQUIRED, 3, NULL, 0);
        if (status == ST_OK) {
            status = lex_parse_int(lex_get(line, "demand"), 0, 100000, &demand);
        }
        if (status == ST_OK) {
            status = lex_parse_int(lex_get(line, "price"), 0, 10000, &price);
        }
        if (status == ST_OK) {
            status = lex_parse_int(lex_get(line, "marketing"), 0, 1000000, &marketing);
        }
        if (status == ST_OK) {
            status = ops_step(&cli->state, &cli->registry, &cli->engine, demand,
                              price, marketing, &out);
        }
        if (status != ST_OK) {
            emit_error(status);
        } else {
            emit_output(&out);
        }
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        int64_t steps = 0;
        Snapshot restored;
        status = lex_require_fields(line, ROLLBACK_REQUIRED, 1, NULL, 0);
        if (status == ST_OK) {
            status = lex_parse_int(lex_get(line, "steps"), 1, JOURNAL_LIMIT, &steps);
        }
        if (status == ST_OK) {
            status = jrn_rollback(&cli->journal, steps, &restored);
        }
        if (status == ST_OK) {
            dom_restore(&cli->state, &restored);
            printf("OK ROLLBACK steps=%" PRId64 " turn=%" PRId64
                   " capital=%" PRId64 " staff=%d\n",
                   steps, cli->state.turn, cli->state.capital, reg_count(&cli->registry));
        } else {
            emit_error(status);
        }
    } else if (strcmp(line->command, "REPORT") == 0) {
        char role[16] = "";
        const char *role_text;
        const char *sort_text;
        const char *top_text;
        const char *sort_key = "skill";
        int64_t top = 20;
        status = dom_ensure(&cli->state);
        if (status == ST_OK) {
            status = lex_require_fields(line, NULL, 0, REPORT_OPTIONAL, 3);
        }
        role_text = lex_get(line, "role");
        sort_text = lex_get(line, "sort");
        top_text = lex_get(line, "top");
        if (status == ST_OK && role_text != NULL) {
            status = lex_parse_choice(role_text, ROLE_CHOICES, 3, role,
                                      sizeof(role));
        }
        if (status == ST_OK && sort_text != NULL) {
            if (!known_sort_key(sort_text)) {
                status = ST_BAD_ARG;
            } else {
                sort_key = sort_text;
            }
        }
        if (status == ST_OK && top_text != NULL) {
            status = lex_parse_int(top_text, 1, 20, &top);
        }
        if (status == ST_OK) {
            Employee all[STAFF_LIMIT];
            int count = reg_collect(&cli->registry, all);
            int64_t capacity = ops_capacity(all, count);
            status = met_report(&cli->state, &cli->registry, capacity, role,
                                sort_key, top, &out);
        }
        if (status != ST_OK) {
            emit_error(status);
        } else {
            emit_output(&out);
        }
    } else if (strcmp(line->command, "EXIT") == 0 ||
               strcmp(line->command, "QUIT") == 0) {
        if (line->count != 0) {
            emit_error(ST_BAD_ARG);
        } else {
            *stop = true;
        }
    } else {
        emit_error(ST_UNKNOWN);
    }
}

int main(void) {
    static TycoonCLI cli;
    char raw[512];
    reg_init(&cli.registry, &cli.state);
    jrn_init(&cli.journal);
    ops_init(&cli.engine, &cli.journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        StatusCode status = lex_parse(raw, &line);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            emit_error(status);
            continue;
        }
        bool stop = false;
        run_command(&cli, &line, &stop);
        if (stop) {
            break;
        }
    }
    return 0;
}
