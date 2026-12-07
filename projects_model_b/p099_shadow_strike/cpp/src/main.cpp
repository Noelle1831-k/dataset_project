#include "common.hpp"

using namespace std;
using namespace engine;

struct Dispatch {
    vector<string> lines;
    bool stop = false;
};

static string trimLine(const string &text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

static string deployText(const DeployResult &result) {
    if (result.is_agent) {
        return "OK DEPLOY agent=" + result.agent.agent_id +
               " stealth=" + to_string(result.agent.stealth) +
               " skill=" + to_string(result.agent.skill);
    }
    return "OK DEPLOY target=" + result.target.target_id +
           " guard=" + to_string(result.target.guard) +
           " value=" + to_string(result.target.value);
}

static Dispatch handleFilter(Engine &engine, const Parsed &parsed) {
    ensureKeys(parsed.args, {"kind", "status", "sort", "limit"});
    string kind = requireId(parsed.args, "kind");
    if (kind != "agents" && kind != "targets") {
        throw Fault("ARG");
    }
    string status = has_key(parsed.args, "status") ? parsed.args.at("status")
                                                   : "all";
    string sortKey =
        has_key(parsed.args, "sort") ? parsed.args.at("sort") : "id";
    i64 limit = optionalInt(parsed.args, "limit", 1, 50, 10);
    if (!engine.initialized()) {
        throw Fault("STATE");
    }
    Dispatch output;
    if (kind == "agents") {
        vector<Agent> rows =
            filterAgents(engine.registry(), status, sortKey, limit);
        output.lines.push_back("FILTER kind=agents count=" +
                               to_string(rows.size()));
        for (const Agent &agent : rows) {
            output.lines.push_back(
                "AGENT id=" + agent.agent_id +
                " stealth=" + to_string(agent.stealth) +
                " skill=" + to_string(agent.skill) +
                " strikes=" + to_string(agent.strikes) +
                " detections=" + to_string(agent.detections) +
                " score=" + to_string(agent.score));
        }
        return output;
    }
    vector<Target> rows =
        filterTargets(engine.registry(), status, sortKey, limit);
    output.lines.push_back("FILTER kind=targets count=" +
                           to_string(rows.size()));
    for (const Target &target : rows) {
        output.lines.push_back(
            "TARGET id=" + target.target_id +
            " guard=" + to_string(target.guard) +
            " value=" + to_string(target.value) +
            " status=" + (target.active ? "active" : "eliminated"));
    }
    return output;
}

static Dispatch handleReport(Engine &engine, const Parsed &parsed) {
    ensureKeys(parsed.args, {"section", "limit"});
    string section = requireId(parsed.args, "section");
    i64 limit = optionalInt(parsed.args, "limit", 1, 50, 5);
    if (!engine.initialized()) {
        throw Fault("STATE");
    }
    Dispatch output;
    if (section == "state") {
        output.lines.push_back(formatState(engine.registry(), engine.mission()));
        return output;
    }
    if (section == "metrics") {
        output.lines.push_back(
            formatMetrics(engine.registry(), engine.mission()));
        return output;
    }
    if (section == "leaderboard") {
        output.lines = formatLeaderboard(leaderboard(engine.registry(), limit));
        return output;
    }
    throw Fault("ARG");
}

static Dispatch handleCommand(Engine &engine, const Parsed &parsed) {
    Dispatch output;
    if (parsed.command == "INIT") {
        engine.initialize(parsed);
        const Mission &mission = engine.mission();
        output.lines.push_back(
            "OK INIT mission=" + mission.mission_id +
            " security=" + to_string(mission.security) +
            " alert_limit=" + to_string(mission.alert_limit) +
            " turn_limit=" + to_string(mission.turn_limit));
        return output;
    }
    if (parsed.command == "DEPLOY") {
        DeployResult result = engine.deploy(parsed);
        output.lines.push_back(deployText(result));
        return output;
    }
    if (parsed.command == "STRIKE") {
        StrikeResult result = engine.strike(parsed);
        output.lines.push_back(
            "OK STRIKE agent=" + result.agent +
            " target=" + result.target +
            " result=" + (result.hit ? "hit" : "miss") +
            " silent=" + (result.silent ? "1" : "0") +
            " points=" + to_string(result.points) +
            " alert=" + to_string(result.alert) +
            " turn=" + to_string(result.turn) +
            " status=" + statusName(result.status));
        return output;
    }
    if (parsed.command == "FILTER") {
        return handleFilter(engine, parsed);
    }
    if (parsed.command == "REPORT") {
        return handleReport(engine, parsed);
    }
    if (parsed.command == "ROLLBACK") {
        ensureKeys(parsed.args, {"steps"});
        i64 steps = optionalInt(parsed.args, "steps", 1, 64, 1);
        RollbackResult result = engine.rollback(static_cast<int>(steps));
        output.lines.push_back(
            "OK ROLLBACK steps=" + to_string(steps) +
            " reverted=" + to_string(result.reverted) +
            " alert=" + to_string(result.mission.alert) +
            " turn=" + to_string(result.mission.turn) +
            " score=" + to_string(engine.registry().totalScore()) +
            " status=" + statusName(result.mission.status));
        return output;
    }
    throw Fault("UNKNOWN_COMMAND");
}

int main() {
    Engine engine;
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        string trimmed = trimLine(line);
        if (trimmed.empty()) {
            continue;
        }
        try {
            Parsed parsed = tokenize(trimmed);
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                if (!parsed.args.empty()) {
                    throw Fault("SYNTAX");
                }
                break;
            }
            Dispatch result = handleCommand(engine, parsed);
            for (const string &text : result.lines) {
                output.push_back(text);
            }
            if (result.stop) {
                break;
            }
        } catch (const Fault &fault) {
            output.push_back("ERR " + fault.code);
        } catch (const exception &) {
            output.push_back("ERR INTERNAL");
        }
    }
    if (!output.empty()) {
        for (const string &text : output) {
            cout << text << '\n';
        }
    }
    return 0;
}
