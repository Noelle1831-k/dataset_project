#include "app.hpp"

#include <vector>

using namespace std;

int targetPitch(int note, int interval) {
    return (note + interval) % 12;
}

bool isCorrectAnswer(const Exercise &item, int pitch) {
    int expected = targetPitch(item.note, item.interval);
    return pitch == expected;
}

Exercise *findExercise(Store &store, int id) {
    return storeGet(store, id);
}

vector<Exercise *> queryMatching(Store &store, int low, int high) {
    vector<Exercise *> rows;
    for (size_t index = 0; index < store.items.size(); ++index) {
        Exercise &item = store.items[index];
        if (item.difficulty >= low && item.difficulty <= high) {
            rows.push_back(&item);
        }
    }
    return rows;
}

int countMatching(Store &store, int low, int high) {
    int total = 0;
    for (size_t index = 0; index < store.items.size(); ++index) {
        Exercise &item = store.items[index];
        if (item.difficulty >= low && item.difficulty <= high) {
            total += 1;
        }
    }
    return total;
}
