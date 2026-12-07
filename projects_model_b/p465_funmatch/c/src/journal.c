#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; index += 1) {
        free(journal->entries[index].snapshot);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_record(Journal *journal, const Registry *registry, const char *operation) {
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity == 0 ? 16 : journal->capacity * 2;
        JournalEntry *grown = (JournalEntry *)realloc(
            journal->entries, next * sizeof(JournalEntry));
        if (grown == NULL) {
            return false;
        }
        journal->entries = grown;
        journal->capacity = next;
    }
    Registry *snapshot = (Registry *)malloc(sizeof(Registry));
    if (snapshot == NULL) {
        return false;
    }
    *snapshot = *registry;
    snprintf(journal->entries[journal->count].operation,
             sizeof(journal->entries[journal->count].operation),
             "%s", operation);
    journal->entries[journal->count].snapshot = snapshot;
    journal->count += 1;
    return true;
}

size_t jrn_size(const Journal *journal) {
    return journal->count;
}

int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                     StatusCode *status) {
    if (journal->count == 0) {
        *status = ST_EMPTY;
        return -1;
    }
    if (steps < 1 || steps > (int64_t)journal->count) {
        *status = steps < 1 ? ST_BAD_ARG : ST_RANGE;
        return -1;
    }
    const size_t target = journal->count - (size_t)steps;
    *registry = *journal->entries[target].snapshot;
    for (size_t index = target; index < journal->count; index += 1) {
        free(journal->entries[index].snapshot);
        journal->entries[index].snapshot = NULL;
    }
    journal->count = target;
    *status = ST_OK;
    return steps;
}

void jrn_handle(Journal *journal, Registry *registry, ParsedLine *line,
                Result *result) {
    const char *allowed[] = {"steps"};
    if (lex_allow_only(line, allowed, 1) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    Field *field = lex_field(line, "steps");
    if (field == NULL) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    int64_t steps = 0;
    if (lex_parse_uint(field->value, &steps) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    if (steps < 1) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    StatusCode status = ST_OK;
    const int64_t reverted = jrn_rollback(journal, registry, steps, &status);
    if (reverted < 0) {
        result_error(result, status);
        return;
    }
    snprintf(result->text, sizeof(result->text),
             "OK ROLLBACK steps=%" PRId64 " reverted=%" PRId64 " players=%d",
             steps, reverted, reg_count(registry));
    result->ok = true;
}
