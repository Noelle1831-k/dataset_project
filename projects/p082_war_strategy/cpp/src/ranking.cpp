#include "app.hpp"
using namespace std;

int territory_score(const Territory &territory) {
    return territory.value * 2 + territory.garrison + territory.level * 15;
}

struct RankEntry {
    int score;
    int tid;
};

static bool rank_before(const RankEntry &left, const RankEntry &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.tid < right.tid;
}

vector<string> rank_lines(const Game &game, int limit) {
    vector<string> lines;
    if (limit <= 0 || limit > 64) {
        lines.push_back(error_line("BAD_K"));
        return lines;
    }
    vector<RankEntry> scored;
    for (int index = 1; index <= game.n; index += 1) {
        RankEntry entry;
        entry.score = territory_score(game.terr[index - 1]);
        entry.tid = index;
        scored.push_back(entry);
    }
    sort(scored.begin(), scored.end(), rank_before);
    int bound = limit;
    if (bound > (int)scored.size()) {
        bound = (int)scored.size();
    }
    for (int position = 0; position < bound; position += 1) {
        const RankEntry &entry = scored[position];
        lines.push_back("RANK " + to_string(position + 1) + " " + to_string(entry.tid) + " " + to_string(entry.score));
    }
    return lines;
}
