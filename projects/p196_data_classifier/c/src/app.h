#ifndef P196_APP_H
#define P196_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 32
#define MAX_FEATURES 8
#define MAX_CLASSES 8
#define MAX_DATASETS 64
#define MAX_SAMPLES 256
#define MAX_HISTORY 4096
#define MAX_TOKENS 16

typedef struct {
    char id[MAX_ID_LEN + 1];
    int label;
    int features[MAX_FEATURES];
    int used;
} Sample;

typedef struct {
    char id[MAX_ID_LEN + 1];
    int feature_count;
    int class_count;
    int model_k;
    Sample samples[MAX_SAMPLES];
    int sample_count;
} Dataset;

enum HistoryAction {
    ACT_CREATE = 1,
    ACT_SET = 2,
    ACT_DEL = 3,
    ACT_TRAIN = 4
};

typedef struct {
    int action;
    char dataset_id[MAX_ID_LEN + 1];
    char sample_id[MAX_ID_LEN + 1];
    int has_old;
    Sample old_sample;
    int old_k;
} HistoryEntry;

typedef struct {
    Dataset datasets[MAX_DATASETS];
    int dataset_count;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} State;

typedef struct {
    char *items[MAX_TOKENS];
    int count;
} Tokens;

typedef struct {
    const Sample *items[MAX_SAMPLES];
    int count;
} SampleList;

typedef struct {
    long long distance;
    char sample_id[MAX_ID_LEN + 1];
    int label;
} Neighbor;

typedef struct {
    Neighbor items[MAX_SAMPLES];
    int count;
} NeighborList;

typedef struct {
    int valid;
    int label;
    long long confidence;
    long long mean_distance;
} VoteResult;

typedef struct {
    int label;
    int support;
    int correct;
    int precision;
    long long mean_distance;
} ClassMetric;

typedef struct {
    ClassMetric items[MAX_CLASSES];
    int count;
} MetricList;

bool valid_id(const char *text);
bool parse_integer(const char *text, long long *value);
bool parse_feature(const char *text, int *value);
int equals_ci(const char *left, const char *right);
void split_tokens(char *line, Tokens *tokens);

void store_init(State *state);
Dataset *store_find_dataset(State *state, const char *dataset_id);
Sample *store_find_sample(Dataset *dataset, const char *sample_id);
bool store_add_dataset(State *state, Dataset *dataset);
bool store_remove_dataset(State *state, const char *dataset_id);
void store_sample_init(Sample *sample, const char *sample_id, int label,
                       const int *features, int feature_count);
bool store_set_sample(Dataset *dataset, const Sample *sample);
bool store_remove_sample(Dataset *dataset, const char *sample_id);
void store_sample_list(const Dataset *dataset, SampleList *out);
int store_used_classes(const Dataset *dataset, int *classes);

bool history_can_record(const State *state);
void history_record_create(State *state, const char *dataset_id);
void history_record_set(State *state, const char *dataset_id, const char *sample_id,
                        const Sample *old_sample);
void history_record_del(State *state, const char *dataset_id, const Sample *old_sample);
void history_record_train(State *state, const char *dataset_id, int old_k);

long long query_squared_distance(const int *left, const int *right, int count);
void query_build_neighbors(const Dataset *dataset, const int *features,
                           const char *exclude_id, NeighborList *out);
void query_select(const Dataset *dataset, const int *features, const char *exclude_id,
                  NeighborList *out);
VoteResult query_vote(const NeighborList *selected);
bool query_predict(const Dataset *dataset, const int *features, VoteResult *result);

void rank_nearest(NeighborList *neighbors, int limit);
void rank_metrics(MetricList *metrics);
const char *history_action_name(int action);

void mutation_create(State *state, const Tokens *tokens);
void mutation_set(State *state, const Tokens *tokens, Dataset *dataset);
void mutation_delete(State *state, const Tokens *tokens, Dataset *dataset);
void mutation_train(State *state, const Tokens *tokens, Dataset *dataset);
void command_undo(State *state);
void analytics_evaluate(const Dataset *dataset);
void dispatch(State *state, const Tokens *tokens);

#endif
