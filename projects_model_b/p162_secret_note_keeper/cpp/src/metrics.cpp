#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace metrics {

Summary summary(const vector<Note> &notes) {
    vector<int> values;
    values.reserve(notes.size());
    for (const Note &note : notes) values.push_back(note.priority);
    sort(values.begin(), values.end());
    const int count = static_cast<int>(values.size());
    i64 total = 0;
    for (const int value : values) total += value;
    int median = 0;
    if (count % 2 == 1) {
        median = values[static_cast<size_t>(count / 2)];
    } else {
        const int middle = count / 2;
        median = (values[static_cast<size_t>(middle - 1)] +
                  values[static_cast<size_t>(middle)]) / 2;
    }
    const int low = values.front();
    const int high = values.back();
    return Summary{count, total / count, median, low, high, high - low};
}

string render_stats(const vector<Note> &notes) {
    if (notes.empty()) {
        return "STATS count=0 avg=0 median=0 min=0 max=0 spread=0";
    }
    const Summary stats = summary(notes);
    return "STATS count=" + to_string(stats.count) +
           " avg=" + to_string(stats.mean) +
           " median=" + to_string(stats.median) +
           " min=" + to_string(stats.low) +
           " max=" + to_string(stats.high) +
           " spread=" + to_string(stats.spread);
}

string render_note(const Note &note) {
    const string text = domain::cipher_body(note.body);
    const i64 checksum = domain::cipher_checksum(note.body);
    return "NOTE id=" + to_string(note.id) + " notebook=" + note.notebook +
           " title=" + note.title + " priority=" + to_string(note.priority) +
           " rev=" + to_string(note.rev) + " body=" + text +
           " checksum=" + to_string(checksum);
}

string render_list_note(const Note &note) {
    return "NOTE id=" + to_string(note.id) + " notebook=" + note.notebook +
           " title=" + note.title + " priority=" + to_string(note.priority) +
           " rev=" + to_string(note.rev);
}

string render_rank(int rank, const Note &note) {
    return "RANK rank=" + to_string(rank) + " id=" + to_string(note.id) +
           " priority=" + to_string(note.priority) + " title=" + note.title;
}

vector<string> build_report(const vector<Note> &notes,
                            const vector<Note> &shown) {
    vector<string> lines{render_stats(notes)};
    if (notes.empty()) {
        lines.push_back("NONE count=0");
        return lines;
    }
    for (size_t index = 0; index < shown.size(); ++index) {
        lines.push_back(render_rank(static_cast<int>(index + 1), shown[index]));
    }
    return lines;
}

}  // namespace metrics
}  // namespace engine
