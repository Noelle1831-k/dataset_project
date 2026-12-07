#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

int medianOf(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    int low = ordered[mid - 1];
    int high = ordered[mid];
    return (low + high) / 2;
}

string statsLine(const State &state) {
    int count = canvasCount(state);
    int totalPixels = 0;
    int totalSubject = 0;
    int applied = 0;
    vector<int> scores;
    for (size_t i = 0; i < state.ids.size(); i += 1) {
        const Canvas *canvas = findCanvasConst(state, state.ids[i]);
        if (canvas == nullptr) {
            continue;
        }
        totalPixels += canvasArea(*canvas);
        totalSubject += canvas->subject;
        scores.push_back(coverageBp(*canvas));
        if (canvas->applied != 0) {
            applied += 1;
        }
    }
    int meanBp = 0;
    if (count > 0) {
        meanBp = totalSubject * 10000 / totalPixels;
    }
    int maxBp = 0;
    if (!scores.empty()) {
        maxBp = *max_element(scores.begin(), scores.end());
    }
    ostringstream out;
    out << "OK " << count << " " << totalPixels << " " << totalSubject << " "
        << meanBp << " " << medianOf(scores) << " " << maxBp << " " << applied;
    return out.str();
}
