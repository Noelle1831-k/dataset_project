#include "app.hpp"

long long scoreTotal(const Store &store) {
    long long total = 0;
    for (const Note &note : store.notes) {
        total += note.score;
    }
    return total;
}

int scoreMaximum(const Store &store) {
    int maximum = 0;
    for (const Note &note : store.notes) {
        if (note.score > maximum) {
            maximum = note.score;
        }
    }
    return maximum;
}

std::string buildStats(const Store &store) {
    int count = static_cast<int>(store.notes.size());
    int marked = 0;
    for (const Note &note : store.notes) {
        marked += note.marked;
    }
    long long average = 0;
    if (count > 0) {
        average = scoreTotal(store) / count;
    }
    std::string result = "STATS notes=" + std::to_string(count);
    result += " books=" + std::to_string(store.books.size());
    result += " marked=" + std::to_string(marked);
    result += " avg=" + std::to_string(average);
    result += " max=" + std::to_string(scoreMaximum(store));
    return result;
}
