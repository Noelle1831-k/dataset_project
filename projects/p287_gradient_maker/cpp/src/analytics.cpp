#include "app.hpp"

using namespace std;

string hex_of(int r, int g, int b) {
    const string digits = "0123456789ABCDEF";
    int parts[3];
    parts[0] = r;
    parts[1] = g;
    parts[2] = b;
    string out;
    for (int k = 0; k < 3; k += 1) {
        int v = parts[k];
        out.push_back(digits[(size_t)(v / 16)]);
        out.push_back(digits[(size_t)(v % 16)]);
    }
    return out;
}

int lerp_channel(int a, int b, int num, int den) {
    int delta = (b - a) * num;
    if (delta >= 0) {
        return a + delta / den;
    }
    return a - (-delta) / den;
}

vector<string> sample_lines(const Gradient &g, int n) {
    vector<Stop> stops = sorted_stops(g);
    vector<string> out;
    out.push_back("SAMPLES " + to_string(n));
    for (int i = 0; i < n; i += 1) {
        int pos = (i * 100) / (n - 1);
        int r = 0;
        int gg = 0;
        int b = 0;
        if (pos <= stops[0].pos) {
            r = stops[0].r;
            gg = stops[0].g;
            b = stops[0].b;
        } else if (pos >= stops.back().pos) {
            r = stops.back().r;
            gg = stops.back().g;
            b = stops.back().b;
        } else {
            int idx = coverage_index(stops, pos);
            const Stop &left = stops[(size_t)idx];
            const Stop &right = stops[(size_t)(idx + 1)];
            int den = right.pos - left.pos;
            int num = pos - left.pos;
            r = lerp_channel(left.r, right.r, num, den);
            gg = lerp_channel(left.g, right.g, num, den);
            b = lerp_channel(left.b, right.b, num, den);
        }
        out.push_back(to_string(pos) + " " + hex_of(r, gg, b));
    }
    return out;
}

vector<string> handle_sample(const Store &store, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    string gid = args[0];
    int n = 0;
    if (!valid_id(gid)) {
        out.push_back("ERR ID");
        return out;
    }
    const Gradient *g = find_gradient(store, gid);
    if (g == nullptr) {
        out.push_back("ERR NOID");
        return out;
    }
    if (!parse_int(args[1], n) || !in_range(n, 2, 64)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (stop_count(*g) == 0) {
        out.push_back("ERR EMPTY");
        return out;
    }
    return sample_lines(*g, n);
}

vector<string> stats_lines(const Store &store) {
    int count = 0;
    int linear = 0;
    int radial = 0;
    int maxstops = 0;
    int op_total = 0;
    int lum_total = 0;
    int dark = 0;
    vector<int> spans;
    vector<string> ids = sorted_ids(store);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Gradient *g = find_gradient(store, ids[i]);
        if (g == nullptr) {
            continue;
        }
        count += 1;
        if (g->gtype == "linear") {
            linear += 1;
        } else {
            radial += 1;
        }
        int sc = stop_count(*g);
        if (sc > maxstops) {
            maxstops = sc;
        }
        op_total += g->opacity;
        int ml = mean_lum(*g);
        lum_total += ml;
        if (ml < DARK_LIMIT) {
            dark += 1;
        }
        spans.push_back(span_width(*g));
    }
    int bright = count - dark;
    int meanop = count > 0 ? op_total / count : 0;
    int meanlum = count > 0 ? lum_total / count : 0;
    sort(spans.begin(), spans.end());
    int median = 0;
    if (!spans.empty()) {
        median = spans[(size_t)(((int)spans.size() - 1) / 2)];
    }
    int stops_total = filtered_stop_total(store, "all");
    string line = "STATS count=" + to_string(count);
    line += " linear=" + to_string(linear);
    line += " radial=" + to_string(radial);
    line += " stops=" + to_string(stops_total);
    line += " meanop=" + to_string(meanop);
    line += " medianspan=" + to_string(median);
    line += " maxstops=" + to_string(maxstops);
    line += " meanlum=" + to_string(meanlum);
    line += " dark=" + to_string(dark);
    line += " bright=" + to_string(bright);
    vector<string> out;
    out.push_back(line);
    return out;
}
