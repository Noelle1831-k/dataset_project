#include "common.h"

StatusCode ops_apply_strategy(Car *car, int mode, int64_t aggression) {
    if (car->status != CAR_ACTIVE) {
        return ST_STATE;
    }
    car->mode = mode;
    car->aggression = aggression;
    return ST_OK;
}

static bool update_car(RaceState *state, Car *car, int index, int64_t tick) {
    int64_t cost = dom_mode_cost(car->mode);
    bool stall = false;
    int64_t delta;
    if (car->energy < cost) {
        car->energy = 0;
        stall = true;
    } else {
        car->energy -= cost;
    }
    delta = dom_tick_delta(car, &state->config);
    if (stall) {
        delta /= 2;
        printf("EVENT id=%s kind=STALL\n", car->cid);
    }
    if ((tick + index) % 6 == 0) {
        int64_t loss = dom_obstacle_loss(car);
        int64_t applied = delta > loss ? loss : delta - 1;
        delta = delta > loss ? delta - loss : 1;
        printf("EVENT id=%s kind=OBSTACLE loss=%" PRId64 "\n", car->cid, applied);
    }
    if (car->mode == MODE_ATTACK && car->aggression >= 50 &&
        car->boost >= 20 && tick % 4 == 0) {
        int64_t gain = 5 + car->boost / 10;
        delta += gain;
        printf("EVENT id=%s kind=BOOST gain=%" PRId64 "\n", car->cid, gain);
    }
    car->dist += delta;
    car->score += delta / 2;
    {
        int64_t new_lap = car->dist / state->config.track;
        if (new_lap > state->config.laps) {
            new_lap = state->config.laps;
        }
        if (new_lap > car->lap) {
            int64_t lap_gain = 100 * (new_lap - car->lap);
            car->score += lap_gain;
            if (car->energy + 15 < 100) {
                car->energy += 15;
            } else {
                car->energy = 100;
            }
            printf("EVENT id=%s kind=LAP lap=%" PRId64 " gain=%" PRId64 "\n",
                   car->cid, new_lap, lap_gain);
        }
        car->lap = new_lap;
    }
    return car->dist >= dom_total_distance(&state->config);
}

static void sort_finishers(RaceState *state, int *indices, int count) {
    int i;
    for (i = 1; i < count; ++i) {
        int key = indices[i];
        int j = i - 1;
        while (j >= 0) {
            const Car *left = &state->cars[indices[j]];
            const Car *right = &state->cars[key];
            if (left->dist > right->dist ||
                (left->dist == right->dist && strcmp(left->cid, right->cid) < 0)) {
                break;
            }
            indices[j + 1] = indices[j];
            j -= 1;
        }
        indices[j + 1] = key;
    }
}

void ops_run_steps(RaceState *state, int64_t count) {
    int64_t total = dom_total_distance(&state->config);
    int64_t step;
    for (step = 0; step < count; ++step) {
        int updated[MAX_CARS];
        int updated_count = 0;
        int finishers[MAX_CARS];
        int finisher_count = 0;
        int i;
        state->tick += 1;
        printf("TICK t=%" PRId64 "\n", state->tick);
        for (i = 0; i < state->count; ++i) {
            Car *car = &state->cars[i];
            bool reached;
            if (car->status != CAR_ACTIVE) {
                continue;
            }
            reached = update_car(state, car, i, state->tick);
            updated[updated_count] = i;
            updated_count += 1;
            if (reached) {
                finishers[finisher_count] = i;
                finisher_count += 1;
            }
        }
        sort_finishers(state, finishers, finisher_count);
        for (i = 0; i < finisher_count; ++i) {
            Car *car = &state->cars[finishers[i]];
            int64_t bonus;
            car->status = CAR_FINISHED;
            strcpy(state->finish_order[state->finish_count], car->cid);
            state->finish_count += 1;
            car->finish_pos = state->finish_count;
            bonus = dom_finish_bonus(car->finish_pos);
            car->score += bonus;
            printf("EVENT id=%s kind=FINISH pos=%" PRId64 " bonus=%" PRId64 "\n",
                   car->cid, car->finish_pos, bonus);
        }
        for (i = 0; i < updated_count; ++i) {
            Car *car = &state->cars[updated[i]];
            printf("CAR id=%s dist=%" PRId64 " lap=%" PRId64 " energy=%" PRId64
                   " score=%" PRId64 " status=%s",
                   car->cid, car->dist, car->lap, car->energy, car->score,
                   car->status == CAR_FINISHED ? "FINISHED" : "ACTIVE");
            if (car->status == CAR_FINISHED) {
                printf(" pos=%" PRId64, car->finish_pos);
            }
            printf("\n");
        }
        printf("END t=%" PRId64 " active=%d finished=%d total=%" PRId64 "\n",
               state->tick, reg_active_count(state), state->finish_count, total);
    }
}
