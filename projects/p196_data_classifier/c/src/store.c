#include "app.h"

void store_init(State *state) {
    memset(state, 0, sizeof(State));
}

Dataset *store_find_dataset(State *state, const char *dataset_id) {
    for (int i = 0; i < state->dataset_count; i += 1) {
        if (strcmp(state->datasets[i].id, dataset_id) == 0) {
            return &state->datasets[i];
        }
    }
    return NULL;
}

Sample *store_find_sample(Dataset *dataset, const char *sample_id) {
    for (int i = 0; i < MAX_SAMPLES; i += 1) {
        if (dataset->samples[i].used &&
            strcmp(dataset->samples[i].id, sample_id) == 0) {
            return &dataset->samples[i];
        }
    }
    return NULL;
}

bool store_add_dataset(State *state, Dataset *dataset) {
    if (state->dataset_count >= MAX_DATASETS) {
        return false;
    }
    state->datasets[state->dataset_count] = *dataset;
    state->dataset_count += 1;
    return true;
}

bool store_remove_dataset(State *state, const char *dataset_id) {
    for (int i = 0; i < state->dataset_count; i += 1) {
        if (strcmp(state->datasets[i].id, dataset_id) == 0) {
            for (int j = i; j + 1 < state->dataset_count; j += 1) {
                state->datasets[j] = state->datasets[j + 1];
            }
            state->dataset_count -= 1;
            return true;
        }
    }
    return false;
}

void store_sample_init(Sample *sample, const char *sample_id, int label,
                       const int *features, int feature_count) {
    memset(sample, 0, sizeof(Sample));
    size_t length = strlen(sample_id);
    memcpy(sample->id, sample_id, length + 1);
    sample->label = label;
    for (int i = 0; i < feature_count; i += 1) {
        sample->features[i] = features[i];
    }
    sample->used = 1;
}

bool store_set_sample(Dataset *dataset, const Sample *sample) {
    Sample *existing = store_find_sample(dataset, sample->id);
    if (existing != NULL) {
        *existing = *sample;
        return true;
    }
    if (dataset->sample_count >= MAX_SAMPLES) {
        return false;
    }
    for (int i = 0; i < MAX_SAMPLES; i += 1) {
        if (!dataset->samples[i].used) {
            dataset->samples[i] = *sample;
            dataset->sample_count += 1;
            return true;
        }
    }
    return false;
}

bool store_remove_sample(Dataset *dataset, const char *sample_id) {
    Sample *sample = store_find_sample(dataset, sample_id);
    if (sample == NULL) {
        return false;
    }
    sample->used = 0;
    dataset->sample_count -= 1;
    return true;
}

void store_sample_list(const Dataset *dataset, SampleList *out) {
    out->count = 0;
    for (int i = 0; i < MAX_SAMPLES; i += 1) {
        if (dataset->samples[i].used) {
            out->items[out->count] = &dataset->samples[i];
            out->count += 1;
        }
    }
    for (int i = 1; i < out->count; i += 1) {
        const Sample *key = out->items[i];
        int j = i - 1;
        while (j >= 0 && strcmp(out->items[j]->id, key->id) > 0) {
            out->items[j + 1] = out->items[j];
            j -= 1;
        }
        out->items[j + 1] = key;
    }
}

int store_used_classes(const Dataset *dataset, int *classes) {
    int count = 0;
    for (int i = 0; i < MAX_SAMPLES; i += 1) {
        if (!dataset->samples[i].used) {
            continue;
        }
        int label = dataset->samples[i].label;
        bool seen = false;
        for (int j = 0; j < count; j += 1) {
            if (classes[j] == label) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            classes[count] = label;
            count += 1;
        }
    }
    for (int i = 1; i < count; i += 1) {
        int key = classes[i];
        int j = i - 1;
        while (j >= 0 && classes[j] > key) {
            classes[j + 1] = classes[j];
            j -= 1;
        }
        classes[j + 1] = key;
    }
    return count;
}
