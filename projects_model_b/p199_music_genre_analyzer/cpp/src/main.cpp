#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string errorLine(Status status) {
    if (status == Status::Range) {
        return "ERR RANGE";
    }
    if (status == Status::Duplicate) {
        return "ERR DUP_ID";
    }
    if (status == Status::NotFound) {
        return "ERR NOT_FOUND";
    }
    if (status == Status::Empty) {
        return "ERR EMPTY";
    }
    return "ERR ARG";
}

bool readField(const vector<Pair> &pairs, const string &key, i64 &value) {
    const string *text = findValue(pairs, key);
    return text != nullptr && parseInteger(*text, value);
}

string handleFilter(Registry &registry, const vector<Pair> &pairs) {
    if (!subsetKeys(pairs, {"genre", "min_confidence", "max_confidence", "min_energy",
                            "max_energy", "max_tempo", "sort", "order", "limit"})) {
        return "ERR ARG";
    }
    FilterSpec spec;
    const string *genre = findValue(pairs, "genre");
    if (genre != nullptr) {
        if (!genreValid(*genre)) {
            return "ERR ARG";
        }
        spec.has_genre = true;
        spec.genre = *genre;
    }
    auto applyBound = [&pairs](const char *key, bool &flag, i64 &slot) -> string {
        const string *text = findValue(pairs, key);
        if (text == nullptr) {
            return "";
        }
        i64 value = 0;
        if (!parseInteger(*text, value)) {
            return "ERR SYNTAX";
        }
        const string name(key);
        bool bad = (name.find("energy") != string::npos && (value < 0 || value > 100)) ||
                   (name.find("confidence") != string::npos && (value < 0 || value > 10000)) ||
                   (name.find("tempo") != string::npos && (value < 40 || value > 300));
        if (bad) {
            return "ERR RANGE";
        }
        flag = true;
        slot = value;
        return "";
    };
    const string bound_error =
        applyBound("min_confidence", spec.has_min_confidence, spec.min_confidence) +
        applyBound("max_confidence", spec.has_max_confidence, spec.max_confidence) +
        applyBound("min_energy", spec.has_min_energy, spec.min_energy) +
        applyBound("max_energy", spec.has_max_energy, spec.max_energy) +
        applyBound("max_tempo", spec.has_max_tempo, spec.max_tempo);
    if (!bound_error.empty()) {
        return bound_error;
    }
    if (spec.has_min_confidence && spec.has_max_confidence && spec.min_confidence > spec.max_confidence) {
        return "ERR ARG";
    }
    if (spec.has_min_energy && spec.has_max_energy && spec.min_energy > spec.max_energy) {
        return "ERR ARG";
    }
    const string *sort = findValue(pairs, "sort");
    const string *order = findValue(pairs, "order");
    const string *limit = findValue(pairs, "limit");
    if (sort != nullptr) {
        spec.sort_field = *sort;
    }
    if (order != nullptr) {
        spec.direction = *order;
    }
    if (spec.sort_field != "id" && spec.sort_field != "confidence" &&
        spec.sort_field != "energy" && spec.sort_field != "tempo") {
        return "ERR ARG";
    }
    if (spec.direction != "asc" && spec.direction != "desc") {
        return "ERR ARG";
    }
    if (limit != nullptr) {
        i64 value = 0;
        if (!parseInteger(*limit, value)) {
            return "ERR SYNTAX";
        }
        if (value < 1 || value > 100) {
            return "ERR RANGE";
        }
        spec.has_limit = true;
        spec.limit = value;
    }
    FilterSpec full = spec;
    full.has_limit = false;
    const auto all = registry.all();
    const auto matched = filterTracks(all, full);
    const auto shown = filterTracks(all, spec);
    const Summary summary = summarize(matched);
    string output = "FILTER count=" + to_string(summary.count) +
                    " mean_confidence=" + to_string(summary.mean_confidence) +
                    " median_confidence=" + to_string(summary.median_confidence);
    for (const auto &track : shown) {
        output += "\nROW " + track.id + " " + track.genre + " " + to_string(track.confidence) +
                  " " + to_string(track.energy) + " " + to_string(track.tempo);
    }
    return output;
}

