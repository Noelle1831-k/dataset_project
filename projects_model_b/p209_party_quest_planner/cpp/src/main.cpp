#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct ReportOut {
    vector<string> lines;
    string error;
};

struct Dispatch {
    vector<string> lines;
    string error;
};

Decoded decodeEnum(const string &raw, const vector<string> &allowed) {
    Decoded out;
    const string value = lowerAscii(raw);
    for (const string &candidate : allowed) {
        if (value == candidate) {
            out.text = value;
            return out;
        }
    }
    out.error = "BAD_ARG";
    return out;
}

ReportOut handleReport(Engine &engine, const map<string, string> &args) {
    ReportOut out;
    const string rawView = args.count("view") > 0 ? args.at("view") : "";
    const Decoded view = decodeEnum(rawView, {"summary", "quests", "members", "quest", "history"});
    if (!view.error.empty()) {
        out.error = view.error;
        return out;
    }
    const vector<string> optional = {"status", "role", "min_difficulty", "sort", "limit", "id", "min_points"};
    const string keyError = optionalKeys(args, {"view"}, optional);
    if (!keyError.empty()) {
        out.error = keyError;
        return out;
    }
    if (view.text == "summary") {
        const string summaryError = exactKeys(args, {"view"});
        if (!summaryError.empty()) {
            out.error = summaryError;
            return out;
        }
        out.lines = summaryLines(engine);
        return out;
    }
    unordered_map<string, string> roleMap;
    for (const auto &pair : engine.state.members) {
        roleMap[pair.second.memberId] = pair.second.role;
    }
    if (view.text == "history") {
        const string historyError = optionalKeys(args, {"view"}, {"limit"});
        if (!historyError.empty()) {
            out.error = historyError;
            return out;
        }
        int limit = 0;
        if (args.count("limit") > 0) {
            const Decoded decoded = decodeInt(args.at("limit"), 1, 80);
            if (!decoded.error.empty()) {
                out.error = decoded.error;
                return out;
            }
            limit = static_cast<int>(decoded.value);
        }
        out.lines = historyLines(engine.journal.historyRows(limit));
        return out;
    }
    if (view.text == "quest") {
        const string questError = optionalKeys(args, {"view"}, {"id"});
        if (!questError.empty() || args.count("id") == 0) {
            out.error = "SYNTAX";
            return out;
        }
        const Decoded decoded = decodeToken(args.at("id"), 16);
        if (!decoded.error.empty()) {
            out.error = decoded.error;
            return out;
        }
        if (engine.repo.quest(decoded.text) == nullptr) {
            out.error = "NOT_FOUND";
            return out;
        }
        for (const QuestRow &row : engine.repo.questRows()) {
            if (row.id == decoded.text) {
                out.lines = questDetailLines(row);
                break;
            }
        }
        return out;
    }
    int limit = 0;
    if (args.count("limit") > 0) {
        const Decoded decoded = decodeInt(args.at("limit"), 1, 20);
        if (!decoded.error.empty()) {
            out.error = decoded.error;
            return out;
        }
        limit = static_cast<int>(decoded.value);
    }
    string role;
    if (args.count("role") > 0) {
        const Decoded decoded = decodeRole(args.at("role"));
        if (!decoded.error.empty()) {
            out.error = decoded.error;
            return out;
        }
        role = decoded.text;
    }
    if (view.text == "quests") {
        string status;
        if (args.count("status") > 0) {
            const Decoded decoded = decodeEnum(args.at("status"), {"open", "active", "done"});
            if (!decoded.error.empty()) {
                out.error = decoded.error;
                return out;
            }
            status = decoded.text;
        }
        int floor = -1;
        if (args.count("min_difficulty") > 0) {
            const Decoded decoded = decodeInt(args.at("min_difficulty"), 1, 5);
            if (!decoded.error.empty()) {
                out.error = decoded.error;
                return out;
            }
            floor = static_cast<int>(decoded.value);
        }
        string mode = "id";
        if (args.count("sort") > 0) {
            const Decoded decoded = decodeEnum(args.at("sort"),
                {"id", "status", "reward", "progress", "difficulty"});
            if (!decoded.error.empty()) {
                out.error = decoded.error;
                return out;
            }
            mode = decoded.text;
        }
        vector<QuestRow> rows = filterQuests(engine.repo.questRows(), roleMap,
                                             status, role, floor);
        rows = boundedQuests(sortQuests(rows, mode), limit);
        out.lines = questLines(rows);
        return out;
    }
    i64 minPoints = -1;
    if (args.count("min_points") > 0) {
        const Decoded decoded = decodeInt(args.at("min_points"), 0, 100000);
        if (!decoded.error.empty()) {
            out.error = decoded.error;
            return out;
        }
        minPoints = decoded.value;
    }
    string mode = "id";
    if (args.count("sort") > 0) {
        const Decoded decoded = decodeEnum(args.at("sort"),
            {"id", "points", "completed", "active"});
        if (!decoded.error.empty()) {
            out.error = decoded.error;
            return out;
        }
        mode = decoded.text;
    }
    vector<MemberRow> rows = filterMembers(engine.repo.memberRows(), role, minPoints);
    rows = boundedMembers(sortMembers(rows, mode), limit);
    out.lines = memberLines(rows);
    return out;
}

