#include "app.hpp"

#include <iostream>
#include <sstream>

using namespace std;

static vector<string> runPredict(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    int trackId = 0;
    if (!parseId(args[0], trackId)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    Track *track = store.get(trackId);
    if (track == NULL) {
        lines.push_back("ERR NOT_FOUND");
        return lines;
    }
    Prediction prediction = classify(*track);
    lines.push_back("PREDICT " + to_string(trackId) + " " + prediction.genre + " " +
                    to_string(prediction.confidence) + " " +
                    to_string(prediction.runner) + " " +
                    to_string(prediction.margin));
    return lines;
}

static vector<string> runRank(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 2) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    string genreText = args[0];
    for (size_t i = 0; i < genreText.size(); i += 1) {
        genreText[i] = static_cast<char>(tolower(genreText[i]));
    }
    if (genreText != "all") {
        string canonical = "";
        if (!parseGenre(genreText, canonical)) {
            lines.push_back("ERR GENRE");
            return lines;
        }
        genreText = canonical;
    } else {
        genreText = "ALL";
    }
    int limit = 0;
    if (!parseField(args[1], 1, 100, limit)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<QueryItem> rows = ranked(store, genreText, limit);
    lines.push_back("RANK " + to_string(rows.size()) + " " + genreText);
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back("R " + to_string(i + 1) + " " + to_string(rows[i].track.id) +
                        " " + rows[i].prediction.genre + " " +
                        to_string(rows[i].prediction.confidence));
    }
    return lines;
}

vector<string> handleCommand(Store &store, History &history,
                             const vector<string> &tokens) {
    vector<string> lines;
    string name = commandName(tokens);
    if (name.empty()) {
        lines.push_back("ERR UNKNOWN");
        return lines;
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (name == "ADD") {
        Track track;
        string error;
        if (!addTrack(store, history, args, track, error)) {
            lines.push_back(error);
        } else {
            Prediction prediction = classify(track);
            lines.push_back("OK ADD " + to_string(track.id) + " " + prediction.genre +
                            " " + to_string(prediction.confidence));
        }
    } else if (name == "UPDATE") {
        Track track;
        string error;
        if (!updateTrack(store, history, args, track, error)) {
            lines.push_back(error);
        } else {
            Prediction prediction = classify(track);
            lines.push_back("OK UPDATE " + to_string(track.id) + " " +
                            prediction.genre + " " + to_string(prediction.confidence));
        }
    } else if (name == "DEL") {
        int trackId = 0;
        string error;
        if (!deleteTrack(store, history, args, trackId, error)) {
            lines.push_back(error);
        } else {
            lines.push_back("OK DEL " + to_string(trackId));
        }
    } else if (name == "UNDO") {
        if (args.size() != 0) {
            lines.push_back("ERR ARGS");
        } else {
            string op;
            int trackId = 0;
            if (!history.undo(store, op, trackId)) {
                lines.push_back("ERR EMPTY_HISTORY");
            } else {
                lines.push_back("OK UNDO " + op + " " + to_string(trackId));
            }
        }
    } else if (name == "PREDICT") {
        lines = runPredict(store, args);
    } else if (name == "RANK") {
        lines = runRank(store, args);
    } else if (name == "STATS") {
        if (args.size() != 0) {
            lines.push_back("ERR ARGS");
        } else {
            lines.push_back(formatStats(computeStats(store)));
        }
    }
    return lines;
}

int runEngine() {
    Store store;
    History history;
    string rawLine;
    while (getline(cin, rawLine)) {
        vector<string> tokens;
        if (!tokenizeLine(rawLine, tokens)) {
            continue;
        }
        string first = tokens[0];
        for (size_t i = 0; i < first.size(); i += 1) {
            first[i] = static_cast<char>(toupper(first[i]));
        }
        if (first == "QUIT") {
            break;
        }
        vector<string> replies = handleCommand(store, history, tokens);
        for (size_t i = 0; i < replies.size(); i += 1) {
            cout << replies[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return runEngine();
}
