// Deterministic multi-key ranking and weighted interval planning.

#include "app.hpp"
#include <array>

using namespace std;

namespace ts {

static bool better(const array<int, 3> &left, const array<int, 3> &right) {
    for (int i = 0; i < 3; i += 1) {
        if (left[i] != right[i]) {
            return left[i] > right[i];
        }
    }
    return false;
}

vector<Task> top_k(Store &st, int k) {
    vector<Task> rows = st.tasks;
    sort(rows.begin(), rows.end(), [](const Task &a, const Task &b) {
        if (a.prio != b.prio) {
            return a.prio > b.prio;
        }
        if (a.start != b.start) {
            return a.start < b.start;
        }
        return a.tid < b.tid;
    });
    if (k < (int)rows.size()) {
        rows.resize(k);
    }
    return rows;
}

vector<Task> plan_window(Store &st, int lo, int hi, int *prio, int *count, int *minutes) {
    vector<Task> picked;
    for (int i = 0; i < (int)st.tasks.size(); i += 1) {
        const Task &task = st.tasks[i];
        if (task.start >= lo && task.end() <= hi) {
            picked.push_back(task);
        }
    }
    sort(picked.begin(), picked.end(), [](const Task &a, const Task &b) {
        return a.tid < b.tid;
    });
    int span = hi - lo + 1;
    vector<array<int, 3>> best(span);
    vector<int> choice(span, -1);
    best[0][0] = 0;
    best[0][1] = 0;
    best[0][2] = 0;
    for (int offset = 1; offset < span; offset += 1) {
        int minute = lo + offset;
        array<int, 3> pick = best[offset - 1];
        int pick_index = -1;
        for (int i = 0; i < (int)picked.size(); i += 1) {
            if (picked[i].end() != minute) {
                continue;
            }
            const array<int, 3> &prev = best[picked[i].start - lo];
            array<int, 3> score;
            score[0] = prev[0] + picked[i].prio;
            score[1] = prev[1] - picked[i].dur;
            score[2] = prev[2] - 1;
            if (better(score, pick)) {
                pick = score;
                pick_index = i;
            }
        }
        best[offset] = pick;
        choice[offset] = pick_index;
    }
    vector<Task> selected;
    int offset = span - 1;
    while (offset > 0) {
        int index = choice[offset];
        if (index >= 0) {
            selected.push_back(picked[index]);
            offset = picked[index].start - lo;
        } else {
            offset -= 1;
        }
    }
    sort(selected.begin(), selected.end(), [](const Task &a, const Task &b) {
        if (a.start != b.start) {
            return a.start < b.start;
        }
        return a.tid < b.tid;
    });
    const array<int, 3> &score = best[span - 1];
    *prio = score[0];
    *minutes = -score[1];
    *count = -score[2];
    return selected;
}

}
