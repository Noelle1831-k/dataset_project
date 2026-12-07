#include "common.hpp"

using namespace std;
using namespace engine;

i64 Engine::registerSource(const string& id, const string& title,
                           const string& category, i64 pages, i64 quality) {
    if (registry.find(id) != nullptr) {
        throw Error{"DUPLICATE"};
    }
    Source source = makeSource(id, title, category, pages, quality);
    journal.record(registry.snapshot());
    registry.add(source);
    return registry.bump();
}

i64 Engine::updateSource(const string& id, const string& field, const string& raw) {
    Source* source = registry.find(id);
    if (source == nullptr) {
        throw Error{"NOT_FOUND"};
    }
    Source candidate = *source;
    applyUpdate(candidate, field, raw);
    journal.record(registry.snapshot());
    registry.replace(candidate);
    return registry.bump();
}

i64 Engine::removeSource(const string& id) {
    if (registry.find(id) == nullptr) {
        throw Error{"NOT_FOUND"};
    }
    journal.record(registry.snapshot());
    registry.remove(id);
    return registry.bump();
}

Source Engine::highlightSource(const string& id, i64 start, i64 end) {
    Source* source = registry.find(id);
    if (source == nullptr) {
        throw Error{"NOT_FOUND"};
    }
    if (start < 0 || end > source->pages || start >= end) {
        throw Error{"DOMAIN"};
    }
    Source candidate = *source;
    candidate.spans = mergeSpan(candidate.spans, start, end);
    journal.record(registry.snapshot());
    registry.replace(candidate);
    registry.bump();
    return candidate;
}

RollbackResult Engine::rollback(i64 steps) {
    Snapshot target;
    if (!journal.restore(steps, target)) {
        throw Error{"ROLLBACK_RANGE"};
    }
    registry.restore(target);
    RollbackResult result;
    result.version = registry.version();
    result.count = registry.count();
    return result;
}
