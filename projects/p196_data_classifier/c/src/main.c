#include "app.h"

static bool lookup_dataset(State *state, const Tokens *tokens, Dataset **dataset,
                           const char **error) {
    if (tokens->count < 2) {
        *error = "ARGS";
        return false;
    }
    const char *dataset_id = tokens->items[1];
    if (!valid_id(dataset_id)) {
        *error = "ID";
        return false;
    }
    *dataset = store_find_dataset(state, dataset_id);
    if (*dataset == NULL) {
        *error = "NOENT";
        return false;
    }
    return true;
}

static bool parse_features(const Tokens *tokens, int start, int *features, int count) {
    for (int i = 0; i < count; i += 1) {
        if (!parse_feature(tokens->items[start + i], &features[i])) {
            return false;
        }
    }
    return true;
}

void dispatch(State *state, const Tokens *tokens) {
    if (equals_ci(tokens->items[0], "CREATE")) {
        mutation_create(state, tokens);
        return;
    }
    if (equals_ci(tokens->items[0], "SET") || equals_ci(tokens->items[0], "DEL") ||
        equals_ci(tokens->items[0], "TRAIN") || equals_ci(tokens->items[0], "PREDICT") ||
        equals_ci(tokens->items[0], "EVAL")) {
        Dataset *dataset = NULL;
        const char *error = NULL;
        if (!lookup_dataset(state, tokens, &dataset, &error)) {
            printf("ERR %s\n", error);
            return;
        }
        if (equals_ci(tokens->items[0], "SET")) {
            mutation_set(state, tokens, dataset);
        } else if (equals_ci(tokens->items[0], "DEL")) {
            mutation_delete(state, tokens, dataset);
        } else if (equals_ci(tokens->items[0], "TRAIN")) {
            mutation_train(state, tokens, dataset);
        } else if (equals_ci(tokens->items[0], "PREDICT")) {
            if (tokens->count != 2 + dataset->feature_count) {
                printf("ERR ARGS\n");
                return;
            }
            int features[MAX_FEATURES];
            if (!parse_features(tokens, 2, features, dataset->feature_count)) {
                printf("ERR NUM\n");
                return;
            }
            if (dataset->model_k <= 0) {
                printf("ERR MODEL\n");
                return;
            }
            VoteResult result;
            if (!query_predict(dataset, features, &result)) {
                printf("ERR MODEL\n");
                return;
            }
            printf("OK PREDICT %s %d %lld %lld\n", dataset->id, result.label,
                   result.confidence, result.mean_distance);
        } else {
            if (tokens->count != 2) {
                printf("ERR ARGS\n");
                return;
            }
            if (dataset->model_k <= 0 || dataset->sample_count < 2) {
                printf("ERR MODEL\n");
                return;
            }
            analytics_evaluate(dataset);
        }
        return;
    }
    if (equals_ci(tokens->items[0], "UNDO")) {
        if (tokens->count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        command_undo(state);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    State state;
    store_init(&state);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        split_tokens(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (equals_ci(tokens.items[0], "QUIT")) {
            return 0;
        }
        dispatch(&state, &tokens);
    }
    return 0;
}
