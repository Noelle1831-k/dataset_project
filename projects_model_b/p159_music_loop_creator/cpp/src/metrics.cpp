#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
vector<string> met_filter(const vector<const Loop *> &loops) {
    vector<string> lines;
    for (const Loop *loop : loops) {
        lines.push_back("LOOP " + loop->id + " instrument=" + loop->instrument +
                        " tempo=" + to_string(loop->tempo) +
                        " steps=" + to_string(loop->steps) +
                        " hits=" + to_string(dom_hits(*loop)) +
                        " density_bp=" + to_string(dom_density(*loop)) +
                        " energy=" + to_string(dom_energy(*loop)));
    }
    lines.push_back("TOTAL " + to_string(loops.size()));
    return lines;
}

vector<string> met_detail(const Loop &loop) {
    vector<string> lines;
    lines.push_back("REPORT " + loop.id + " instrument=" + loop.instrument +
                    " tempo=" + to_string(loop.tempo) +
                    " steps=" + to_string(loop.steps) +
                    " hits=" + to_string(dom_hits(loop)) +
                    " density_bp=" + to_string(dom_density(loop)) +
                    " energy=" + to_string(dom_energy(loop)));
    i64 weighted = 0;
    i64 peak = 0;
    int low = 128;
    int high = -1;
    for (size_t step = 0; step < loop.notes.size(); ++step) {
        const int note = loop.notes[step];
        if (note < 0) {
            continue;
        }
        const int vel = loop.vels[step];
        weighted += static_cast<i64>(note) * vel;
        peak = max(peak, static_cast<i64>(vel));
        low = min(low, note);
        high = max(high, note);
        lines.push_back("CELL " + to_string(step) + " note=" + to_string(note) +
                        " vel=" + to_string(vel));
    }
    const i64 energy = dom_energy(loop);
    const i64 mean_note = energy == 0 ? 0 : weighted / energy;
    const i64 span = high >= 0 ? high - low : 0;
    lines.push_back("STATS mean_note=" + to_string(mean_note) +
                    " peak=" + to_string(peak) + " span=" + to_string(span));
    lines.push_back("END " + loop.id);
    return lines;
}

vector<string> met_aggregate(const Context &context) {
    const vector<const Loop *> loops = reg_all(context);
    const i64 count = static_cast<i64>(loops.size());
    i64 total_hits = 0;
    i64 tempo_sum = 0;
    i64 density_sum = 0;
    vector<int> tempos;
    for (const Loop *loop : loops) {
        total_hits += dom_hits(*loop);
        tempo_sum += loop->tempo;
        density_sum += dom_density(*loop);
        tempos.push_back(loop->tempo);
    }
    const i64 avg_tempo = count == 0 ? 0 : tempo_sum / count;
    const i64 avg_density = count == 0 ? 0 : density_sum / count;
    sort(tempos.begin(), tempos.end());
    i64 median = 0;
    if (!tempos.empty()) {
        const size_t middle = tempos.size() / 2;
        median = tempos.size() % 2 == 1
                     ? tempos[middle]
                     : (static_cast<i64>(tempos[middle - 1]) + tempos[middle]) / 2;
    }
    vector<const Loop *> ranked = loops;
    sort(ranked.begin(), ranked.end(), [](const Loop *left, const Loop *right) {
        if (dom_energy(*left) != dom_energy(*right)) {
            return dom_energy(*left) > dom_energy(*right);
        }
        return left->id < right->id;
    });
    const string top_id = ranked.empty() ? "-" : ranked.front()->id;
    const i64 top_energy = ranked.empty() ? 0 : dom_energy(*ranked.front());
    vector<string> lines;
    lines.push_back("REPORT loops=" + to_string(count) +
                    " hits=" + to_string(total_hits) +
                    " avg_tempo=" + to_string(avg_tempo) +
                    " median_tempo=" + to_string(median) +
                    " avg_density_bp=" + to_string(avg_density));
    lines.push_back("TOP_ENERGY " + top_id + " " + to_string(top_energy));
    return lines;
}

string met_join(const vector<string> &lines) {
    string text;
    for (size_t index = 0; index < lines.size(); ++index) {
        if (index != 0) {
            text.push_back('\n');
        }
        text += lines[index];
    }
    return text;
}
}  // namespace engine
