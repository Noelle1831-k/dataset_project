#include "app.hpp"

using namespace std;

int score_of(const Note &note) {
    int total = note.rev * 50;
    total += static_cast<int>(note.body.size()) * 2;
    total += static_cast<int>(note.tag.size()) * 5;
    total += static_cast<int>(note.versions.size()) * 7;
    return total;
}

vector<pair<const Note *, int> > ranked(Store &st, const string &tag, int limit) {
    vector<const Note *> candidates = filter_notes(st, tag);
    vector<pair<const Note *, int> > decorated;
    for (size_t i = 0; i < candidates.size(); i += 1) {
        decorated.push_back(make_pair(candidates[i], score_of(*candidates[i])));
    }
    sort(decorated.begin(), decorated.end(),
         [](const pair<const Note *, int> &left, const pair<const Note *, int> &right) {
             if (left.second != right.second) {
                 return left.second > right.second;
             }
             return left.first->id < right.first->id;
         });
    if (limit < static_cast<int>(decorated.size())) {
        decorated.resize(static_cast<size_t>(limit));
    }
    return decorated;
}

vector<string> cmd_rank(Store &st, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    if (argv[0] != "*" && !valid_ident(argv[0], 16)) {
        out.push_back("ERR ARG");
        return out;
    }
    int limit = 0;
    if (!parse_uint(argv[1], 1000000, limit)) {
        out.push_back("ERR ARG");
        return out;
    }
    vector<pair<const Note *, int> > picked = ranked(st, argv[0], limit);
    if (picked.empty()) {
        out.push_back("RANK EMPTY");
        return out;
    }
    int pos = 0;
    for (size_t i = 0; i < picked.size(); i += 1) {
        pos += 1;
        out.push_back("RANK " + to_string(pos) + " " + picked[i].first->id + " " +
                      to_string(picked[i].second));
    }
    out.push_back("RANK END " + to_string(picked.size()));
    return out;
}
