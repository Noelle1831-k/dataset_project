#include "app.hpp"

#include <algorithm>
#include <string>

using namespace std;

static bool id_less(const Body &left, const Body &right) {
    return left.id < right.id;
}

static Environment *find_for_query(const vector<string> &tokens, App &app,
                                   size_t expected) {
    require_count(tokens, expected);
    Environment *env = get_env(app, parse_id(tokens[0]));
    if (env == nullptr) {
        throw ParseError("NO_ENV");
    }
    return env;
}

string body_row(const Body &body) {
    return "ROW " + body.id + " " + to_string(body.mass) + " " +
        to_string(body.x) + " " + to_string(body.y) + " " + to_string(body.vx) +
        " " + to_string(body.vy) + " " + to_string(body.speed2()) + " " +
        to_string(body.energy());
}

static vector<string> query_body(const vector<string> &tokens, App &app) {
    Environment *env = find_for_query(tokens, app, 2);
    Body *body = get_body(*env, parse_id(tokens[1]));
    if (body == nullptr) {
        throw ParseError("NO_BODY");
    }
    vector<string> rows;
    rows.push_back(body_row(*body));
    return rows;
}

static vector<string> query_list(const vector<string> &tokens, App &app) {
    Environment *env = find_for_query(tokens, app, 3);
    string order = tokens[1];
    if (order != "id" && order != "x" && order != "y" &&
        order != "speed" && order != "energy") {
        throw ParseError("SYNTAX");
    }
    i64 limit = parse_int(tokens[2], 1, 200);
    vector<Body> bodies = env->bodies;
    sort(bodies.begin(), bodies.end(), [&order](const Body &left, const Body &right) {
        if (order == "x" && left.x != right.x) {
            return left.x < right.x;
        }
        if (order == "y" && left.y != right.y) {
            return left.y < right.y;
        }
        if (order == "speed" && left.speed2() != right.speed2()) {
            return left.speed2() > right.speed2();
        }
        if (order == "energy" && left.energy() != right.energy()) {
            return left.energy() > right.energy();
        }
        return id_less(left, right);
    });
    vector<string> rows;
    size_t wanted = static_cast<size_t>(limit);
    for (size_t index = 0; index < bodies.size() && index < wanted; index += 1) {
        rows.push_back(body_row(bodies[index]));
    }
    rows.push_back("END " + to_string(rows.size()));
    return rows;
}

static vector<string> query_range(const vector<string> &tokens, App &app) {
    Environment *env = find_for_query(tokens, app, 3);
    i64 low = parse_int(tokens[1], -1000000, 1000000);
    i64 high = parse_int(tokens[2], -1000000, 1000000);
    if (low > high) {
        throw ParseError("RANGE");
    }
    vector<Body> bodies;
    for (const Body &body : env->bodies) {
        if (low <= body.x && body.x <= high) {
            bodies.push_back(body);
        }
    }
    sort(bodies.begin(), bodies.end(), [](const Body &left, const Body &right) {
        if (left.x != right.x) {
            return left.x < right.x;
        }
        return id_less(left, right);
    });
    vector<string> rows;
    for (const Body &body : bodies) {
        rows.push_back(body_row(body));
    }
    rows.push_back("END " + to_string(rows.size()));
    return rows;
}

string handle_query(const vector<string> &tokens, App &app,
                    const string &mode) {
    vector<string> rows;
    if (mode == "BODY") {
        rows = query_body(tokens, app);
    } else if (mode == "LIST") {
        rows = query_list(tokens, app);
    } else if (mode == "RANGE") {
        rows = query_range(tokens, app);
    } else {
        throw ParseError("UNKNOWN");
    }
    string output;
    for (size_t index = 0; index < rows.size(); index += 1) {
        if (index > 0) {
            output += "\n";
        }
        output += rows[index];
    }
    return output;
}
