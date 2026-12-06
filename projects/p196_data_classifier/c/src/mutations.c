#include "app.h"

static bool bounded_int(const char *text, int low, int high, int *out) {
    long long value = 0;
    if (!parse_integer(text, &value)) {
        return false;
    }
    if (value < (long long)low || value > (long long)high) {
        return false;
    }
    *out = (int)value;
    return true;
}

void mutation_create(State *state, const Tokens *tokens) {
    if (tokens->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    const char *dataset_id = tokens->items[1];
    if (!valid_id(dataset_id)) {
        printf("ERR ID\n");
        return;
    }
    int feature_count = 0;
    int class_count = 0;
    if (!bounded_int(tokens->items[2], 1, 8, &feature_count) ||
        !bounded_int(tokens->items[3], 2, 8, &class_count)) {
        printf("ERR NUM\n");
        return;
    }
    if (store_find_dataset(state, dataset_id) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (state->dataset_count >= MAX_DATASETS) {
        printf("ERR CAP\n");
        return;
    }
    Dataset dataset;
    memset(&dataset, 0, sizeof(Dataset));
    size_t length = strlen(dataset_id);
    memcpy(dataset.id, dataset_id, length + 1);
    dataset.feature_count = feature_count;
    dataset.class_count = class_count;
    if (!store_add_dataset(state, &dataset)) {
        printf("ERR CAP\n");
        return;
    }
    history_record_create(state, dataset_id);
    printf("OK CREATE %s %d %d\n", dataset_id, feature_count, class_count);
}

void mutation_set(State *state, const Tokens *tokens, Dataset *dataset) {
    if (tokens->count < 4) {
        printf("ERR ARGS\n");
        return;
    }
    const char *sample_id = tokens->items[2];
    if (!valid_id(sample_id)) {
        printf("ERR ID\n");
        return;
    }
    if (tokens->count != 4 + dataset->feature_count) {
        printf("ERR ARGS\n");
        return;
    }
    int label = 0;
    if (!bounded_int(tokens->items[3], 0, dataset->class_count - 1, &label)) {
        printf("ERR NUM\n");
        return;
    }
    int features[MAX_FEATURES];
    for (int i = 4; i < tokens->count; i += 1) {
        if (!parse_feature(tokens->items[i], &features[i - 4])) {
            printf("ERR NUM\n");
            return;
        }
    }
    if (!history_can_record(state)) {
        printf("ERR HIST\n");
        return;
    }
    Sample *old = store_find_sample(dataset, sample_id);
    if (old == NULL && dataset->sample_count >= MAX_SAMPLES) {
        printf("ERR CAP\n");
        return;
    }
    Sample saved;
    bool replacing = old != NULL;
    if (replacing) {
        saved = *old;
    }
    history_record_set(state, dataset->id, sample_id, replacing ? &saved : NULL);
    Sample sample;
    store_sample_init(&sample, sample_id, label, features, dataset->feature_count);
    store_set_sample(dataset, &sample);
    printf("OK %s %s %s\n", replacing ? "UPDATE" : "ADD", dataset->id, sample_id);
}

void mutation_delete(State *state, const Tokens *tokens, Dataset *dataset) {
    if (tokens->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    const char *sample_id = tokens->items[2];
    if (!valid_id(sample_id)) {
        printf("ERR ID\n");
        return;
    }
    Sample *old = store_find_sample(dataset, sample_id);
    if (old == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (!history_can_record(state)) {
        printf("ERR HIST\n");
        return;
    }
    history_record_del(state, dataset->id, old);
    store_remove_sample(dataset, sample_id);
    printf("OK DEL %s %s\n", dataset->id, sample_id);
}

void mutation_train(State *state, const Tokens *tokens, Dataset *dataset) {
    if (tokens->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    long long k = 0;
    if (!parse_integer(tokens->items[2], &k)) {
        printf("ERR NUM\n");
        return;
    }
    if (k < 1 || k > 20) {
        printf("ERR RANGE\n");
        return;
    }
    SampleList rows;
    store_sample_list(dataset, &rows);
    int classes[MAX_CLASSES];
    int used = store_used_classes(dataset, classes);
    if (rows.count < 2 || used < 2) {
        printf("ERR MODEL\n");
        return;
    }
    if (k > (long long)rows.count) {
        printf("ERR RANGE\n");
        return;
    }
    if (!history_can_record(state)) {
        printf("ERR HIST\n");
        return;
    }
    history_record_train(state, dataset->id, dataset->model_k);
    dataset->model_k = (int)k;
    printf("OK TRAIN %s %lld %d\n", dataset->id, k, rows.count);
}
