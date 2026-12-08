#include "common.hpp"

#include <string>
#include <vector>

namespace engine {

std::size_t OperationEngine::revision() const {
    return journal_.revision();
}

std::size_t OperationEngine::commit_clip(const Clip &clip) {
    registry.put(clip);
    return journal_.commit(registry.snapshot());
}

std::vector<std::string> OperationEngine::register_clip(
    const std::string &id, const std::string &source, i64 start_ms,
    i64 end_ms, int priority, i64 score_bp) {
    Clip clip;
    const Status status = make_clip(
        id, source, start_ms, end_ms, priority, score_bp, clip
    );
    if (status != Status::Ok) {
        return {"ERR " + status_code(status)};
    }
    if (registry.has(id)) {
        return {"ERR EXISTS"};
    }
    const std::size_t rev = commit_clip(clip);
    std::vector<std::string> lines = {
        "OK REGISTER id=" + id + " rev=" + std::to_string(rev) +
        " len=" + std::to_string(clip.length_ms())
    };
    if (clip.is_long()) {
        lines.push_back(
            "ALERT LONG_CLIP id=" + id +
            " len=" + std::to_string(clip.length_ms())
        );
    }
    return lines;
}

std::vector<std::string> OperationEngine::update_clip(
    const std::string &id, i64 start_ms, i64 end_ms,
    int priority, i64 score_bp) {
    const Clip *existing = registry.get(id);
    const std::string source = existing == nullptr ? "" : existing->source;
    Clip clip;
    const Status status = make_clip(
        id, source, start_ms, end_ms, priority, score_bp, clip
    );
    if (status != Status::Ok) {
        return {"ERR " + status_code(status)};
    }
    if (existing == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    const std::size_t rev = commit_clip(clip);
    std::vector<std::string> lines = {
        "OK UPDATE id=" + id + " rev=" + std::to_string(rev) +
        " len=" + std::to_string(clip.length_ms())
    };
    if (clip.is_long()) {
        lines.push_back(
            "ALERT LONG_CLIP id=" + id +
            " len=" + std::to_string(clip.length_ms())
        );
    }
    return lines;
}

std::vector<std::string> OperationEngine::remove_clip(const std::string &id) {
    if (!registry.has(id)) {
        return {"ERR NOT_FOUND"};
    }
    registry.remove(id);
    const std::size_t rev = journal_.commit(registry.snapshot());
    return {"OK REMOVE id=" + id + " rev=" + std::to_string(rev)};
}

std::vector<std::string> OperationEngine::rollback(i64 target) {
    ClipMap selected;
    if (!journal_.rollback(target, selected)) {
        return {"ERR RANGE"};
    }
    const std::size_t count = registry.restore(selected);
    return {
        "OK ROLLBACK rev=" + std::to_string(target) +
        " count=" + std::to_string(count)
    };
}

}  // namespace engine
