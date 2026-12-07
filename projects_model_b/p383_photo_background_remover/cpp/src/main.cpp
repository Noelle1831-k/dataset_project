// Table/branch command router and the stdin -> stdout session loop.

#include "common.hpp"

namespace {

using namespace engine;

std::string trimLine(const std::string& text) {
    std::size_t first = 0;
    std::size_t last = text.size();
    while (first < last && (text[first] == ' ' || text[first] == '\t' ||
                            text[first] == '\r' || text[first] == '\n')) {
        first += 1;
    }
    while (last > first && (text[last - 1] == ' ' || text[last - 1] == '\t' ||
                            text[last - 1] == '\r' || text[last - 1] == '\n')) {
        last -= 1;
    }
    return text.substr(first, last - first);
}

class Router {
public:
    Router() : engine_(registry_) {}

    std::vector<std::string> dispatch(const std::vector<std::string>& tokens) {
        std::string command = upperText(tokens[0]);
        if (command == "LOAD") return engine_.load(tokens);
        if (command == "PAINT") return engine_.paint(tokens);
        if (command == "MASK") return engine_.mask(tokens);
        if (command == "APPLY") return engine_.apply(tokens);
        if (command == "ROLLBACK") return engine_.rollback(tokens);
        if (command == "INSPECT") return inspect(tokens);
        if (command == "FILTER") return filter(tokens);
        return {ERR_SYNTAX};
    }

private:
    std::vector<std::string> inspect(const std::vector<std::string>& tokens) {
        if (tokens.size() != 2) {
            return {ERR_SYNTAX};
        }
        std::string pid;
        if (!parseId(tokens[1], pid)) {
            return {ERR_BAD_ARG};
        }
        Photo* photo = registry_.find(pid);
        if (photo == nullptr) {
            return {ERR_NO_PHOTO};
        }
        return {renderInspect(*photo)};
    }

    std::vector<std::string> filter(const std::vector<std::string>& tokens) {
        if (tokens.size() != 4) {
            return {ERR_SYNTAX};
        }
        std::string key;
        std::string op;
        if (!resolveKey(tokens[1], key) || !resolveOp(tokens[2], op)) {
            return {ERR_BAD_FILTER};
        }
        i64 value = 0;
        if (!parseInteger(tokens[3], value)) {
            return {ERR_BAD_ARG};
        }
        std::vector<std::string> hits = filterPhotos(registry_.all(), key, op, value);
        std::string listing = "-";
        if (!hits.empty()) {
            listing.clear();
            for (std::size_t i = 0; i < hits.size(); ++i) {
                if (i > 0) listing += ",";
                listing += hits[i];
            }
        }
        return {"OK FILTER count=" + std::to_string(hits.size()) + " ids=" + listing};
    }

    Registry registry_;
    OperationEngine engine_;
};

int run() {
    Router router;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        const std::string line = trimLine(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> tokens;
        if (!tokenizeLine(line, tokens)) {
            std::cout << ERR_SYNTAX << '\n';
            continue;
        }
        const std::string command = upperText(tokens[0]);
        if (command == "EXIT" || command == "QUIT") {
            return 0;
        }
        for (const std::string& output : router.dispatch(tokens)) {
            std::cout << output << '\n';
        }
    }
    return 0;
}

}  // namespace

int main() {
    return run();
}
