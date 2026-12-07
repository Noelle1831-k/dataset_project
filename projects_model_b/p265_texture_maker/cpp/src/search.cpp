#include "common.hpp"
using namespace std;
using namespace engine;

vector<int> engine::histogram(const Texture& texture) {
    vector<int> bands(4, 0);
    for (int value : texture.grid) bands[static_cast<std::size_t>(value / 64)] += 1;
    return bands;
}

i64 engine::metricValue(const Texture& texture, const string& metric) {
    i64 total = 0;
    int maximum = 0;
    for (int value : texture.grid) {
        total += value;
        maximum = max(maximum, value);
    }
    if (metric == "mean") return total * 100 / static_cast<i64>(texture.grid.size());
    if (metric == "max") return maximum;
    if (metric == "edge") return edgeError(texture);
    if (metric == "area") return static_cast<i64>(texture.width) * texture.height;
    return checksum(texture);
}

string engine::parseMetric(const string& text) {
    string value = text;
    transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    if (value != "mean" && value != "max" && value != "edge" && value != "area" && value != "checksum") {
        throw ProtocolError{Status::BadArg};
    }
    return value;
}

vector<LeaderRow> engine::leaderboard(vector<Texture*> textures, const string& metric, int limit) {
    vector<LeaderRow> rows;
    for (Texture* texture : textures) rows.push_back(LeaderRow{metricValue(*texture, metric), texture->ident});
    sort(rows.begin(), rows.end(), [](const LeaderRow& left, const LeaderRow& right) {
        if (left.value != right.value) return left.value > right.value;
        return left.ident < right.ident;
    });
    if (static_cast<int>(rows.size()) > limit) rows.resize(static_cast<std::size_t>(limit));
    return rows;
}
