#include "app.h"

static int revealed_count(const State *state, int site_index) {
    int total = 0;
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (strcmp(TREASURES[index].site, SITES[site_index].id) == 0 &&
            state->revealed[index]) {
            total += 1;
        }
    }
    return total;
}

static void print_site(const State *state, int index) {
    const Site *site = &SITES[index];
    printf("SITE %s depth=%d hazard=%d state=%s revealed=%d available=%d visits=%d\n",
           site->id, site->depth, site->hazard, site_state_name(state, index),
           revealed_count(state, index), available_count(state, index),
           state->visits[index]);
}

static void status_view(const State *state) {
    const char *site_id = state->current < 0 ? "NONE" : SITES[state->current].id;
    printf("STATUS site=%s oxygen=%d capacity=%d used=%d score=%d actions=%d undos=%d dives=%d scans=%d\n",
           site_id, state->oxygen, state->capacity, used_weight(state),
           state->score, state->ops, state->undos, state->dives, state->scans);
}

static void inventory_view(const State *state) {
    int count = 0;
    int value_sum = 0;
    int weight_sum = 0;
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (state->collected[index]) {
            count += 1;
            value_sum += TREASURES[index].value;
            weight_sum += TREASURES[index].weight;
        }
    }
    printf("INVENTORY count=%d value=%d weight=%d\n", count, value_sum, weight_sum);
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (state->collected[index]) {
            const Treasure *item = &TREASURES[index];
            printf("ITEM %s value=%d weight=%d\n", item->id, item->value, item->weight);
        }
    }
}

void query_command(State *state, char tokens[][MAX_TOKEN_LEN], int count) {
    if (count < 2) {
        printf("ERR ARG\n");
        return;
    }
    const char *kind = tokens[1];
    if (strcmp(kind, "STATUS") == 0 && count == 2) {
        status_view(state);
        return;
    }
    if (strcmp(kind, "SITES") == 0 && count == 2) {
        printf("SITES count=%d\n", MAX_SITES);
        for (int index = 0; index < MAX_SITES; index += 1) {
            print_site(state, index);
        }
        return;
    }
    if (strcmp(kind, "SITE") == 0 && count == 3) {
        int index = find_site(tokens[2]);
        if (index < 0) {
            printf("ERR SITE\n");
            return;
        }
        print_site(state, index);
        return;
    }
    if (strcmp(kind, "TREASURE") == 0 && count == 3) {
        int index = find_treasure(tokens[2]);
        if (index < 0) {
            printf("ERR ID\n");
            return;
        }
        const Treasure *item = &TREASURES[index];
        printf("TREASURE %s site=%s value=%d weight=%d status=%s\n",
               item->id, item->site, item->value, item->weight,
               treasure_state_name(state, index));
        return;
    }
    if (strcmp(kind, "INVENTORY") == 0 && count == 2) {
        inventory_view(state);
        return;
    }
    printf("ERR ARG\n");
}
