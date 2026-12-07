#include "app.hpp"

long long net_area(App &app, const Layer &layer) {
    long long pattern = pattern_area(layer, app.w, app.h);
    long long blocked = union_area(elems_for_layer(app, layer.id));
    long long value = pattern - blocked;
    if (value < 0) {
        return 0;
    }
    return value;
}

long long layer_score(App &app, const Layer &layer) {
    return (net_area(app, layer) * layer.opacity) / 10000;
}

long long total_net(App &app) {
    long long total = 0;
    for (size_t i = 0; i < app.layers.size(); i++) {
        total += net_area(app, app.layers[i]);
    }
    return total;
}

long long median_score(App &app) {
    vector<long long> scores;
    for (size_t i = 0; i < app.layers.size(); i++) {
        scores.push_back(layer_score(app, app.layers[i]));
    }
    if (scores.empty()) {
        return 0;
    }
    sort(scores.begin(), scores.end());
    size_t n = scores.size();
    size_t mid = n / 2;
    if (n % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

long long hash_feed(long long h, long long value) {
    return (h * 131 + value) % HASH_MOD;
}

long long digest(const App &app) {
    long long h = 7;
    h = hash_feed(h, app.w);
    h = hash_feed(h, app.h);
    for (size_t i = 0; i < app.layers.size(); i++) {
        const Layer &layer = app.layers[i];
        h = hash_feed(h, layer.id);
        h = hash_feed(h, layer.style);
        h = hash_feed(h, layer.color);
        h = hash_feed(h, layer.size);
        h = hash_feed(h, layer.opacity);
        h = hash_feed(h, layer.repeat);
    }
    for (size_t i = 0; i < app.elems.size(); i++) {
        const Elem &elem = app.elems[i];
        h = hash_feed(h, elem.id);
        h = hash_feed(h, elem.layer);
        h = hash_feed(h, elem.x);
        h = hash_feed(h, elem.y);
        h = hash_feed(h, elem.w);
        h = hash_feed(h, elem.h);
    }
    return h;
}

string report_line(App &app) {
    int count = (int)app.layers.size();
    long long area = total_net(app);
    long long mean = 0;
    if (count > 0) {
        mean = area / count;
    }
    string line = "REPORT w=" + to_string(app.w) + " h=" + to_string(app.h);
    line += " layers=" + to_string(count);
    line += " elems=" + to_string(app.elems.size());
    line += " area=" + to_string(area);
    line += " mean=" + to_string(mean);
    line += " median=" + to_string(median_score(app));
    line += " maxw=" + to_string(max_elem_width(app));
    line += " styles=" + to_string(style_count(app));
    line += " digest=" + to_string(digest(app));
    return line;
}

vector<string> handle_report(App &app, const vector<string> &toks) {
    if (toks.size() != 1) {
        return {"ERR SYNTAX"};
    }
    if (!app.active) {
        return {"ERR STATE"};
    }
    return {report_line(app)};
}
