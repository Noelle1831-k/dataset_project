#include "common.hpp"

#include <cctype>

namespace engine {

namespace {

std::string upperCase(const std::string& text) {
    std::string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

enum class Command {
    Unknown,
    Exiting,
    Register,
    Measure,
    Amend,
    Discard,
    Rollback,
    Scan,
    Rank,
    Stats,
};

Command classify(const std::string& verb) {
    static const std::unordered_map<std::string, Command> table = {
        {"EXIT", Command::Exiting},
        {"QUIT", Command::Exiting},
        {"REGISTER", Command::Register},
        {"MEASURE", Command::Measure},
        {"AMEND", Command::Amend},
        {"DISCARD", Command::Discard},
        {"ROLLBACK", Command::Rollback},
        {"SCAN", Command::Scan},
        {"RANK", Command::Rank},
        {"STATS", Command::Stats},
    };
    auto row = table.find(verb);
    if (row == table.end()) {
        return Command::Unknown;
    }
    return row->second;
}

}  // namespace

class Router {
public:
    Router() : engine_(registry_, journal_) {}

    bool handleLine(const std::string& raw) {
        std::vector<std::string> tokens = Lexer::splitLine(raw);
        if (tokens.empty()) {
            return true;
        }
        const Command command = classify(upperCase(tokens[0]));
        if (command == Command::Exiting) {
            return false;
        }
        try {
            std::vector<std::string> lines = dispatch(command, tokens);
            for (const std::string& line : lines) {
                std::cout << line << '\n';
            }
        } catch (const CommandError& error) {
            std::cout << "ERR " << error.code << '\n';
        }
        return true;
    }

private:
    std::vector<std::string> dispatch(Command command,
                                      const std::vector<std::string>& tokens) {
        switch (command) {
            case Command::Register:
                return handleRegister(tokens);
            case Command::Measure:
                return handleMeasure(tokens);
            case Command::Amend:
                return handleAmend(tokens);
            case Command::Discard:
                return handleDiscard(tokens);
            case Command::Rollback:
                return handleRollback(tokens);
            case Command::Scan:
                return handleScan(tokens);
            case Command::Rank:
                return handleRank(tokens);
            case Command::Stats:
                return handleStats(tokens);
            default:
                return {"ERR UNKNOWN_CMD"};
        }
    }

    std::vector<std::string> handleRegister(const std::vector<std::string>& tokens) {
        Lexer::expectArity(tokens, 5);
        const std::string sid = Lexer::decodeId(tokens[1]);
        const std::string domain = Lexer::decodeKeyword(tokens[2], DomainRules::domains(), "BAD_DOMAIN");
        const std::string instrument = Lexer::decodeKeyword(tokens[3], DomainRules::instruments(), "BAD_INSTRUMENT");
        const i64 calibration = Lexer::decodeInt(tokens[4], 0, kCalibrationHigh, "RANGE");
        return engine_.registerSession(sid, domain, instrument, calibration);
    }

    std::vector<std::string> handleMeasure(const std::vector<std::string>& tokens) {
        Lexer::expectArity(tokens, 3);
        const std::string sid = Lexer::decodeId(tokens[1]);
        const i64 value = Lexer::decodeInt(tokens[2], kTrialLow, kTrialHigh, "RANGE");
        return engine_.measure(sid, value);
    }

    std::vector<std::string> handleAmend(const std::vector<std::string>& tokens) {
        Lexer::expectArity(tokens, 4);
        const std::string sid = Lexer::decodeId(tokens[1]);
        const i64 index = Lexer::decodeInt(tokens[2], 1, static_cast<i64>(kMaxTrials), "RANGE");
        const i64 value = Lexer::decodeInt(tokens[3], kTrialLow, kTrialHigh, "RANGE");
        return engine_.amend(sid, index, value);
    }

    std::vector<std::string> handleDiscard(const std::vector<std::string>& tokens) {
        Lexer::expectArity(tokens, 2);
        return engine_.discard(Lexer::decodeId(tokens[1]));
    }

    std::vector<std::string> handleRollback(const std::vector<std::string>& tokens) {
        Lexer::expectArity(tokens, 2);
        const i64 steps = Lexer::decodeInt(tokens[1], 1, 256, "RANGE");
        return engine_.rollback(steps);
    }

    std::vector<std::string> handleScan(const std::vector<std::string>& tokens) {
        Lexer::expectArity(tokens, 4);
        const std::string domain = Lexer::decodeKeyword(tokens[1], DomainRules::domains(), "BAD_DOMAIN");
        const i64 low = Lexer::decodeInt(tokens[2], 0, kCalibrationHigh, "RANGE");
        const i64 high = Lexer::decodeInt(tokens[3], 0, kCalibrationHigh, "RANGE");
        if (low > high) {
            throw CommandError{"RANGE"};
        }
        const std::vector<Session> rows = Search::filterSessions(registry_, domain, low, high);
        std::vector<std::string> lines = {"SCAN " + std::to_string(rows.size())};
        for (const Session& session : rows) {
            lines.push_back(Metrics::formatScanRow(session));
        }
        return lines;
    }

    std::vector<std::string> handleRank(const std::vector<std::string>& tokens) {
        Lexer::expectArity(tokens, 2);
        const i64 limit = Lexer::decodeInt(tokens[1], 1, static_cast<i64>(kRankLimit), "RANGE");
        const std::vector<Session> rows = Search::leaderboard(registry_, static_cast<std::size_t>(limit));
        std::vector<std::string> lines = {"RANK " + std::to_string(rows.size())};
        for (std::size_t index = 0; index < rows.size(); ++index) {
            lines.push_back(Metrics::formatRankRow(index + 1, rows[index]));
        }
        return lines;
    }

    std::vector<std::string> handleStats(const std::vector<std::string>& tokens) {
        Lexer::expectArity(tokens, 1);
        return Metrics::formatStats(registry_);
    }

    Registry registry_;
    Journal journal_;
    OperationEngine engine_;
};

}  // namespace engine

int main() {
    std::ios::sync_with_stdio(false);
    engine::Router router;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!router.handleLine(line)) {
            break;
        }
    }
    return 0;
}
