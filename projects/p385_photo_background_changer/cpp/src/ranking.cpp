#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

bool rankBefore(const Canvas &a, const Canvas &b) {
    int bpA = coverageBp(a);
    int bpB = coverageBp(b);
    if (bpA != bpB) {
        return bpA > bpB;
    }
    if (a.subject != b.subject) {
        return a.subject > b.subject;
    }
    return a.id < b.id;
}

vector<string> rankLines(const State &state, int limit, int floor) {
    vector<const Canvas *> picked;
    selectByCoverage(state, floor, picked);
    sort(picked.begin(), picked.end(), [](const Canvas *a, const Canvas *b) {
        return rankBefore(*a, *b);
    });
    vector<string> lines;
    int shown = 0;
    for (size_t i = 0; i < picked.size(); i += 1) {
        if (shown >= limit) {
            break;
        }
        const Canvas *canvas = picked[i];
        ostringstream out;
        out << (shown + 1) << " " << canvas->id << " " << coverageBp(*canvas)
            << " " << canvas->subject;
        lines.push_back(out.str());
        shown += 1;
    }
    ostringstream head;
    head << "OK " << shown;
    lines.insert(lines.begin(), head.str());
    return lines;
}
