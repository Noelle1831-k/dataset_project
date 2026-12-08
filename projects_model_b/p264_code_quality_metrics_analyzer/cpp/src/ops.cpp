#include "common.hpp"

namespace engine {
namespace {
Outcome failure(Status status) {
    Outcome result;
    result.status = status;
    return result;
}

Outcome success(const std::string& line) {
    Outcome result;
    result.status = Status::Ok;
    result.lines.push_back(line);
    return result;
}
} // namespace

std::string statusCode(Status status) {
    switch (status) {
    case Status::Ok: return "OK";
    case Status::BadArg: return "ERR BAD_ARGS";
    case Status::BadValue: return "ERR BAD_VALUE";
    case Status::NotFound: return "ERR NOT_FOUND";
    case Status::Exists: return "ERR EXISTS";
    case Status::Empty: return "ERR EMPTY";
    }
    return "ERR UNKNOWN";
}

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

Outcome OperationEngine::registerProject(const Project& project) {
    if (registry_.get(project.projectId) != nullptr) return failure(Status::Exists);
    journal_.record(registry_.all());
    registry_.add(project);
    return success(mutationLine("REGISTER", project));
}

Outcome OperationEngine::update(const std::string& projectId, const std::string& fieldName,
                                i64 value) {
    const Project* current = registry_.get(projectId);
    if (current == nullptr) return failure(Status::NotFound);
    Project updated = withField(*current, fieldName, value);
    journal_.record(registry_.all());
    registry_.replace(updated);
    return success(mutationLine("UPDATE", updated, fieldName, value));
}

Outcome OperationEngine::remove(const std::string& projectId) {
    if (registry_.get(projectId) == nullptr) return failure(Status::NotFound);
    journal_.record(registry_.all());
    registry_.remove(projectId);
    return success("OK REMOVE id=" + projectId);
}

Outcome OperationEngine::rollback(int steps) {
    if (!journal_.hasSnapshots()) return failure(Status::Empty);
    std::vector<Project> restore;
    int applied = journal_.undo(steps, restore);
    if (applied == 0) return failure(Status::Empty);
    registry_.replaceAll(restore);
    return success(rollbackLine(applied, journal_.depth()));
}

const Registry& OperationEngine::registry() const {
    return registry_;
}
} // namespace engine
