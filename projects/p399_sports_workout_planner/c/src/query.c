#include "app.h"

void format_item(const Exercise *record, char *out) {
    snprintf(out, OUT_MAX,
             "ITEM %s %s sets=%d reps=%d load=%d dur=%d sessions=%d score=%d",
             record->id, record->type, record->sets, record->reps,
             record->load, record->duration, record->sessions,
             record_score(record));
}

int render_list(State *state, const QuerySpec *spec, char lines[][OUT_MAX]) {
    int indices[MAX_EXERCISES];
    int sorted_count = sorted_indices(state, indices);
    Exercise *selected[MAX_EXERCISES];
    int selected_count = 0;
    for (int index = 0; index < sorted_count; index += 1) {
        Exercise *record = &state->exercises[indices[index]];
        if (!spec->has_type || strcmp(record->type, spec->type) == 0) {
            selected[selected_count] = record;
            selected_count += 1;
        }
    }
    snprintf(lines[0], OUT_MAX, "LIST %d", selected_count);
    for (int index = 0; index < selected_count; index += 1) {
        format_item(selected[index], lines[index + 1]);
    }
    return selected_count + 1;
}

int render_top(State *state, const char *token, char lines[][OUT_MAX]) {
    int limit = 0;
    if (!in_range(token, 1, 1000, &limit)) {
        copy_text(lines[0], OUT_MAX, "ERR BAD_ARG");
        return 1;
    }
    Exercise *selected[MAX_EXERCISES];
    int selected_count = top_records(state, limit, selected);
    snprintf(lines[0], OUT_MAX, "RANK %d", selected_count);
    for (int index = 0; index < selected_count; index += 1) {
        snprintf(lines[index + 1], OUT_MAX, "R %d %s %d",
                 index + 1, selected[index]->id,
                 record_score(selected[index]));
    }
    return selected_count + 1;
}

int execute_query(State *state, char tokens[][TOKEN_MAX], int count,
                  char lines[][OUT_MAX]) {
    if (!state->ready) {
        copy_text(lines[0], OUT_MAX, "ERR NO_INIT");
        return 1;
    }
    QuerySpec spec;
    parse_query_mode(tokens, count, &spec);
    if (spec.error[0] != '\0') {
        snprintf(lines[0], OUT_MAX, "ERR %s", spec.error);
        return 1;
    }
    if (strcmp(spec.mode, "LIST") == 0) {
        return render_list(state, &spec, lines);
    }
    if (strcmp(spec.mode, "TOP") == 0) {
        return render_top(state, tokens[2], lines);
    }
    if (strcmp(spec.mode, "STATS") == 0) {
        format_stats(state, lines[0]);
        return 1;
    }
    return format_tips(state, lines);
}
