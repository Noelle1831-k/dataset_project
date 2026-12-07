#include "common.h"

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

bool reg_reset(Registry *registry, const DomConfig *config)
{
    int64_t *scores;

    free(registry->rolls);
    registry->rolls = NULL;
    registry->count = 0;
    registry->capacity = 0;
    scores = malloc((size_t)config->players * sizeof(int64_t));
    if (scores == NULL) {
        registry->ready = false;
        return false;
    }
    for (int i = 0; i < (int)config->players; i++) {
        scores[i] = 0;
    }
    free(registry->scores);
    registry->scores = scores;
    registry->score_count = (size_t)config->players;
    registry->config = *config;
    registry->seed = config->seed;
    registry->ready = true;
    return true;
}

bool reg_add_roll(Registry *registry, const DomRoll *record)
{
    if (registry->count == registry->capacity) {
        size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        DomRoll *grown = realloc(registry->rolls, next * sizeof(DomRoll));
        if (grown == NULL) {
            return false;
        }
        registry->rolls = grown;
        registry->capacity = next;
    }
    registry->rolls[registry->count++] = *record;
    registry->seed = record->seed_after;
    registry->scores[(size_t)record->player - 1] += record->total;
    return true;
}

bool reg_undo_roll(Registry *registry, DomRoll *record)
{
    if (registry->count == 0) {
        return false;
    }
    *record = registry->rolls[--registry->count];
    registry->seed = record->seed_before;
    registry->scores[(size_t)record->player - 1] -= record->total;
    return true;
}

size_t reg_count(const Registry *registry)
{
    return registry->count;
}

int reg_next_player(const Registry *registry)
{
    return (int)(registry->count % (size_t)registry->config.players) + 1;
}

int64_t reg_next_round(const Registry *registry)
{
    return (int64_t)(registry->count / (size_t)registry->config.players) + 1;
}

void reg_score_text(const Registry *registry, char text[LEX_VALUE_CAP])
{
    size_t used = 0;
    text[0] = '\0';
    for (size_t i = 0; i < registry->score_count; i++) {
        int written = snprintf(text + used, LEX_VALUE_CAP - used, "%s%" PRId64,
                               i == 0 ? "" : ",", registry->scores[i]);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
}

void reg_dispose(Registry *registry)
{
    free(registry->rolls);
    free(registry->scores);
    registry->rolls = NULL;
    registry->scores = NULL;
}
