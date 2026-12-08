#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> handle_create(const vector<string>& tokens, Registry& registry) {
    if (tokens.size() != 5 || !valid_id(tokens[1])) {
        return {"ERR SYNTAX"};
    }
    int width = 0;
    int height = 0;
    int seed = 0;
    if (!parse_int(tokens[2], 1, 64, width) || !parse_int(tokens[3], 1, 64, height)
        || !parse_int(tokens[4], 0, 64, seed)) {
        return {"ERR BAD_ARG"};
    }
    if (registry.has(tokens[1])) {
        return {"ERR EXISTS"};
    }
    const Image image = build_image(tokens[1], width, height, seed);
    registry.add(image);
    ostringstream output;
    output << "OK CREATE " << image.id << ' ' << image.w << ' ' << image.h;
    return {output.str()};
}

vector<string> handle_apply(const vector<string>& tokens, Registry& registry, Journal& journal) {
    if (tokens.size() < 4 || !valid_id(tokens[1])) {
        return {"ERR SYNTAX"};
    }
    const Image* found = registry.find(tokens[1]);
    if (found == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    const Image image = *found;
    const string& mode = tokens[2];
    vector<string> args;
    if (mode == "adjust" && tokens.size() == 5) {
        int brightness = 0;
        int contrast = 0;
        if (!parse_int(tokens[3], -100, 100, brightness)
            || !parse_int(tokens[4], -100, 100, contrast)) {
            return {"ERR BAD_ARG"};
        }
        args = {tokens[3], tokens[4]};
    } else if (mode == "filter" && tokens.size() == 4) {
        if (tokens[3] != "invert" && tokens[3] != "solarize"
            && tokens[3] != "posterize" && tokens[3] != "threshold") {
            return {"ERR BAD_ARG"};
        }
        args = {tokens[3]};
    } else if (mode == "crop" && tokens.size() == 7) {
        int x = 0;
        int y = 0;
        int width = 0;
        int height = 0;
        if (!parse_int(tokens[3], 0, 64, x) || !parse_int(tokens[4], 0, 64, y)
            || !parse_int(tokens[5], 0, 64, width) || !parse_int(tokens[6], 0, 64, height)) {
            return {"ERR BAD_ARG"};
        }
        if (width < 1 || height < 1 || x + width > image.w || y + height > image.h) {
            return {"ERR BAD_ARG"};
        }
        args = {tokens[3], tokens[4], tokens[5], tokens[6]};
    } else if (mode == "resize" && tokens.size() == 5) {
        int width = 0;
        int height = 0;
        if (!parse_int(tokens[3], 1, 64, width) || !parse_int(tokens[4], 1, 64, height)) {
            return {"ERR BAD_ARG"};
        }
        args = {tokens[3], tokens[4]};
    } else {
        return {"ERR SYNTAX"};
    }
    journal.record(image);
    const Image updated = apply_mode(image, mode, args);
    registry.put(updated);
    ostringstream output;
    output << "OK APPLY " << updated.id << ' ' << mode << ' ' << updated.w << ' '
           << updated.h << ' ' << pixel_checksum(updated);
    return {output.str()};
}

vector<string> handle_inspect(const vector<string>& tokens, Registry& registry) {
    if (tokens.size() != 2 || !valid_id(tokens[1])) {
        return {"ERR SYNTAX"};
    }
    const Image* image = registry.find(tokens[1]);
    if (image == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    return {format_inspect(*image)};
}

vector<string> handle_rank(const vector<string>& tokens, Registry& registry) {
    if (tokens.size() != 4 && tokens.size() != 6) {
        return {"ERR SYNTAX"};
    }
    const string& metric = tokens[1];
    const string& order = tokens[2];
    int top = 0;
    if (metric != "mean" && metric != "min" && metric != "max" && metric != "checksum") {
        return {"ERR BAD_ARG"};
    }
    if (order != "asc" && order != "desc") {
        return {"ERR BAD_ARG"};
    }
    if (!parse_int(tokens[3], 1, 64, top)) {
        return {"ERR BAD_ARG"};
    }
    int min_width = 0;
    int max_width = 64;
    if (tokens.size() == 6) {
        if (!parse_int(tokens[4], 0, 64, min_width)
            || !parse_int(tokens[5], 0, 64, max_width) || min_width > max_width) {
            return {"ERR BAD_ARG"};
        }
    }
    if (registry.count() == 0) {
        return {"ERR EMPTY"};
    }
    const vector<Image> selected = rank_images(registry.all(), metric, order,
                                                top, min_width, max_width);
    if (selected.empty()) {
        return {"ERR EMPTY"};
    }
    ostringstream header;
    header << "OK RANK " << metric << ' ' << order << ' ' << selected.size()
           << ' ' << selected.size();
    vector<string> lines = {header.str()};
    for (const string& row : format_rows(selected, metric)) {
        lines.push_back(row);
    }
    return lines;
}

vector<string> handle_rollback(const vector<string>& tokens, Registry& registry, Journal& journal) {
    if (tokens.size() != 3 || !valid_id(tokens[1])) {
        return {"ERR SYNTAX"};
    }
    if (registry.find(tokens[1]) == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    int steps = 0;
    if (!parse_int(tokens[2], 1, 64, steps)) {
        return {"ERR BAD_ARG"};
    }
    Image snapshot;
    if (!journal.take(tokens[1], steps, snapshot)) {
        return {"ERR HISTORY"};
    }
    registry.put(snapshot);
    ostringstream output;
    output << "OK ROLLBACK " << snapshot.id << ' ' << steps << ' '
           << journal.depth(snapshot.id);
    return {output.str()};
}

int main() {
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        const string& command = tokens[0];
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        vector<string> output;
        if (command == "CREATE") {
            output = handle_create(tokens, registry);
        } else if (command == "APPLY") {
            output = handle_apply(tokens, registry, journal);
        } else if (command == "INSPECT") {
            output = handle_inspect(tokens, registry);
        } else if (command == "RANK") {
            output = handle_rank(tokens, registry);
        } else if (command == "ROLLBACK") {
            output = handle_rollback(tokens, registry, journal);
        } else {
            output = {"ERR SYNTAX"};
        }
        for (const string& response : output) {
            cout << response << '\n';
        }
    }
    return 0;
}
