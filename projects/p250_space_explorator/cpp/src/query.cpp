#include "app.hpp"

vector<string> list_rows(Store &state, const string &body_type, int max_dist,
                         bool has_max) {
    vector<string> rows;
    for (const string &body_id : sorted_ids(state)) {
        Body *body = find_body(state, body_id);
        if (body == nullptr) {
            continue;
        }
        if (body_type != "ALL" && body->type != body_type) {
            continue;
        }
        if (has_max && body->dist > max_dist) {
            continue;
        }
        rows.push_back(body->id + " " + body->name + " " + body->type + " " +
                       to_string(body->dist) + " " + to_string(body->radius) + " " +
                       to_string(body->moons) + " " + to_string(score_of(*body)));
    }
    rows.push_back("END " + to_string(rows.size()));
    return rows;
}
