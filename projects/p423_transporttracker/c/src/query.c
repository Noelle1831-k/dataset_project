/* Spatial predicates, mode filtering, and exact integer root/floor helpers. */

#include "app.h"

long long squared_distance(const Vehicle *vehicle, int xpos, int ypos)
{
    long long dx = (long long)vehicle->x - (long long)xpos;
    long long dy = (long long)vehicle->y - (long long)ypos;
    return dx * dx + dy * dy;
}

int manhattan_distance(int x1, int y1, int x2, int y2)
{
    int dx = x1 - x2;
    int dy = y1 - y2;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

int integer_sqrt(long long value)
{
    long long low = 0;
    long long high = 0;
    long long answer = 0;
    if (value <= 0) {
        return 0;
    }
    high = value;
    while (low <= high) {
        long long middle = low + (high - low) / 2;
        long long square = middle * middle;
        if (square <= value) {
            answer = middle;
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return (int)answer;
}

bool matches_mode(const Vehicle *vehicle, const char *mode)
{
    if (strcmp(mode, "*") == 0) {
        return true;
    }
    return strcmp(vehicle->mode, mode) == 0;
}

int filter_mode(const Store *store, const char *mode, Vehicle *out)
{
    Vehicle sorted[MAX_VEHICLES];
    int total = 0;
    int count = 0;
    int index = 0;
    store_sorted(store, sorted, &total);
    while (index < total) {
        if (matches_mode(&sorted[index], mode)) {
            out[count] = sorted[index];
            count++;
        }
        index++;
    }
    return count;
}

int count_lines(const Store *store)
{
    char lines[MAX_VEHICLES][9];
    int distinct = 0;
    int index = 0;
    int scan = 0;
    for (index = 0; index < store->count; index++) {
        const char *line = store->items[index].line;
        bool seen = false;
        for (scan = 0; scan < distinct; scan++) {
            if (strcmp(lines[scan], line) == 0) {
                seen = true;
                break;
            }
        }
        if (seen) {
            continue;
        }
        strncpy(lines[distinct], line, 8);
        lines[distinct][8] = '\0';
        distinct++;
    }
    return distinct;
}
