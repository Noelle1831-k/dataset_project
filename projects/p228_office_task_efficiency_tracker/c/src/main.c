#include "app.h"

static void trim_line(char *line)
{
    int len = 0;
    while (line[len] != '\0') {
        len += 1;
    }
    int start = 0;
    while (start < len) {
        char ch = line[start];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        start += 1;
    }
    int end = len;
    while (end > start) {
        char ch = line[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        end -= 1;
    }
    int i = 0;
    while (start < end) {
        line[i] = line[start];
        i += 1;
        start += 1;
    }
    line[i] = '\0';
}

static void upper_verb(const char *token, char *out, size_t size)
{
    size_t i = 0;
    while (token[i] != '\0' && i + 1 < size) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = (char)(ch - 32);
        } else {
            out[i] = ch;
        }
        i += 1;
    }
    out[i] = '\0';
}

static bool is_mutating(const char *verb)
{
    return strcmp(verb, "ADD") == 0 || strcmp(verb, "LOG") == 0 ||
           strcmp(verb, "DONE") == 0 || strcmp(verb, "DEL") == 0;
}

void dispatch(Store *store, History *history, const char *verb,
              char args[MAX_TOKENS][MAX_TOKEN + 1], int argc, Outcome *out)
{
    if (is_mutating(verb)) {
        history_record(history, store);
        apply_mutation(store, verb, args, argc, out);
        if (!out->ok && !out->keep_frame) {
            history_discard(history);
        }
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (argc != 0) {
            outcome_err(out, "ARG");
            return;
        }
        int remaining = history_undo(history, store);
        if (remaining < 0) {
            outcome_err(out, "EMPTY");
            return;
        }
        char line[MAX_LINE_LEN];
        snprintf(line, sizeof(line), "OK UNDO %d", remaining);
        outcome_ok(out, line);
        return;
    }
    if (strcmp(verb, "LIST") == 0) {
        run_list(store, args, argc, out);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        run_rank(store, args, argc, out);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        run_stats(store, args, argc, out);
        return;
    }
    if (strcmp(verb, "PLAN") == 0) {
        run_plan(store, args, argc, out);
        return;
    }
    outcome_err(out, "CMD");
}

void execute(Store *store, History *history, const char *line, Outcome *out)
{
    char tokens[MAX_TOKENS][MAX_TOKEN + 1];
    int count = tokenize_line(line, tokens);
    if (count == 0) {
        outcome_init(out);
        out->ok = true;
        return;
    }
    char verb[MAX_TOKEN + 1];
    upper_verb(tokens[0], verb, sizeof(verb));
    char args[MAX_TOKENS][MAX_TOKEN + 1];
    int argc = count - 1;
    int i = 0;
    while (i < argc) {
        strncpy(args[i], tokens[i + 1], MAX_TOKEN + 1);
        args[i][MAX_TOKEN] = '\0';
        i += 1;
    }
    dispatch(store, history, verb, args, argc, out);
}

int main(void)
{
    Store store;
    store_init(&store);
    History *history = (History *)malloc(sizeof(History));
    if (history == NULL) {
        return 1;
    }
    history_init(history);
    static Outcome out;
    char buffer[2048];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        outcome_init(&out);
        trim_line(buffer);
        if (buffer[0] == '\0') {
            continue;
        }
        char tokens[MAX_TOKENS][MAX_TOKEN + 1];
        int count = tokenize_line(buffer, tokens);
        if (count == 0) {
            continue;
        }
        char verb[MAX_TOKEN + 1];
        upper_verb(tokens[0], verb, sizeof(verb));
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        execute(&store, history, buffer, &out);
        if (!out.ok) {
            printf("ERR %s\n", out.code);
            continue;
        }
        int i = 0;
        while (i < out.nlines) {
            printf("%s\n", out.lines[i]);
            i += 1;
        }
    }
    free(history);
    return 0;
}