string handleLeaderboard(Registry &registry, const vector<Pair> &pairs) {
    if (!subsetKeys(pairs, {"metric", "genre", "limit"})) {
        return "ERR ARG";
    }
    string metric = "confidence";
    const string *metric_text = findValue(pairs, "metric");
    if (metric_text != nullptr) {
        metric = *metric_text;
    }
    if (metric != "confidence" && metric != "energy" && metric != "tempo") {
        return "ERR ARG";
    }
    const string *genre = findValue(pairs, "genre");
    if (genre != nullptr && !genreValid(*genre)) {
        return "ERR ARG";
    }
    i64 limit = 5;
    const string *limit_text = findValue(pairs, "limit");
    if (limit_text != nullptr) {
        if (!parseInteger(*limit_text, limit)) {
            return "ERR SYNTAX";
        }
        if (limit < 1 || limit > 100) {
            return "ERR RANGE";
        }
    }
    const auto ranked = rankTracks(registry.all(), metric, genre == nullptr ? "" : *genre,
                                   genre != nullptr, limit);
    vector<i64> values;
    for (const auto &track : ranked.eligible) {
        values.push_back(metric == "energy" ? track.energy : metric == "tempo" ? track.tempo : track.confidence);
    }
    string output = "LEADERBOARD count=" + to_string(ranked.eligible.size()) +
                    " mean=" + to_string(meanInt(values)) +
                    " median=" + to_string(lowerMedian(values));
    for (size_t index = 0; index < ranked.top.size(); ++index) {
        const Track &track = ranked.top[index];
        i64 value = metric == "energy" ? track.energy : metric == "tempo" ? track.tempo : track.confidence;
        output += "\nRANK " + to_string(index + 1) + " " + track.id + " " + to_string(value);
    }
    return output;
}

string handleInspect(Registry &registry, const vector<Pair> &pairs) {
    if (exactKeys(pairs, {"summary"}) && *findValue(pairs, "summary") == "1") {
        return renderSummary(summarize(registry.all()));
    }
    if (exactKeys(pairs, {"id"}) && validId(*findValue(pairs, "id"))) {
        Track track;
        if (!registry.get(*findValue(pairs, "id"), track)) {
            return "ERR NOT_FOUND";
        }
        return renderTrack(track);
    }
    return "ERR ARG";
}

bool runOne(OperationEngine &operations, Registry &registry, const string &command,
            const vector<Pair> &pairs, string &output, bool &stop) {
    stop = false;
    if (command == "EXIT" || command == "QUIT") {
        if (!pairs.empty()) {
            output = "ERR ARG";
            return true;
        }
        stop = true;
        return true;
    }
    if (command == "REGISTER") {
        if (!exactKeys(pairs, {"id", "genre", "confidence", "energy", "tempo"})) {
            output = "ERR ARG";
            return true;
        }
        const string &id = *findValue(pairs, "id");
        const string &genre = *findValue(pairs, "genre");
        if (!validId(id) || !genreValid(genre)) {
            output = "ERR ARG";
            return true;
        }
        i64 confidence = 0;
        i64 energy = 0;
        i64 tempo = 0;
        if (!readField(pairs, "confidence", confidence) || !readField(pairs, "energy", energy) ||
            !readField(pairs, "tempo", tempo)) {
            output = "ERR SYNTAX";
            return true;
        }
        string line;
        Status status = operations.registerTrack(id, genre, confidence, energy, tempo, line);
        output = status == Status::Ok ? line : errorLine(status);
        return true;
    }
    if (command == "UPDATE") {
        const string *id_text = findValue(pairs, "id");
        if (id_text == nullptr || pairs.size() < 2 || !validId(*id_text)) {
            output = "ERR ARG";
            return true;
        }
        if (!subsetKeys(pairs, {"id", "confidence", "energy", "tempo"})) {
            output = "ERR ARG";
            return true;
        }
        map<string, i64> changes;
        for (const string &key : {"confidence", "energy", "tempo"}) {
            const string *text = findValue(pairs, key);
            if (text != nullptr) {
                i64 value = 0;
                if (!parseInteger(*text, value)) {
                    output = "ERR SYNTAX";
                    return true;
                }
                changes[key] = value;
            }
        }
        string line;
        Status status = operations.updateTrack(*id_text, changes, line);
        output = status == Status::Ok ? line : errorLine(status);
        return true;
    }
    if (command == "REMOVE") {
        if (!exactKeys(pairs, {"id"}) || !validId(*findValue(pairs, "id"))) {
            output = "ERR ARG";
            return true;
        }
        string line;
        Status status = operations.removeTrack(*findValue(pairs, "id"), line);
        output = status == Status::Ok ? line : errorLine(status);
        return true;
    }
    if (command == "ROLLBACK") {
        if (!pairs.empty()) {
            output = "ERR ARG";
            return true;
        }
        string line;
        Status status = operations.rollback(line);
        output = status == Status::Ok ? line : errorLine(status);
        return true;
    }
    if (command == "FILTER") {
        output = handleFilter(registry, pairs);
        return true;
    }
    if (command == "LEADERBOARD") {
        output = handleLeaderboard(registry, pairs);
        return true;
    }
    if (command == "INSPECT") {
        output = handleInspect(registry, pairs);
        return true;
    }
    output = "ERR SYNTAX";
    return true;
}

} // namespace

int engine::runCli(istream &input, ostream &output) {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(input, line)) {
        ParsedLine parsed;
        if (parseLine(line, parsed) != Status::Ok) {
            output << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.command.empty()) {
            continue;
        }
        string result;
        bool stop = false;
        runOne(operations, registry, parsed.command, parsed.pairs, result, stop);
        if (!result.empty()) {
            output << result << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

int main() {
    return engine::runCli(cin, cout);
}
