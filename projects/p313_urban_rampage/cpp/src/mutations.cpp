#include "app.hpp"

using namespace std;

namespace urb {

static const char *KINDS[] = {"raid", "stealth", "bribe", "recruit", "patrol"};

static bool is_kind(const string &kind) {
    for (size_t i = 0; i < 5; i += 1) {
        if (kind == KINDS[i]) {
            return true;
        }
    }
    return false;
}

string parse_add(const vector<string> &tok, District &out) {
    if (tok.size() != 6) {
        return "ERR ADD_ARGS";
    }
    int did = 0;
    int heat = 0;
    int crew = 0;
    int crimes = 0;
    int level = 0;
    if (!valid_name(tok[1])) {
        return "ERR BAD_NAME";
    }
    if (!parse_range(tok[0], 1, 1000000, did)) {
        return "ERR ADD_ARGS";
    }
    if (!parse_range(tok[2], 0, MAX_HEAT, heat)) {
        return "ERR ADD_ARGS";
    }
    if (!parse_range(tok[3], 0, MAX_CREW, crew)) {
        return "ERR ADD_ARGS";
    }
    if (!parse_range(tok[4], 0, MAX_CRIMES, crimes)) {
        return "ERR RANGE";
    }
    if (!parse_range(tok[5], 1, MAX_LEVEL, level)) {
        return "ERR RANGE";
    }
    out = District(did, tok[1], heat, crew, crimes, level);
    return "";
}

string parse_act(const vector<string> &tok, int &did, string &kind, int &mag) {
    if (tok.size() != 3) {
        return "ERR ACT_ARGS";
    }
    if (!parse_range(tok[0], 1, 1000000, did)) {
        return "ERR ACT_ARGS";
    }
    kind = tok[1];
    if (!is_kind(kind)) {
        return "ERR KIND";
    }
    if (!parse_range(tok[2], 1, 500, mag)) {
        return "ERR MAGNITUDE";
    }
    return "";
}

void compute_act(const District &node, const string &kind, int mag,
                 int &heat, int &crew, int &crimes) {
    heat = node.heat;
    crew = node.crew;
    crimes = node.crimes;
    if (kind == "raid") {
        crimes = clamp_int(crimes + mag, 0, MAX_CRIMES);
        heat = clamp_int(heat + mag * 3, 0, MAX_HEAT);
        if (crew > 0) {
            crew -= 1;
        }
    } else if (kind == "stealth") {
        crimes = clamp_int(crimes + mag * 2, 0, MAX_CRIMES);
        heat = clamp_int(heat - mag * 2, 0, MAX_HEAT);
    } else if (kind == "bribe") {
        heat = clamp_int(heat - mag * 5, 0, MAX_HEAT);
    } else if (kind == "recruit") {
        crew = clamp_int(crew + mag, 0, MAX_CREW);
        heat = clamp_int(heat + 1, 0, MAX_HEAT);
    } else if (kind == "patrol") {
        heat = clamp_int(heat - mag, 0, MAX_HEAT);
        crimes = clamp_int(crimes + 1, 0, MAX_CRIMES);
    }
}

vector<string> apply_add(World &world, const District &node, History &hist, int &ticks) {
    vector<string> lines;
    ticks = 0;
    if (world.find(node.id) != NULL) {
        lines.push_back("ERR DUP_ID");
        return lines;
    }
    if (!world.add(node)) {
        lines.push_back("ERR CAPACITY");
        return lines;
    }
    hist.recordCreate(node);
    lines.push_back("OK ADD " + to_string(node.id));
    ticks = 1;
    return lines;
}

vector<string> apply_act(World &world, int did, const string &kind, int mag,
                         History &hist, int &ticks) {
    vector<string> lines;
    ticks = 0;
    District *node = world.find(did);
    if (node == NULL) {
        lines.push_back("ERR NO_ID");
        return lines;
    }
    District before = *node;
    int heat = 0;
    int crew = 0;
    int crimes = 0;
    compute_act(before, kind, mag, heat, crew, crimes);
    node->heat = heat;
    node->crew = crew;
    node->crimes = crimes;
    hist.recordUpdate(before);
    if (node->heat > world.heatLimit) {
        lines.push_back("ALERT " + to_string(did) + " " + to_string(node->heat));
    } else {
        lines.push_back("OK ACT " + to_string(did) + " " + to_string(node->heat) + " " +
                        to_string(node->crimes) + " " + to_string(node->crew));
    }
    ticks = 1;
    return lines;
}

}  // namespace urb
