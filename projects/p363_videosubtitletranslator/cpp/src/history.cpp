#include "app.hpp"

namespace vst {

void record(Project& project) {
    project.history.push_back(project.export_state());
    if (project.history.size() > static_cast<std::size_t>(MAX_HISTORY)) {
        project.history.erase(project.history.begin());
    }
}

bool undo(Project& project) {
    if (project.history.empty()) {
        return false;
    }
    Snapshot state = project.history.back();
    project.history.pop_back();
    project.restore_state(state);
    return true;
}

Lines undo_command(Store& store, const std::vector<std::string>& tokens) {
    if (tokens.size() != 2) {
        return {fail("SYNTAX")};
    }
    Project* project = store.find(tokens[1]);
    if (project == nullptr) {
        return {fail("NO_PROJECT")};
    }
    if (!undo(*project)) {
        return {fail("NO_UNDO")};
    }
    return {"OK UNDO " +
            std::to_string(static_cast<long long>(project->history.size()))};
}

}  // namespace vst
