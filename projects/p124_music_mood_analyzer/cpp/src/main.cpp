#include "app.hpp"

class Engine {
public:
    Store store;
    History history;
    bool quitting;

    Engine() : store(), history(), quitting(false) {
    }

    void emit(const std::vector<std::string> &lines) {
        for (std::size_t index = 0; index < lines.size(); index += 1) {
            std::cout << lines[index] << "\n";
        }
    }

    void dispatch(const std::vector<std::string> &tokens) {
        std::string cmd = upperCase(tokens[0]);
        std::vector<std::string> rest(tokens.begin() + 1, tokens.end());
        if (cmd == "QUIT") {
            std::cout << "OK BYE\n";
            quitting = true;
            return;
        }
        if (cmd == "ADD") {
            handleAdd(rest, "ADD");
        } else if (cmd == "SET") {
            handleAdd(rest, "SET");
        } else if (cmd == "DEL") {
            handleDel(rest);
        } else if (cmd == "UNDO") {
            handleUndo(rest);
        } else if (cmd == "SHOW") {
            handleShow(rest);
        } else if (cmd == "LIST") {
            handleList(rest);
        } else if (cmd == "RANK") {
            handleRank(rest);
        } else if (cmd == "STAT") {
            handleStat(rest);
        } else if (cmd == "HELP") {
            handleHelp(rest);
        } else {
            std::cout << "ERR UNKNOWN_CMD\n";
        }
    }

    void handleAdd(const std::vector<std::string> &rest, const std::string &label) {
        std::vector<std::string> full;
        full.push_back(label);
        for (std::size_t index = 0; index < rest.size(); index += 1) {
            full.push_back(rest[index]);
        }
        Track parsed;
        std::string err = "";
        if (!validateTrackArgs(full, parsed, err)) {
            std::cout << "ERR " << err << "\n";
            return;
        }
        std::vector<int> features = parsed.features();
        Track out;
        bool ok = false;
        if (label == "ADD") {
            ok = addTrack(store, history, parsed.id, features, out);
        } else {
            ok = setTrack(store, history, parsed.id, features, out);
        }
        if (!ok) {
            std::cout << "ERR " << (label == "ADD" ? "DUP_ID" : "NO_ID") << "\n";
            return;
        }
        std::cout << "OK " << label << " " << out.id << " " << out.mood << " "
                  << out.score << "\n";
    }

    void handleDel(const std::vector<std::string> &rest) {
        if (rest.size() != 1) {
            std::cout << "ERR ARG_COUNT\n";
            return;
        }
        if (!validId(rest[0])) {
            std::cout << "ERR BAD_ID\n";
            return;
        }
        if (!deleteTrack(store, history, rest[0])) {
            std::cout << "ERR NO_ID\n";
            return;
        }
        std::cout << "OK DEL " << rest[0] << "\n";
    }

    void handleUndo(const std::vector<std::string> &rest) {
        if (!rest.empty()) {
            std::cout << "ERR ARG_COUNT\n";
            return;
        }
        HistoryEntry entry;
        if (!history.pop(entry)) {
            std::cout << "ERR EMPTY_HISTORY\n";
            return;
        }
        applySnapshot(store, entry);
        std::cout << "OK UNDO " << entry.op << " " << entry.trackId << "\n";
    }

    void handleShow(const std::vector<std::string> &rest) {
        if (rest.size() != 1) {
            std::cout << "ERR ARG_COUNT\n";
            return;
        }
        if (!validId(rest[0])) {
            std::cout << "ERR BAD_ID\n";
            return;
        }
        const Track *track = store.get(rest[0]);
        if (track == NULL) {
            std::cout << "ERR NO_ID\n";
            return;
        }
        std::cout << formatShow(*track) << "\n";
    }

    void handleList(const std::vector<std::string> &rest) {
        if (rest.size() > 1) {
            std::cout << "ERR ARG_COUNT\n";
            return;
        }
        std::string mood = "";
        bool useMood = false;
        if (rest.size() == 1) {
            if (!resolveMood(rest[0], mood)) {
                std::cout << "ERR BAD_MOOD\n";
                return;
            }
            useMood = true;
        }
        std::vector<std::string> lines = formatList(store, mood, useMood);
        emit(lines);
    }

    void handleRank(const std::vector<std::string> &rest) {
        if (rest.size() < 1 || rest.size() > 2) {
            std::cout << "ERR ARG_COUNT\n";
            return;
        }
        int k = 0;
        if (!parseInt(rest[0], k) || k < 1) {
            std::cout << "ERR BAD_K\n";
            return;
        }
        std::string mood = "";
        bool useMood = false;
        if (rest.size() == 2) {
            if (!resolveMood(rest[1], mood)) {
                std::cout << "ERR BAD_MOOD\n";
                return;
            }
            useMood = true;
        }
        std::vector<Track> tracks = store.all();
        if (useMood) {
            tracks = filterByMood(tracks, mood);
        }
        int actual = 0;
        std::vector<std::string> rows = rankTracks(tracks, k, actual);
        emit(rows);
    }

    void handleStat(const std::vector<std::string> &rest) {
        if (!rest.empty()) {
            std::cout << "ERR ARG_COUNT\n";
            return;
        }
        Stats stats = computeStats(store.all());
        std::cout << formatStats(stats) << "\n";
    }

    void handleHelp(const std::vector<std::string> &rest) {
        if (!rest.empty()) {
            std::cout << "ERR ARG_COUNT\n";
            return;
        }
        std::cout << "OK HELP 9\n";
        std::cout << "ADD\nSET\nDEL\nUNDO\nSHOW\nLIST\nRANK\nSTAT\nHELP\n";
    }
};

int main(void) {
    std::ios::sync_with_stdio(false);
    Engine engine;
    std::string line = "";
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        engine.dispatch(tokens);
        if (engine.quitting) {
            break;
        }
    }
    return 0;
}
