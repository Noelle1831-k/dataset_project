#include "app.h"

void cmd_list(Store *st, char **args, int argc, Out *out) {
    if (argc != 2) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int min_score = 0;
    if (!is_ident(args[0], MAX_ID_LEN) || !parse_int(args[1], 0, 1000, &min_score)) {
        out_add(out, "ERR ARG");
        return;
    }
    Notebook *notebook = store_get_notebook(st, args[0]);
    if (notebook == NULL) {
        out_add(out, "ERR NOENT");
        return;
    }
    Note *live[MAX_NOTES];
    Note *matches[MAX_NOTES];
    int count = store_alive_notes(st, live, MAX_NOTES);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(live[i]->nb_id, args[0]) == 0 && live[i]->score >= min_score) {
            matches[found] = live[i];
            found += 1;
        }
    }
    sort_notes(matches, found);
    out_add(out, "LIST %d", found);
    for (int i = 0; i < found; i++) {
        out_add(out, "%s %d %d %s %d", matches[i]->id, matches[i]->score,
                matches[i]->body_len, matches[i]->title, matches[i]->tag_count);
    }
}
