#include "app.hpp"

using namespace std;

namespace urb {

string row_line(const District &node) {
    return "D " + to_string(node.id) + " " + node.name + " " + to_string(node.heat) + " " +
           to_string(node.crew) + " " + to_string(node.crimes) + " " + to_string(node.level);
}

static vector<string> listing(const vector<District> &hits) {
    vector<string> lines;
    lines.push_back("LIST " + to_string(hits.size()));
    for (size_t i = 0; i < hits.size(); i += 1) {
        lines.push_back(row_line(hits[i]));
    }
    return lines;
}

static vector<string> by_id(World &world, const vector<string> &tok) {
    vector<string> lines;
    if (tok.size() != 3) {
        lines.push_back("ERR QUERY_ARGS");
        return lines;
    }
    int did = 0;
    if (!parse_range(tok[2], 1, 1000000, did)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    District *node = world.find(did);
    if (node == NULL) {
        lines.push_back("ERR NO_ID");
        return lines;
    }
    lines.push_back(row_line(*node));
    return lines;
}

static vector<string> by_name(World &world, const vector<string> &tok) {
    vector<string> lines;
    if (tok.size() != 3) {
        lines.push_back("ERR QUERY_ARGS");
        return lines;
    }
    District *node = world.findByName(tok[2]);
    if (node == NULL) {
        lines.push_back("ERR NO_ID");
        return lines;
    }
    lines.push_back(row_line(*node));
    return lines;
}

static vector<string> by_heat(World &world, const vector<string> &tok) {
    vector<string> lines;
    if (tok.size() != 4) {
        lines.push_back("ERR QUERY_ARGS");
        return lines;
    }
    int lo = 0;
    int hi = 0;
    if (!parse_range(tok[2], 0, MAX_HEAT, lo)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    if (!parse_range(tok[3], 0, MAX_HEAT, hi)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    if (lo > hi) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<District> hits;
    vector<District> nodes = world.ordered();
    for (size_t i = 0; i < nodes.size(); i += 1) {
        if (nodes[i].heat >= lo && nodes[i].heat <= hi) {
            hits.push_back(nodes[i]);
        }
    }
    return listing(hits);
}

static vector<string> by_crimes(World &world, const vector<string> &tok) {
    vector<string> lines;
    if (tok.size() != 3) {
        lines.push_back("ERR QUERY_ARGS");
        return lines;
    }
    int minimum = 0;
    if (!parse_range(tok[2], 0, MAX_CRIMES, minimum)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<District> hits;
    vector<District> nodes = world.ordered();
    for (size_t i = 0; i < nodes.size(); i += 1) {
        if (nodes[i].crimes >= minimum) {
            hits.push_back(nodes[i]);
        }
    }
    return listing(hits);
}

static vector<string> by_level(World &world, const vector<string> &tok) {
    vector<string> lines;
    if (tok.size() != 3) {
        lines.push_back("ERR QUERY_ARGS");
        return lines;
    }
    int level = 0;
    if (!parse_range(tok[2], 1, MAX_LEVEL, level)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<District> hits;
    vector<District> nodes = world.ordered();
    for (size_t i = 0; i < nodes.size(); i += 1) {
        if (nodes[i].level == level) {
            hits.push_back(nodes[i]);
        }
    }
    return listing(hits);
}

vector<string> query_dispatch(World &world, const vector<string> &tok) {
    vector<string> lines;
    if (tok.size() < 2) {
        lines.push_back("ERR QUERY_ARGS");
        return lines;
    }
    string mode = tok[1];
    if (mode == "id") {
        return by_id(world, tok);
    }
    if (mode == "name") {
        return by_name(world, tok);
    }
    if (mode == "heat") {
        return by_heat(world, tok);
    }
    if (mode == "crimes") {
        return by_crimes(world, tok);
    }
    if (mode == "level") {
        return by_level(world, tok);
    }
    lines.push_back("ERR QUERY_MODE");
    return lines;
}

}  // namespace urb
