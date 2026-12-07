#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

string backgroundLabel(const Canvas &canvas) {
    if (canvas.newbg == "") {
        return "-";
    }
    return canvas.newbg;
}

string showLine(const Canvas &canvas) {
    ostringstream out;
    out << "OK " << canvas.id << " " << canvas.w << " " << canvas.h << " "
        << canvas.bg << " " << backgroundLabel(canvas) << " " << canvas.subject
        << " " << coverageBp(canvas) << " " << canvas.applied;
    return out.str();
}

vector<string> cmdShow(State &state, const string &cid) {
    vector<string> lines;
    const Canvas *canvas = findCanvasConst(state, cid);
    if (canvas == nullptr) {
        lines.push_back("ERR NOT_FOUND");
        return lines;
    }
    lines.push_back(showLine(*canvas));
    return lines;
}

void selectByCoverage(const State &state, int floor, vector<const Canvas *> &out) {
    out.clear();
    vector<string> ordered = state.ids;
    sort(ordered.begin(), ordered.end());
    for (size_t i = 0; i < ordered.size(); i += 1) {
        const Canvas *canvas = findCanvasConst(state, ordered[i]);
        if (canvas == nullptr) {
            continue;
        }
        int score = coverageBp(*canvas);
        if (score < floor) {
            continue;
        }
        out.push_back(canvas);
    }
}
