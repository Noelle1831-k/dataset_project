#include "app.h"

int component_count(Store *store) {
    bool seen[MAX_NOTES];
    int index = 0;
    while (index < store->note_count) {
        seen[index] = false;
        index += 1;
    }
    int components = 0;
    index = 0;
    while (index < store->note_count) {
        if (!seen[index]) {
            components += 1;
            int stack[MAX_NOTES];
            int top = 0;
            stack[top] = index;
            top += 1;
            seen[index] = true;
            while (top > 0) {
                top -= 1;
                int slot = stack[top];
                Note *node = &store->notes[slot];
                int cursor = 0;
                while (cursor < node->degree) {
                    Note *neighbor = store_find(store, node->nbrs[cursor]);
                    if (neighbor != NULL) {
                        int next_slot = (int)(neighbor - store->notes);
                        if (!seen[next_slot]) {
                            seen[next_slot] = true;
                            stack[top] = next_slot;
                            top += 1;
                        }
                    }
                    cursor += 1;
                }
            }
        }
        index += 1;
    }
    return components;
}

int truncated_mean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    if (total >= 0) {
        return total / count;
    }
    return -((-total) / count);
}

long long density_ppm(int note_count, int link_count) {
    if (note_count < 2) {
        return 0;
    }
    long long numerator = 2000000LL * (long long)link_count;
    long long denominator = (long long)note_count * (long long)(note_count - 1);
    return numerator / denominator;
}

void print_stats(Store *store) {
    int note_count = store_size(store);
    int total_score = 0;
    int max_degree = 0;
    int isolated = 0;
    int index = 0;
    while (index < note_count) {
        Note *note = &store->notes[index];
        total_score += note->score;
        if (note->degree > max_degree) {
            max_degree = note->degree;
        }
        if (note->degree == 0) {
            isolated += 1;
        }
        index += 1;
    }
    int average = truncated_mean(total_score, note_count);
    int components = component_count(store);
    long long density = density_ppm(note_count, store->link_count);
    printf("STATS %d %d %d %d %d %d %lld\n", note_count, store->link_count,
           components, average, max_degree, isolated, density);
}
