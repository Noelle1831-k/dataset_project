#include "app.h"

void rec_init(Recorder *rec) {
    rec->items = NULL;
    rec->count = 0;
    rec->capacity = 0;
}

static void release_action(Action *action) {
    if (action->kind == ACT_STEP) {
        free(action->queues);
        free(action->flows);
        free(action->moveds);
        action->queues = NULL;
        action->flows = NULL;
        action->moveds = NULL;
    }
}

void rec_free(Recorder *rec) {
    int index = 0;
    while (index < rec->count) {
        release_action(&rec->items[index]);
        index += 1;
    }
    free(rec->items);
    rec->items = NULL;
    rec->count = 0;
    rec->capacity = 0;
}

static Action *rec_push(Recorder *rec) {
    if (rec->count >= rec->capacity) {
        int next = rec->capacity == 0 ? 8 : rec->capacity * 2;
        Action *grown = (Action *)realloc(rec->items, sizeof(Action) * (size_t)next);
        if (grown == NULL) {
            return NULL;
        }
        rec->items = grown;
        rec->capacity = next;
    }
    Action *slot = &rec->items[rec->count];
    memset(slot, 0, sizeof(Action));
    rec->count += 1;
    return slot;
}

void record_add(Recorder *rec, const char *id, ll cost) {
    Action *slot = rec_push(rec);
    if (slot == NULL) {
        return;
    }
    slot->kind = ACT_ADD;
    strcpy(slot->id, id);
    slot->cost = cost;
}

void record_drop(Recorder *rec, const Road *road, int index, ll refund) {
    Action *slot = rec_push(rec);
    if (slot == NULL) {
        return;
    }
    slot->kind = ACT_DROP;
    slot->road = *road;
    slot->index = index;
    slot->refund = refund;
}

void record_signal(Recorder *rec, const char *node, const Signal *prev) {
    Action *slot = rec_push(rec);
    if (slot == NULL) {
        return;
    }
    slot->kind = ACT_SIGNAL;
    strcpy(slot->node, node);
    if (prev == NULL) {
        slot->had_prev = false;
    } else {
        slot->had_prev = true;
        slot->prev = *prev;
    }
}

void record_step(Recorder *rec, const City *city) {
    Action *slot = rec_push(rec);
    if (slot == NULL) {
        return;
    }
    slot->kind = ACT_STEP;
    slot->tick = city->tick;
    slot->arrived = city->arrived;
    slot->moved = city->moved;
    slot->delay = city->delay;
    slot->peak = city->peak;
    slot->nsnap = city->nroads;
    if (city->nroads > 0) {
        size_t bytes = sizeof(ll) * (size_t)city->nroads;
        slot->queues = (ll *)malloc(bytes);
        slot->flows = (ll *)malloc(bytes);
        slot->moveds = (ll *)malloc(bytes);
        int index = 0;
        while (index < city->nroads) {
            slot->queues[index] = city->roads[index].queue;
            slot->flows[index] = city->roads[index].flow;
            slot->moveds[index] = city->roads[index].moved;
            index += 1;
        }
    }
}

int undo(City *city, Recorder *rec) {
    if (rec->count == 0) {
        return -1;
    }
    Action *action = &rec->items[rec->count - 1];
    rec->count -= 1;
    int kind = (int)action->kind;
    if (action->kind == ACT_ADD) {
        int index = road_index(city, action->id);
        if (index >= 0) {
            int move = index;
            while (move + 1 < city->nroads) {
                city->roads[move] = city->roads[move + 1];
                move += 1;
            }
            city->nroads -= 1;
        }
        city->budget += action->cost;
    } else if (action->kind == ACT_DROP) {
        int slot = city->nroads;
        while (slot > action->index) {
            city->roads[slot] = city->roads[slot - 1];
            slot -= 1;
        }
        city->roads[action->index] = action->road;
        city->nroads += 1;
        city->budget -= action->refund;
    } else if (action->kind == ACT_SIGNAL) {
        Signal *entry = find_signal(city, action->node);
        if (!action->had_prev) {
            if (entry != NULL) {
                int slot = (int)(entry - city->signals);
                int move = slot;
                while (move + 1 < city->nsignals) {
                    city->signals[move] = city->signals[move + 1];
                    move += 1;
                }
                city->nsignals -= 1;
            }
        } else if (entry != NULL) {
            entry->green = action->prev.green;
            entry->cycle = action->prev.cycle;
        } else if (city->nsignals < MAX_SIGNALS) {
            city->signals[city->nsignals] = action->prev;
            city->nsignals += 1;
        }
    } else {
        city->tick = action->tick;
        city->arrived = action->arrived;
        city->moved = action->moved;
        city->delay = action->delay;
        city->peak = action->peak;
        int index = 0;
        while (index < city->nroads && index < action->nsnap) {
            city->roads[index].queue = action->queues[index];
            city->roads[index].flow = action->flows[index];
            city->roads[index].moved = action->moveds[index];
            index += 1;
        }
    }
    release_action(action);
    return kind;
}
