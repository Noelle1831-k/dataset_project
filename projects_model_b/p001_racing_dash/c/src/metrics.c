#include "common.h"

int64_t met_mean(const int64_t *values, int count)
{
    int index;
    int64_t total = 0;
    for (index = 0; index < count; index++) {
        total += values[index];
    }
    return total / count;
}

static void sort_values(int64_t *values, int count)
{
    int index;
    for (index = 1; index < count; index++) {
        int64_t held = values[index];
        int position = index - 1;
        while (position >= 0 && values[position] > held) {
            values[position + 1] = values[position];
            position--;
        }
        values[position + 1] = held;
    }
}

int64_t met_median(const int64_t *values, int count)
{
    int64_t copy[MAX_CARS];
    int index;
    for (index = 0; index < count; index++) {
        copy[index] = values[index];
    }
    sort_values(copy, count);
    if (count % 2 == 1) {
        return copy[count / 2];
    }
    return (copy[count / 2 - 1] + copy[count / 2]) / 2;
}

int64_t met_percentile90(const int64_t *values, int count)
{
    int64_t copy[MAX_CARS];
    int index;
    int rank;
    for (index = 0; index < count; index++) {
        copy[index] = values[index];
    }
    sort_values(copy, count);
    rank = (9 * count + 9) / 10 - 1;
    if (rank < 0) {
        rank = 0;
    }
    return copy[rank];
}

void met_render_state(const Race *race, const Registry *reg, int history,
                      char *out, size_t capacity)
{
    snprintf(out, capacity,
             "OK STATE initialized=%d track=%s laps=%lld tick=%lld cars=%d "
             "gridded=%d history=%d",
             race->initialized ? 1 : 0, race->track, (long long)race->laps,
             (long long)race->tick, reg_count(reg), reg_gridded_count(reg),
             history);
}

void met_render_row(int position, const Car *car, char *out, size_t capacity)
{
    snprintf(out, capacity,
             "ROW pos=%d car=%s laps=%lld progress=%lld energy=%lld "
             "status=%s",
             position, car->car_id, (long long)srch_laps_of(car),
             (long long)(car->dist % TRACK_LEN), (long long)car->energy,
             dom_status_name(car->status));
}

void met_render_standings(const Car **cars, int count, int top_k, char *out,
                          size_t capacity)
{
    int shown = count < top_k ? count : top_k;
    int index;
    size_t used;
    snprintf(out, capacity, "OK STANDINGS count=%d", shown);
    used = strlen(out);
    for (index = 0; index < shown; index++) {
        char row[160];
        met_render_row(index + 1, cars[index], row, sizeof(row));
        if (used + 1 < capacity) {
            out[used] = '\n';
            out[used + 1] = '\0';
            used++;
        }
        if (used < capacity) {
            size_t room = capacity - used;
            snprintf(out + used, room, "%s", row);
            used += strlen(row);
        }
    }
}

void met_render_stats(const Car **cars, int count, char *out, size_t capacity)
{
    int64_t values[MAX_CARS];
    const Car *ranked[MAX_CARS];
    const Car *copy[MAX_CARS];
    int index;
    int active = 0;
    int finished = 0;
    int retired = 0;
    int outliers = 0;
    int64_t mean;
    for (index = 0; index < count; index++) {
        values[index] = cars[index]->dist;
        copy[index] = cars[index];
        if (cars[index]->status == CAR_ACTIVE) {
            active++;
        } else if (cars[index]->status == CAR_FINISHED) {
            finished++;
        } else if (cars[index]->status == CAR_RETIRED) {
            retired++;
        }
    }
    mean = met_mean(values, count);
    for (index = 0; index < count; index++) {
        if (values[index] < mean / 2) {
            outliers++;
        }
    }
    srch_sort(copy, count, "total");
    for (index = 0; index < count; index++) {
        ranked[index] = copy[index];
    }
    snprintf(out, capacity,
             "OK STAT cars=%d active=%d finished=%d retired=%d mean=%lld "
             "median=%lld min=%lld max=%lld p90=%lld outliers=%d leader=%s",
             count, active, finished, retired, (long long)mean,
             (long long)met_median(values, count),
             (long long)values[0], (long long)values[0],
             (long long)met_percentile90(values, count), outliers,
             ranked[0]->car_id);
    {
        int64_t low = values[0];
        int64_t high = values[0];
        for (index = 1; index < count; index++) {
            if (values[index] < low) {
                low = values[index];
            }
            if (values[index] > high) {
                high = values[index];
            }
        }
        snprintf(out, capacity,
                 "OK STAT cars=%d active=%d finished=%d retired=%d mean=%lld "
                 "median=%lld min=%lld max=%lld p90=%lld outliers=%d "
                 "leader=%s",
                 count, active, finished, retired, (long long)mean,
                 (long long)met_median(values, count), (long long)low,
                 (long long)high, (long long)met_percentile90(values, count),
                 outliers, ranked[0]->car_id);
    }
}
