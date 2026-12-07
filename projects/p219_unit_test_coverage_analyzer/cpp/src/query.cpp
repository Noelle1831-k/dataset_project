#include "app.hpp"
#include <string>
#include <vector>

using namespace std;

vector<string> coverageReport(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1 || !validId(args[0])) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    SourceFile *src = store.getFile(args[0]);
    if (src == NULL) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    int covered = store.covered(args[0]);
    lines.push_back("COVERAGE " + args[0] + " " + to_string(covered) + "/" + to_string(src->total) +
                    " " + to_string(bpsOf(covered, src->total)));
    return lines;
}

void collectGaps(const SourceFile &src, vector<Interval> &gaps) {
    int cursor = 1;
    for (size_t i = 0; i < src.intervals.size(); i++) {
        const Interval &cur = src.intervals[i];
        if (cur.lo > cursor) {
            gaps.push_back(Interval{cursor, cur.lo - 1});
        }
        cursor = cur.hi + 1;
        if (cursor > src.total) {
            break;
        }
    }
    if (cursor <= src.total) {
        gaps.push_back(Interval{cursor, src.total});
    }
}

vector<string> gapReport(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1 || !validId(args[0])) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    SourceFile *src = store.getFile(args[0]);
    if (src == NULL) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    vector<Interval> gaps;
    collectGaps(*src, gaps);
    lines.push_back("GAPS " + args[0] + " " + to_string((int)gaps.size()));
    for (size_t i = 0; i < gaps.size(); i++) {
        lines.push_back("GAP " + to_string(gaps[i].lo) + " " + to_string(gaps[i].hi));
    }
    return lines;
}
