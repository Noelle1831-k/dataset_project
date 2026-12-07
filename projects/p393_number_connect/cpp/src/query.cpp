#include "app.hpp"

bool query_range_stats(const Store &store, int r1, int c1, int r2, int c2,
                       int &count, int &total, int &smallest, int &largest) {
    if (!store.in_bounds(r1, c1) || !store.in_bounds(r2, c2)) {
        return false;
    }
    int top = std::min(r1, r2);
    int bottom = std::max(r1, r2);
    int left = std::min(c1, c2);
    int right = std::max(c1, c2);
    count = 0;
    total = 0;
    smallest = 0;
    largest = 0;
    for (int r = top; r <= bottom; r += 1) {
        for (int c = left; c <= right; c += 1) {
            int value = store.get(r, c);
            if (value == 0) {
                continue;
            }
            count += 1;
            total += value;
            if (smallest == 0 || value < smallest) {
                smallest = value;
            }
            if (value > largest) {
                largest = value;
            }
        }
    }
    return true;
}

int query_next_value(const Store &store) {
    if (store.path.empty()) {
        return 1;
    }
    Pos last = store.path.back();
    int value = store.get(last.r, last.c) + 1;
    if (value > store.target) {
        return 0;
    }
    return value;
}

std::vector<Candidate> query_candidate_cells(const Store &store) {
    std::vector<Candidate> result;
    int expected = query_next_value(store);
    if (expected == 0) {
        return result;
    }
    for (int r = 1; r <= store.rows; r += 1) {
        for (int c = 1; c <= store.cols; c += 1) {
            if (store.get(r, c) != expected) {
                continue;
            }
            if (store.path_contains(r, c)) {
                continue;
            }
            result.push_back({0, r, c, expected, 0, 0});
        }
    }
    return result;
}

int query_mobility(const Store &store, int r, int c, int following) {
    if (following <= 0 || following > store.target) {
        return 0;
    }
    int count = 0;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    for (int index = 0; index < 4; index += 1) {
        int nr = r + dr[index];
        int nc = c + dc[index];
        if (!store.in_bounds(nr, nc)) {
            continue;
        }
        if (store.path_contains(nr, nc)) {
            continue;
        }
        if (store.get(nr, nc) == following) {
            count += 1;
        }
    }
    return count;
}

int query_count_occupied(const Store &store) {
    int count = 0;
    for (int r = 1; r <= store.rows; r += 1) {
        for (int c = 1; c <= store.cols; c += 1) {
            if (store.get(r, c) > 0) {
                count += 1;
            }
        }
    }
    return count;
}
