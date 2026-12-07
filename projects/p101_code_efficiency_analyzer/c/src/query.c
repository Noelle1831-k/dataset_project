#include "app.h"

void format_row(const Record *record, char *buffer, size_t size)
{
    snprintf(buffer, size, "ROW %s %s %lld %lld %lld %lld %s %s",
             record->rid, record->name, (long long)record->n,
             (long long)record->ops, (long long)record->space,
             (long long)score_of(record), grade_of(record), band_of(record));
}

void cmd_query(Store *store, const Tokens *tokens)
{
    if (tokens->count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *field = tokens->tokens[1];
    if (strcmp(field, "score") != 0 && field_of(field) == NULL) {
        printf("ERR ARG\n");
        return;
    }
    int64_t low = 0;
    int64_t high = 0;
    if (!parse_int(tokens->tokens[2], &low) || !parse_int(tokens->tokens[3], &high)) {
        printf("ERR ARG\n");
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    int indices[MAX_RECORDS];
    int total = store_ordered_indices(store, indices);
    int matched = 0;
    int index = 0;
    while (index < total) {
        const Record *record = &store->items[indices[index]];
        int64_t value = metric_value(record, field);
        if (value >= low && value <= high) {
            matched += 1;
        }
        index += 1;
    }
    printf("COUNT %d\n", matched);
    char buffer[320];
    index = 0;
    while (index < total) {
        const Record *record = &store->items[indices[index]];
        int64_t value = metric_value(record, field);
        if (value >= low && value <= high) {
            format_row(record, buffer, sizeof(buffer));
            printf("%s\n", buffer);
        }
        index += 1;
    }
}