Dispatch dispatch(Engine &engine, const string &command,
                   const map<string, string> &args) {
    Dispatch out;
    if (command == "INIT") {
        const string keyError = exactKeys(args, {"party", "capacity"});
        if (!keyError.empty()) {
            out.error = keyError;
            return out;
        }
        const Decoded party = decodeToken(args.at("party"), 24);
        const Decoded capacity = decodeInt(args.at("capacity"), 1, 12);
        if (!party.error.empty()) {
            out.error = party.error;
            return out;
        }
        if (!capacity.error.empty()) {
            out.error = capacity.error;
            return out;
        }
        const OpResult data = engine.initParty(party.text, static_cast<int>(capacity.value));
        out.lines = data.lines;
        out.error = data.code;
        return out;
    }
    if (command == "REGISTER") {
        const string keyError = exactKeys(args, {"member", "name", "role"});
        if (!keyError.empty()) {
            out.error = keyError;
            return out;
        }
        const Decoded memberId = decodeToken(args.at("member"), 16);
        const Decoded name = decodeToken(args.at("name"), 24);
        const Decoded role = decodeRole(args.at("role"));
        if (!memberId.error.empty()) {
            out.error = memberId.error;
            return out;
        }
        if (!name.error.empty()) {
            out.error = name.error;
            return out;
        }
        if (!role.error.empty()) {
            out.error = role.error;
            return out;
        }
        const OpResult data = engine.registerMember(memberId.text, name.text, role.text);
        out.lines = data.lines;
        out.error = data.code;
        return out;
    }
    if (command == "QUEST") {
        const string keyError = exactKeys(args, {"quest", "title", "difficulty", "reward"});
        if (!keyError.empty()) {
            out.error = keyError;
            return out;
        }
        const Decoded questId = decodeToken(args.at("quest"), 16);
        const Decoded title = decodeToken(args.at("title"), 24);
        const Decoded difficulty = decodeInt(args.at("difficulty"), 1, 5);
        const Decoded reward = decodeInt(args.at("reward"), 10, 500);
        if (!questId.error.empty()) {
            out.error = questId.error;
            return out;
        }
        if (!title.error.empty()) {
            out.error = title.error;
            return out;
        }
        if (!difficulty.error.empty()) {
            out.error = difficulty.error;
            return out;
        }
        if (!reward.error.empty()) {
            out.error = reward.error;
            return out;
        }
        const OpResult data = engine.createQuest(questId.text, title.text,
            static_cast<int>(difficulty.value), reward.value);
        out.lines = data.lines;
        out.error = data.code;
        return out;
    }
    if (command == "ASSIGN") {
        const string keyError = exactKeys(args, {"quest", "member"});
        if (!keyError.empty()) {
            out.error = keyError;
            return out;
        }
        const Decoded questId = decodeToken(args.at("quest"), 16);
        const Decoded memberId = decodeToken(args.at("member"), 16);
        if (!questId.error.empty()) {
            out.error = questId.error;
            return out;
        }
        if (!memberId.error.empty()) {
            out.error = memberId.error;
            return out;
        }
        const OpResult data = engine.assignMember(questId.text, memberId.text);
        out.lines = data.lines;
        out.error = data.code;
        return out;
    }
    if (command == "ADVANCE") {
        const string keyError = exactKeys(args, {"quest", "points"});
        if (!keyError.empty()) {
            out.error = keyError;
            return out;
        }
        const Decoded questId = decodeToken(args.at("quest"), 16);
        const Decoded points = decodeInt(args.at("points"), 1, 100);
        if (!questId.error.empty()) {
            out.error = questId.error;
            return out;
        }
        if (!points.error.empty()) {
            out.error = points.error;
            return out;
        }
        const OpResult data = engine.advanceQuest(questId.text, points.value);
        out.lines = data.lines;
        out.error = data.code;
        return out;
    }
    if (command == "ROLLBACK") {
        const string keyError = exactKeys(args, {"steps"});
        if (!keyError.empty()) {
            out.error = keyError;
            return out;
        }
        const Decoded steps = decodeInt(args.at("steps"), 1, 8);
        if (!steps.error.empty()) {
            out.error = steps.error;
            return out;
        }
        const OpResult data = engine.rollback(static_cast<int>(steps.value));
        out.lines = data.lines;
        out.error = data.code;
        return out;
    }
    if (command == "REPORT") {
        const ReportOut report = handleReport(engine, args);
        out.lines = report.lines;
        out.error = report.error;
        return out;
    }
    out.error = "UNKNOWN_CMD";
    return out;
}

}  // namespace

int main() {
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        const string line = trimCopy(raw);
        if (line.empty()) {
            continue;
        }
        const Lexed parsed = splitCommand(line);
        if (!parsed.error.empty()) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.cmd == "EXIT" || parsed.cmd == "QUIT") {
            if (!parsed.args.empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            cout << "BYE\n";
            return 0;
        }
        const Dispatch outcome = dispatch(engine, parsed.cmd, parsed.args);
        if (!outcome.error.empty()) {
            cout << "ERR " << outcome.error << "\n";
            continue;
        }
        for (const string &lineOut : outcome.lines) {
            cout << lineOut << "\n";
        }
    }
    return 0;
}
