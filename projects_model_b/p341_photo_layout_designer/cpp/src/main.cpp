#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

int run(istream &in, ostream &out) {
    Engine engine;
    vector<string> lines = read_lines(in);
    for (size_t i = 0; i < lines.size(); ++i) {
        Token token = split_line(lines[i]);
        if (token.verb.empty()) {
            continue;
        }
        Outcome outcome = engine.handle(token.verb, token.args);
        for (size_t j = 0; j < outcome.lines.size(); ++j) {
            out << outcome.lines[j] << '\n';
        }
        if (outcome.stop) {
            break;
        }
    }
    out.flush();
    return 0;
}

}  // namespace engine

int main() {
    return engine::run(std::cin, std::cout);
}
