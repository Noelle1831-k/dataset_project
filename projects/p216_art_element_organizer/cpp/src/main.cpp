#include "app.hpp"

using namespace std;

string ToUpper(string text) {
    for (char &character : text) {
        character = static_cast<char>(toupper(character));
    }
    return text;
}

vector<string> ListLines(const Store &store, const string &category,
                         const string &tag) {
    vector<Asset> selected = FilterAssets(store, category, tag);
    vector<string> lines;
    lines.push_back("OK LIST " + to_string(selected.size()));
    for (const Asset &asset : selected) {
        string labels;
        if (asset.tags.empty()) {
            labels = "-";
        } else {
            for (size_t index = 0; index < asset.tags.size(); ++index) {
                if (index > 0) {
                    labels += ",";
                }
                labels += asset.tags[index];
            }
        }
        lines.push_back("ASSET " + asset.asset_id + " " + asset.category +
                        " " + to_string(asset.weight) + " " + labels);
    }
    return lines;
}

static string MutationResponse(Store &store, HistoryStack &stack,
                               const AssetFields &fields, bool adding) {
    vector<Asset> snapshot = Capture(store);
    MutationResult result = adding
        ? AddAsset(store, fields.asset_id, fields.category, fields.weight,
                   fields.tags)
        : UpdateAsset(store, fields.asset_id, fields.category, fields.weight,
                      fields.tags);
    if (result.ok) {
        Push(stack, snapshot);
    }
    return result.message;
}

string Execute(Store &store, HistoryStack &stack, const string &line) {
    vector<string> tokens = Tokenize(line);
    if (tokens.empty()) {
        return "";
    }
    string command = ToUpper(tokens[0]);
    if (command == "QUIT") {
        return "QUIT";
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        AssetFields fields = ParseAssetFields(args, 1);
        if (!fields.ok) {
            return "ERR " + fields.error;
        }
        return MutationResponse(store, stack, fields, true);
    }
    if (command == "UPDATE") {
        AssetFields fields = ParseAssetFields(args, 0);
        if (!fields.ok) {
            return "ERR " + fields.error;
        }
        return MutationResponse(store, stack, fields, false);
    }
    if (command == "TAG") {
        if (args.size() != 2) {
            return "ERR ARGS";
        }
        if (!ValidIdentifier(args[0], MAX_ID_LEN) ||
            !ValidIdentifier(args[1], MAX_LABEL_LEN)) {
            return "ERR INPUT";
        }
        vector<Asset> snapshot = Capture(store);
        MutationResult result = AttachTag(store, args[0], args[1]);
        if (result.ok) {
            Push(stack, snapshot);
        }
        return result.message;
    }
    if (command == "REMOVE") {
        if (args.size() != 1) {
            return "ERR ARGS";
        }
        if (!ValidIdentifier(args[0], MAX_ID_LEN)) {
            return "ERR INPUT";
        }
        vector<Asset> snapshot = Capture(store);
        MutationResult result = RemoveAsset(store, args[0]);
        if (result.ok) {
            Push(stack, snapshot);
        }
        return result.message;
    }
    if (command == "LIST") {
        if (args.size() > 2) {
            return "ERR ARGS";
        }
        string category = args.size() >= 1 ? args[0] : "*";
        string tag = args.size() >= 2 ? args[1] : "*";
        if (category != "*" && !ValidIdentifier(category, MAX_LABEL_LEN)) {
            return "ERR INPUT";
        }
        if (tag != "*" && !ValidIdentifier(tag, MAX_LABEL_LEN)) {
            return "ERR INPUT";
        }
        vector<string> lines = ListLines(store, category, tag);
        string response;
        for (size_t index = 0; index < lines.size(); ++index) {
            if (index > 0) {
                response += "\n";
            }
            response += lines[index];
        }
        return response;
    }
    if (command == "RANK") {
        if (args.size() < 1 || args.size() > 2) {
            return "ERR ARGS";
        }
        long long limit = 0;
        if (!ParseInteger(args[0], limit)) {
            return "ERR WEIGHT";
        }
        if (limit < 0 || limit > 10000) {
            return "ERR RANGE";
        }
        string tag = args.size() == 2 ? args[1] : "*";
        if (tag != "*" && !ValidIdentifier(tag, MAX_LABEL_LEN)) {
            return "ERR INPUT";
        }
        vector<string> lines = RankLines(store, static_cast<int>(limit), tag);
        string response;
        for (size_t index = 0; index < lines.size(); ++index) {
            if (index > 0) {
                response += "\n";
            }
            response += lines[index];
        }
        return response;
    }
    if (command == "STATS") {
        if (args.size() > 1) {
            return "ERR ARGS";
        }
        string category = args.size() == 1 ? args[0] : "*";
        if (category != "*" && !ValidIdentifier(category, MAX_LABEL_LEN)) {
            return "ERR INPUT";
        }
        vector<string> lines = StatsLines(store, category);
        string response;
        for (size_t index = 0; index < lines.size(); ++index) {
            if (index > 0) {
                response += "\n";
            }
            response += lines[index];
        }
        return response;
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        if (!CanUndo(stack)) {
            return "ERR NO_UNDO";
        }
        return Undo(store, stack).message;
    }
    return "ERR UNKNOWN_CMD";
}

int Main() {
    Store store;
    HistoryStack stack;
    string line;
    while (getline(cin, line)) {
        string response = Execute(store, stack, line);
        if (response == "QUIT") {
            break;
        }
        if (!response.empty()) {
            cout << response << '\n';
        }
    }
    return 0;
}

int main() {
    return Main();
}
