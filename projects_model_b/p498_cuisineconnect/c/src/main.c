#include "common.h"

static void emit_error(char err[ERR_CAP]) { printf("ERR %s\n", err); }

static int dispatch(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]) {
    if (strcmp(command->name, "REGISTER") == 0) return ops_register(registry, journal, command, out, err);
    if (strcmp(command->name, "ORDER") == 0) return ops_order(registry, journal, command, out, err);
    if (strcmp(command->name, "MODIFY") == 0) return ops_modify(registry, journal, command, out, err);
    if (strcmp(command->name, "CANCEL") == 0) return ops_cancel(registry, journal, command, out, err);
    if (strcmp(command->name, "ROLLBACK") == 0) return ops_rollback(registry, journal, command, out, err);
    static const char *const union_allowed[] = {"type", "id", "rest", "tag", "maxprice", "minprep", "sort",
                                                  "order", "top", "status", "mode", NULL};
    if (!lex_reject(command, union_allowed, err)) return 0;
    if (strcmp(command->name, "FILTER") == 0) {
        char kind[MODE_CAP]; Dish dishes[MAX_RESULTS]; OrderHit hits[MAX_RESULTS]; int count = 0;
        if (!lex_choice(command, "type", (const char *const[]){"dish", "order"}, 2, "dish", kind, err)) return 0;
        if (strcmp(kind, "dish") == 0) {
            if (!srch_dishes(registry, command, dishes, &count, err)) return 0;
            for (int index = 0; index < count; ++index) { char line[LINE_CAP]; met_render_dish(&dishes[index], line); strcpy(out->lines[out->count++], line); }
        } else {
            if (!srch_orders(registry, command, hits, &count, err)) return 0;
            for (int index = 0; index < count; ++index) {
                char line[LINE_CAP]; Dish *dish = NULL;
                for (int scan = 0; scan < registry->dish_count; ++scan) if (strcmp(registry->dishes[scan].did, hits[index].order.did) == 0) dish = &registry->dishes[scan];
                if (dish != NULL) { met_render_order(&hits[index], dish, line); strcpy(out->lines[out->count++], line); }
            }
        }
        snprintf(out->lines[out->count++], LINE_CAP, "END count=%d", count);
        return 1;
    }
    if (strcmp(command->name, "REPORT") == 0) {
        static const char *const report_allowed[] = {"top", NULL}; int64_t top = 3;
        if (!lex_reject(command, report_allowed, err)) return 0;
        if (!lex_int(command, "top", 1, 5, 0, 3, &top, err)) return 0;
        return met_report(registry, top, out);
    }
    strcpy(err, "UNKNOWN_CMD");
    return 0;
}

int main(void) {
    Registry *registry = malloc(sizeof(Registry));
    Journal *journal = malloc(sizeof(Journal));
    if (registry == NULL || journal == NULL) { printf("ERR INTERNAL\n"); free(registry); free(journal); return 0; }
    reg_init(registry); jrn_init(journal);
    char line[512];
    while (fgets(line, sizeof line, stdin) != NULL) {
        Command command; char err[ERR_CAP] = ""; int parsed = lex_tokenize(line, &command, err);
        if (parsed == 0) continue;
        if (parsed < 0) { emit_error(err); continue; }
        if (strcmp(command.name, "EXIT") == 0 || strcmp(command.name, "QUIT") == 0) break;
        Lines out; out.count = 0;
        if (!dispatch(registry, journal, &command, &out, err)) { emit_error(err); continue; }
        for (int index = 0; index < out.count; ++index) printf("%s\n", out.lines[index]);
    }
    free(registry); free(journal);
    return 0;
}
