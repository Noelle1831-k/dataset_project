#include "common.h"

static const char *const INSPECT_KEYS[] = {"id"};

void app_inspect(const Registry *reg, char tokens[][MAX_TOKEN], int count, Lines *lines)
{
    char ident[TRACK_ID_MAX] = {0};
    if (count == 1 && strchr(tokens[0], '=') == NULL) {
        snprintf(ident, sizeof(ident), "%s", tokens[0]);
    } else {
        Args args;
        if (lex_pairs(tokens, count, &args) != ST_OK ||
            lex_reject_unknown(&args, INSPECT_KEYS, 1)) {
            lines_add(lines, "ERR SYNTAX");
            return;
        }
        const char *value = lex_find(&args, "id");
        if (value == NULL) {
            lines_add(lines, "ERR ARG");
            return;
        }
        snprintf(ident, sizeof(ident), "%s", value);
    }
    if (!lex_valid_id(ident)) {
        lines_add(lines, "ERR ARG");
        return;
    }
    const Track *track = reg_get(reg, ident);
    if (track == NULL) {
        lines_add(lines, "ERR NOT_FOUND");
        return;
    }
    Profile profile = dom_profile(track);
    lines_add(lines, "TRACK %s key=%c tempo=%" PRId64 " instr=%" PRId64
                     " harm=%" PRId64 " loud=%" PRId64,
              track->id, track->key, track->tempo, track->instr, track->harm, track->loud);
    char rendered[MAX_LINE];
    met_render_profile(&profile, rendered, sizeof(rendered));
    lines_add(lines, "%s", rendered);
    lines_add(lines, "OK INSPECT %s", track->id);
}

void app_dispatch(Engine *engine, const Registry *reg, const char *verb,
                  char tokens[][MAX_TOKEN], int count, Lines *lines)
{
    if (strcmp(verb, "FILTER") == 0) {
        srch_filter(reg, tokens, count, lines);
    } else if (strcmp(verb, "LEADERBOARD") == 0) {
        srch_leaderboard(reg, tokens, count, lines);
    } else if (strcmp(verb, "REPORT") == 0) {
        met_report(reg, tokens, count, lines);
    } else if (strcmp(verb, "INSPECT") == 0) {
        app_inspect(reg, tokens, count, lines);
    } else {
        ops_run(engine, verb, tokens, count, lines);
    }
}

static void app_upper(char *text)
{
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

int main(void)
{
    Registry registry;
    JournalLog journal;
    Engine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    char raw[1024];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = lex_split(raw, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        app_upper(tokens[0]);
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            printf("BYE\n");
            return 0;
        }
        Lines lines;
        lines_init(&lines);
        app_dispatch(&engine, &registry, tokens[0], &tokens[1], count - 1, &lines);
        for (int i = 0; i < lines.count; i += 1) {
            printf("%s\n", lines.items[i]);
        }
    }
    return 0;
}
