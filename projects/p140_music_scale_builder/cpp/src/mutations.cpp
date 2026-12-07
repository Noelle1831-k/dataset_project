#include "app.hpp"

using namespace std;

string mut_create(State &state, History &hist, Request &req) {
    if (!req.arity(5)) {
        return failure(req);
    }
    string id = req.ident(1);
    int root = 0;
    int lo = 0;
    int hi = 0;
    req.ranged(2, 0, 11, root);
    req.ranged(3, 0, 8, lo);
    req.ranged(4, 0, 8, hi);
    if (!req.error.empty()) {
        return failure(req);
    }
    if (lo > hi) {
        return "ERR DOMAIN";
    }
    if (find_scale(state, id) != NULL) {
        return "ERR DUP_ID";
    }
    if (static_cast<int>(state.scales.size()) >= MAX_SCALES) {
        return "ERR FULL";
    }
    Scale scale;
    scale.id = id;
    scale.root = root;
    scale.lo = lo;
    scale.hi = hi;
    hist.push(state);
    insert_scale(state, scale);
    return "OK CREATED " + id;
}

string mut_add(State &state, History &hist, Request &req) {
    if (!req.arity(3)) {
        return failure(req);
    }
    string id = req.ident(1);
    int semitone = 0;
    req.ranged(2, 0, 11, semitone);
    if (!req.error.empty()) {
        return failure(req);
    }
    Scale *scale = find_scale(state, id);
    if (scale == NULL) {
        return "ERR NOENT";
    }
    if (static_cast<int>(scale->degrees.size()) >= MAX_DEGREES) {
        return "ERR FULL";
    }
    if (find(scale->degrees.begin(), scale->degrees.end(), semitone) != scale->degrees.end()) {
        return "ERR DUP_DEGREE";
    }
    hist.push(state);
    scale->degrees.push_back(semitone);
    sort_degrees(*scale);
    return "OK ADDED " + id + " " + to_string(scale->degrees.size());
}

string mut_set(State &state, History &hist, Request &req) {
    if (!req.arity(4)) {
        return failure(req);
    }
    string id = req.ident(1);
    int index = 0;
    int semitone = 0;
    req.integer(2, index);
    req.ranged(3, 0, 11, semitone);
    if (!req.error.empty()) {
        return failure(req);
    }
    Scale *scale = find_scale(state, id);
    if (scale == NULL) {
        return "ERR NOENT";
    }
    int count = static_cast<int>(scale->degrees.size());
    if (index < 1 || index > count) {
        return "ERR NOENT";
    }
    bool present = find(scale->degrees.begin(), scale->degrees.end(), semitone) != scale->degrees.end();
    if (present && scale->degrees[index - 1] != semitone) {
        return "ERR DUP_DEGREE";
    }
    hist.push(state);
    scale->degrees[index - 1] = semitone;
    sort_degrees(*scale);
    return "OK SET " + id + " " + to_string(scale->degrees.size());
}

string mut_delete(State &state, History &hist, Request &req) {
    if (!req.arity(3)) {
        return failure(req);
    }
    string id = req.ident(1);
    int index = 0;
    req.integer(2, index);
    if (!req.error.empty()) {
        return failure(req);
    }
    Scale *scale = find_scale(state, id);
    if (scale == NULL) {
        return "ERR NOENT";
    }
    int count = static_cast<int>(scale->degrees.size());
    if (index < 1 || index > count) {
        return "ERR NOENT";
    }
    hist.push(state);
    scale->degrees.erase(scale->degrees.begin() + (index - 1));
    return "OK DELETED " + id + " " + to_string(scale->degrees.size());
}

string mut_range(State &state, History &hist, Request &req) {
    if (!req.arity(4)) {
        return failure(req);
    }
    string id = req.ident(1);
    int lo = 0;
    int hi = 0;
    req.ranged(2, 0, 8, lo);
    req.ranged(3, 0, 8, hi);
    if (!req.error.empty()) {
        return failure(req);
    }
    if (lo > hi) {
        return "ERR DOMAIN";
    }
    Scale *scale = find_scale(state, id);
    if (scale == NULL) {
        return "ERR NOENT";
    }
    hist.push(state);
    scale->lo = lo;
    scale->hi = hi;
    return "OK RANGE " + id + " " + to_string(lo) + " " + to_string(hi);
}
