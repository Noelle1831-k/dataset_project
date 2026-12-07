#include "app.hpp"

#include <string>

static std::string lower_text(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = static_cast<char>(result[i] - 'A' + 'a');
        }
    }
    return result;
}

std::string cmd_query(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    const std::string &song_id = args[0];
    if (!is_identifier(song_id)) {
        return "ERR ID";
    }
    int low = 0;
    int high = 0;
    if (!parse_int_strict(args[2], low) || !parse_int_strict(args[3], high)) {
        return "ERR TYPE";
    }
    if (!in_range(low, 1, 2147483647) || !in_range(high, low, 2147483647)) {
        return "ERR RANGE";
    }
    std::string wanted = lower_text(args[1]);
    if (wanted != "any" && quality_index(wanted) < 0) {
        return "ERR QUALITY";
    }
    Song *song = find_song(store, song_id);
    if (song == nullptr) {
        return "ERR NO_SONG";
    }
    std::vector<ChordRow> rows = ordered_chords(*song);
    std::string result;
    int count = 0;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const ChordRow &row = rows[i];
        if (row.position < low || row.position > high) {
            continue;
        }
        if (wanted != "any" && row.chord.quality != wanted) {
            continue;
        }
        if (count > 0) {
            result += "\n";
        }
        result += "Q " + std::to_string(row.position) + " "
            + std::to_string(row.start) + " " + std::to_string(row.chord.root)
            + " " + row.chord.quality + " " + std::to_string(row.chord.beats);
        count += 1;
    }
    if (count > 0) {
        result += "\n";
    }
    result += "QEND " + std::to_string(count);
    return result;
}
