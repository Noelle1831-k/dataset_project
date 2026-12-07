#include "common.hpp"
using namespace std;
using namespace engine;

ReportData engine::statistics(const Texture& texture) {
    vector<int> ordered = texture.grid;
    sort(ordered.begin(), ordered.end());
    ReportData data;
    data.count = static_cast<int>(ordered.size());
    for (int value : ordered) data.total += value;
    data.minimum = ordered.front();
    data.maximum = ordered.back();
    data.meanBp = data.total * 100 / data.count;
    if (data.count % 2 == 0) {
        data.median = (ordered[data.count / 2 - 1] + ordered[data.count / 2]) / 2;
    } else {
        data.median = ordered[data.count / 2];
    }
    int p90Index = (90 * data.count + 99) / 100 - 1;
    p90Index = max(0, min(data.count - 1, p90Index));
    data.p90 = ordered[static_cast<std::size_t>(p90Index)];
    data.edge = edgeError(texture);
    data.checksum = checksum(texture);
    data.bands = histogram(texture);
    return data;
}

vector<string> engine::reportLines(const Texture& texture, int historyDepth) {
    ReportData data = statistics(texture);
    string bands = to_string(data.bands[0]) + " " + to_string(data.bands[1]) + " "
        + to_string(data.bands[2]) + " " + to_string(data.bands[3]);
    return {"REPORT " + texture.ident,
        "SIZE " + to_string(texture.width) + " " + to_string(texture.height),
        "MIN " + to_string(data.minimum), "MAX " + to_string(data.maximum),
        "MEAN_BP " + to_string(data.meanBp), "MEDIAN " + to_string(data.median),
        "P90 " + to_string(data.p90), "EDGE_ERR " + to_string(data.edge),
        "SUM " + to_string(data.total), "CHECKSUM " + to_string(data.checksum),
        "BANDS " + bands, "HISTORY " + to_string(historyDepth), "END"};
}

vector<string> engine::leaderboardLines(vector<Texture*> textures, const string& metric, int limit) {
    vector<LeaderRow> rows = leaderboard(std::move(textures), metric, limit);
    vector<string> output{"LEADERBOARD " + metric + " " + to_string(rows.size())};
    int rank = 1;
    for (const LeaderRow& row : rows) {
        output.push_back(to_string(rank) + " " + row.ident + " " + to_string(row.value));
        ++rank;
    }
    output.push_back("END");
    return output;
}
