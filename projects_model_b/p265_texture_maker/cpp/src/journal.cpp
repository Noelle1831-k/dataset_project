#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(const Texture& texture, const string& action) {
    history[texture.ident].push_back(texture.grid);
    events.push_back(action + ":" + texture.ident);
}

int JournalLog::depth(const Texture& texture) const {
    auto found = history.find(texture.ident);
    return found == history.end() ? 0 : static_cast<int>(found->second.size());
}

void JournalLog::restore(Texture& texture, int steps) {
    auto found = history.find(texture.ident);
    if (found == history.end() || found->second.empty()) throw ProtocolError{Status::Empty};
    auto& stack = found->second;
    if (steps > static_cast<int>(stack.size())) throw ProtocolError{Status::Range};
    texture.grid = stack[stack.size() - static_cast<size_t>(steps)];
    stack.erase(stack.end() - steps, stack.end());
    ++texture.revision;
    events.push_back("ROLLBACK:" + texture.ident);
}

size_t JournalLog::traceSize() const {
    return events.size();
}
