#include "common.hpp"
using namespace std;
using namespace engine;

Status OperationEngine::define(i64 id, const string& kind, i64 width, i64 height,
                               i64 fill) {
    Shape shape;
    if (!buildShape(id, kind, width, height, fill, shape)) return Status::BadArg;
    if (repo.find(id) != nullptr) return Status::Duplicate;
    journal.record(repo);
    if (!repo.add(shape)) {
        journal.discardLast();
        return Status::Full;
    }
    return Status::Ok;
}

Status OperationEngine::update(i64 id, const string& field, i64 value) {
    Shape* shape = repo.find(id);
    if (shape == nullptr) return Status::NotFound;
    if (!validateField(field) || !validateValue(field, value)) return Status::BadArg;
    journal.record(repo);
    if (field == "w") shape->width = value;
    else if (field == "h") shape->height = value;
    else shape->fill = value;
    return Status::Ok;
}

Status OperationEngine::remove(i64 id) {
    if (repo.find(id) == nullptr) return Status::NotFound;
    journal.record(repo);
    repo.remove(id);
    return Status::Ok;
}

Status OperationEngine::rollback(int steps) {
    if (steps < 1 || steps > 8) return Status::BadArg;
    if (!journal.undo(repo, steps)) return Status::Empty;
    return Status::Ok;
}
