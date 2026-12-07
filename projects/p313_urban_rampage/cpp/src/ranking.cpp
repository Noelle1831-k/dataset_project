#include "app.hpp"

using namespace std;

namespace urb {

static bool is_key(const string &key) {
    return key == "heat" || key == "crimes" || key == "crew" || key == "level";
}

static int key_value(const District &node, const string &key) {
    if (key == "heat") {
        return node.heat;
    }
    if (key == "crimes") {
        return node.crimes;
    }
    if (key == "crew") {
        return node.crew;
    }
    return node.level;
}

static int compare_node(const District &a, const District &b, const string &key) {
    int va = key_value(a, key);
    int vb = key_value(b, key);
    if (va != vb) {
        return va > vb ? -1 : 1;
    }
    if (a.crimes != b.crimes) {
        return a.crimes > b.crimes ? -1 : 1;
    }
    if (a.id != b.id) {
        return a.id < b.id ? -1 : 1;
    }
    return 0;
}

static vector<District> sort_nodes(vector<District> nodes, const string &key) {
    int i = 1;
    int n = static_cast<int>(nodes.size());
    while (i < n) {
        District cur = nodes[i];
        int j = i - 1;
        while (j >= 0 && compare_node(nodes[j], cur, key) > 0) {
            nodes[j + 1] = nodes[j];
            j -= 1;
        }
        nodes[j + 1] = cur;
        i += 1;
    }
    return nodes;
}

vector<string> rank_cmd(World &world, const vector<string> &tok) {
    vector<string> lines;
    if (tok.size() != 3) {
        lines.push_back("ERR RANK_ARGS");
        return lines;
    }
    int k = 0;
    string key = tok[2];
    if (!is_key(key)) {
        lines.push_back("ERR RANK_KEY");
        return lines;
    }
    if (!parse_range(tok[1], 1, 64, k)) {
        lines.push_back("ERR RANK_K");
        return lines;
    }
    vector<District> ordered = sort_nodes(world.ordered(), key);
    if (k < static_cast<int>(ordered.size())) {
        ordered.resize(k);
    }
    lines.push_back("RANK " + to_string(ordered.size()));
    int pos = 1;
    for (size_t i = 0; i < ordered.size(); i += 1) {
        const District &node = ordered[i];
        lines.push_back("R " + to_string(pos) + " " + to_string(node.id) + " " +
                        to_string(key_value(node, key)) + " " + to_string(node.crimes));
        pos += 1;
    }
    return lines;
}

}  // namespace urb
