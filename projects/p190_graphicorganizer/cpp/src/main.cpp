#include "app.hpp"

bool runCommand(const std::string &command, const std::vector<std::string> &args,
                Store &store, History &history) {
    if (command == "QUIT") {
        return false;
    }
    if (command == "ADD" || command == "UPDATE") {
        ParsedItem parsed = parseElement(args);
        if (!parsed.ok) {
            std::cout << "ERR " << parsed.error << "\n";
            return true;
        }
        std::string error = command == "ADD"
            ? addElement(store, history, parsed.item)
            : updateElement(store, history, parsed.item);
        if (!error.empty()) {
            std::cout << "ERR " << error << "\n";
        } else {
            std::cout << "OK " << command << " " << parsed.item.id << "\n";
        }
        return true;
    }
    if (command == "DELETE") {
        if (args.size() != 1) {
            std::cout << "ERR SYNTAX\n";
            return true;
        }
        std::string error = deleteElement(store, history, args[0]);
        if (!error.empty()) {
            std::cout << "ERR " << error << "\n";
        } else {
            std::cout << "OK DELETE " << args[0] << "\n";
        }
        return true;
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            std::cout << "ERR SYNTAX\n";
            return true;
        }
        std::string op;
        std::string ident;
        std::string error = applyUndo(store, history, op, ident);
        if (!error.empty()) {
            std::cout << "ERR " << error << "\n";
        } else {
            std::cout << "OK UNDO " << op << " " << ident << "\n";
        }
        return true;
    }
    if (command == "LIST") {
        ParsedValue parsed = parseLayer(args);
        if (!parsed.ok) {
            std::cout << "ERR " << parsed.error << "\n";
            return true;
        }
        std::vector<Item> items = listItems(store, parsed.value);
        std::cout << "LIST " << items.size() << "\n";
        for (std::size_t index = 0; index < items.size(); index += 1) {
            const Item &item = items[index];
            std::cout << item.id << " " << item.x << " " << item.y << " "
                      << item.w << " " << item.h << " " << item.layer << " "
                      << item.label << "\n";
        }
        return true;
    }
    if (command == "TOP") {
        ParsedValue parsed = parseRank(args);
        if (!parsed.ok) {
            std::cout << "ERR " << parsed.error << "\n";
            return true;
        }
        std::vector<RankRow> rows = rankSummary(store.ordered(), parsed.value);
        std::cout << "TOP " << rows.size() << "\n";
        for (std::size_t index = 0; index < rows.size(); index += 1) {
            std::cout << rows[index].rank << " " << rows[index].id << " "
                      << rows[index].area << "\n";
        }
        return true;
    }
    if (command == "OVERLAP") {
        if (!args.empty()) {
            std::cout << "ERR SYNTAX\n";
            return true;
        }
        Overlap result = computeOverlap(store);
        std::cout << "OVERLAP " << result.pairs << " " << result.total << " "
                  << result.maximum << "\n";
        if (result.has_best) {
            std::cout << "PAIR " << result.first << " " << result.second << " "
                      << result.maximum << "\n";
        }
        return true;
    }
    if (command == "STATS") {
        if (!args.empty()) {
            std::cout << "ERR SYNTAX\n";
            return true;
        }
        Stats summary = computeStats(store);
        std::cout << "STATS " << summary.count << " " << summary.total << " "
                  << summary.mean << " " << summary.minx << " " << summary.miny
                  << " " << summary.maxx << " " << summary.maxy << " "
                  << summary.layers.size() << "\n";
        for (std::size_t index = 0; index < summary.layers.size(); index += 1) {
            std::cout << "LAYER " << summary.layers[index].first << " "
                      << summary.layers[index].second << "\n";
        }
        return true;
    }
    std::cout << "ERR COMMAND\n";
    return true;
}

int main() {
    Store store;
    History history;
    std::string line;
    bool running = true;
    while (running && std::getline(std::cin, line)) {
        std::vector<std::string> fields = splitFields(line);
        if (fields.empty()) {
            continue;
        }
        std::string command = fields[0];
        for (std::size_t index = 0; index < command.size(); index += 1) {
            command[index] = static_cast<char>(
                std::toupper(static_cast<unsigned char>(command[index])));
        }
        std::vector<std::string> args(fields.begin() + 1, fields.end());
        running = runCommand(command, args, store, history);
    }
    return 0;
}
