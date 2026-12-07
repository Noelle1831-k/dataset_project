#include "common.hpp"

using namespace engine;

namespace {

struct Reply {
    std::vector<std::string> lines;
    bool stop = false;
};

std::string requireId(const std::vector<std::string> &tokens) {
    if (!validId(tokens[0])) {
        throw EngineError(Status::BadArg);
    }
    return trim(tokens[0]);
}

class Session {
public:
    Session() : ops(registry, journal) {}

    Reply dispatch(const std::string &verb, const std::string &tail) {
        if (verb == "EXIT" || verb == "QUIT") {
            if (!trim(tail).empty()) {
                throw EngineError(Status::Syntax);
            }
            return Reply{{}, true};
        }
        if (verb == "REGISTER") {
            return Reply{{ops.registerBook(buildBook(splitPipe(tail)))}, false};
        }
        if (verb == "UPDATE") {
            return Reply{{update(tail)}, false};
        }
        if (verb == "REMOVE") {
            return Reply{{remove(tail)}, false};
        }
        if (verb == "SEARCH") {
            return Reply{runSearch(registry, splitWs(tail)), false};
        }
        if (verb == "LEADERBOARD") {
            return Reply{runLeaderboard(registry, splitWs(tail)), false};
        }
        if (verb == "REPORT") {
            std::vector<Book> population = selectPopulation(registry.allBooks(), splitWs(tail));
            return Reply{renderMetrics(evaluateMetrics(population)), false};
        }
        if (verb == "ROLLBACK") {
            return Reply{rollback(tail), false};
        }
        throw EngineError(Status::UnknownCmd);
    }

private:
    std::string update(const std::string &tail) {
        std::vector<std::string> tokens = splitWs(tail);
        if (tokens.size() < 2) {
            throw EngineError(Status::Syntax);
        }
        std::string bid = requireId(tokens);
        std::vector<std::string> patchTokens(tokens.begin() + 1, tokens.end());
        std::vector<std::pair<std::string, std::string>> patch = parsePairs(patchTokens, fieldKeys());
        return ops.update(bid, patch);
    }

    std::string remove(const std::string &tail) {
        std::vector<std::string> tokens = splitWs(tail);
        if (tokens.size() != 1) {
            throw EngineError(Status::BadArg);
        }
        return ops.remove(requireId(tokens));
    }

    std::vector<std::string> rollback(const std::string &tail) {
        std::vector<std::pair<std::string, std::string>> pairs = parsePairs(splitWs(tail), {"n"});
        std::optional<std::string> rawN;
        for (const auto &pair : pairs) {
            if (pair.first == "n") {
                rawN = pair.second;
            }
        }
        if (!rawN.has_value()) {
            throw EngineError(Status::BadArg);
        }
        i64 steps = parseInteger(*rawN, 1, 10000, "n");
        std::pair<i64, std::vector<std::string>> outcome = ops.rollback(steps);
        std::vector<std::string> lines;
        lines.push_back("OK " + std::to_string(outcome.first));
        for (const std::string &line : outcome.second) {
            lines.push_back(line);
        }
        return lines;
    }

    Registry registry;
    JournalLog journal;
    OperationEngine ops;
};

}  // namespace

int main() {
    Session session;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        if (trim(raw).empty()) {
            continue;
        }
        try {
            std::pair<std::string, std::string> parsed = splitCommand(raw);
            Reply reply = session.dispatch(parsed.first, parsed.second);
            for (const std::string &line : reply.lines) {
                std::cout << line << "\n";
            }
            if (reply.stop) {
                break;
            }
        } catch (const EngineError &err) {
            std::cout << "ERR " << err.what() << "\n";
        } catch (const std::exception &) {
            std::cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
