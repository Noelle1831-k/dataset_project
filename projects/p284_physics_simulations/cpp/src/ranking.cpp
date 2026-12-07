#include "app.hpp"

#include <algorithm>
#include <string>

using namespace std;

static i64 metric_value(const Body &body, const string &metric) {
    if (metric == "energy") {
        return body.energy();
    }
    if (metric == "mass") {
        return body.mass;
    }
    return body.speed2();
}

string handle_rank(const vector<string> &tokens, App &app) {
    if (tokens.size() != 3) {
        throw ParseError("SYNTAX");
    }
    Environment *env = get_env(app, parse_id(tokens[0]));
    if (env == nullptr) {
        throw ParseError("NO_ENV");
    }
    string metric = tokens[1];
    if (metric != "energy" && metric != "mass" && metric != "speed") {
        throw ParseError("SYNTAX");
    }
    i64 limit = parse_int(tokens[2], 1, 200);
    vector<Body> bodies = env->bodies;
    sort(bodies.begin(), bodies.end(), [&metric](const Body &left, const Body &right) {
        i64 left_score = metric_value(left, metric);
        i64 right_score = metric_value(right, metric);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.id < right.id;
    });
    string output;
    size_t wanted = static_cast<size_t>(limit);
    for (size_t index = 0; index < bodies.size() && index < wanted; index += 1) {
        i64 score = metric_value(bodies[index], metric);
        if (index > 0) {
            output += "\n";
        }
        output += "RANK " + to_string(index + 1) + " " + bodies[index].id + " " +
            to_string(score);
    }
    if (!output.empty()) {
        output += "\n";
    }
    output += "END " + to_string(min(bodies.size(), wanted));
    return output;
}
