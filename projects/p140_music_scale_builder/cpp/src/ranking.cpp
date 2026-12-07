#include "app.hpp"

using namespace std;

bool rank_less(const Scale &left, const Scale &right) {
    if (left.degrees.size() != right.degrees.size()) {
        return left.degrees.size() > right.degrees.size();
    }
    int left_span = scale_span(left);
    int right_span = scale_span(right);
    if (left_span != right_span) {
        return left_span > right_span;
    }
    if (left.root != right.root) {
        return left.root < right.root;
    }
    return left.id < right.id;
}

string top_scales(State &state, Request &req) {
    if (!req.arity(2)) {
        return failure(req);
    }
    int limit = 0;
    req.ranged(1, 1, 50, limit);
    if (!req.error.empty()) {
        return failure(req);
    }
    vector<Scale> rows = state.scales;
    sort(rows.begin(), rows.end(), rank_less);
    int available = static_cast<int>(rows.size());
    int selected = limit < available ? limit : available;
    string out;
    for (int position = 0; position < selected; position += 1) {
        const Scale &scale = rows[position];
        out += "RANK " + to_string(position + 1) + " " + scale.id + " " + to_string(scale.degrees.size()) + " " + to_string(scale_span(scale)) + "\n";
    }
    out += "TOP " + to_string(selected);
    return out;
}
