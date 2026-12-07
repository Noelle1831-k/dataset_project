#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<i64> barsValues(const vector<Track> &tracks) {
    vector<i64> values;
    values.reserve(tracks.size());
    for (const Track &track : tracks) {
        values.push_back(track.bars);
    }
    sort(values.begin(), values.end());
    return values;
}

vector<i64> tempoValues(const vector<Track> &tracks) {
    vector<i64> values;
    values.reserve(tracks.size());
    for (const Track &track : tracks) {
        values.push_back(track.tempo);
    }
    sort(values.begin(), values.end());
    return values;
}

i64 meanScore(const vector<Track> &tracks) {
    i64 total = 0;
    for (const Track &track : tracks) {
        total += trackScore(track);
    }
    if (tracks.empty()) {
        return 0;
    }
    return total / static_cast<i64>(tracks.size());
}

i64 medianBars(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    return values[(values.size() - 1) / 2];
}

i64 p90Tempo(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    const i64 count = static_cast<i64>(values.size());
    i64 index = (9 * count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return values[static_cast<size_t>(index)];
}

i64 outlierCount(const vector<Track> &tracks, i64 mean) {
    i64 count = 0;
    for (const Track &track : tracks) {
        const i64 score = trackScore(track);
        if (score * 2 < mean || score > mean * 2) {
            ++count;
        }
    }
    return count;
}

i64 harmonyBps(const vector<Track> &tracks) {
    if (tracks.empty()) {
        return 0;
    }
    i64 inWindow = 0;
    for (const Track &track : tracks) {
        if (inHarmonyWindow(track)) {
            ++inWindow;
        }
    }
    return (inWindow * 10000) / static_cast<i64>(tracks.size());
}

string renderRow(const Track &track) {
    return "ROW id=" + track.id + " instrument=" + track.instrument +
           " tempo=" + to_string(track.tempo) + " bars=" + to_string(track.bars) +
           " level=" + to_string(track.level) + " score=" + to_string(trackScore(track));
}

vector<string> renderRows(const vector<Track> &tracks) {
    vector<string> lines;
    lines.reserve(tracks.size());
    for (const Track &track : tracks) {
        lines.push_back(renderRow(track));
    }
    return lines;
}

string renderTrack(const Track &track) {
    return "TRACK id=" + track.id + " member=" + track.member +
           " instrument=" + track.instrument + " tempo=" + to_string(track.tempo) +
           " bars=" + to_string(track.bars) + " level=" + to_string(track.level) +
           " score=" + to_string(trackScore(track));
}

string renderRank(i64 rank, const Track &track) {
    return "RANK " + to_string(rank) + " " + track.id +
           " score=" + to_string(trackScore(track));
}

Outcome renderReport(const Registry &registry, const JournalLog &journal) {
    Outcome outcome;
    const vector<Track> tracks = registry.allTracks();
    if (tracks.empty()) {
        outcome.status = Status::Empty;
        return outcome;
    }
    const i64 mean = meanScore(tracks);
    outcome.lines.push_back(
        "REPORT count=" + to_string(static_cast<i64>(tracks.size())) +
        " mean=" + to_string(mean) +
        " median_bars=" + to_string(medianBars(barsValues(tracks))) +
        " p90_tempo=" + to_string(p90Tempo(tempoValues(tracks))) +
        " outliers=" + to_string(outlierCount(tracks, mean)) +
        " harmony=" + to_string(harmonyBps(tracks)) +
        " instruments=" + to_string(static_cast<i64>(registry.distinctInstruments())) +
        " journal=" + to_string(static_cast<i64>(journal.depth())) +
        " revisions=" + to_string(journal.revisions()));
    return outcome;
}

vector<string> renderFilter(const vector<Track> &rows) {
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(static_cast<i64>(rows.size())));
    for (const string &row : renderRows(rows)) {
        lines.push_back(row);
    }
    return lines;
}

vector<string> renderLeaderboard(const vector<Track> &rows) {
    vector<string> lines;
    lines.push_back("LEADERBOARD count=" + to_string(static_cast<i64>(rows.size())));
    i64 rank = 1;
    for (const Track &track : rows) {
        lines.push_back(renderRank(rank, track));
        ++rank;
    }
    return lines;
}

}  // namespace engine
