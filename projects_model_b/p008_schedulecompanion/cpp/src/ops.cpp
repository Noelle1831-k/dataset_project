#include "common.hpp"

namespace engine {

namespace {

bool decodeScalar(const PairSet &args, const std::string &key, i64 lo, i64 hi, i64 *out,
                  std::string *error) {
    const std::string *raw = args.find(key);
    Decoded decoded = parseInt(raw == NULL ? std::string() : *raw, lo, hi, key);
    if (!decoded.ok) {
        *error = decoded.error;
        return false;
    }
    *out = decoded.value;
    return true;
}

bool decodeText(const PairSet &args, const std::string &key, std::size_t limit,
                std::string *out, std::string *error) {
    const std::string *raw = args.find(key);
    WordResult decoded = parseWord(raw == NULL ? std::string() : *raw, key, limit);
    if (!decoded.ok) {
        *error = decoded.error;
        return false;
    }
    *out = decoded.value;
    return true;
}

bool present(const PairSet &args, const std::string &key) {
    return args.has(key);
}

}  // namespace

OperationEngine::OperationEngine() : registry_(), journal_(), revision_(1), alerts_(0) {}

Registry &OperationEngine::registry() {
    return registry_;
}

const Registry &OperationEngine::registry() const {
    return registry_;
}

JournalLog &OperationEngine::journal() const {
    return journal_;
}

i64 OperationEngine::revision() const {
    return revision_;
}

i64 OperationEngine::alerts() const {
    return alerts_;
}

void OperationEngine::mutate() {
    journal_.record(registry_.snapshot(), revision_);
    revision_ += 1;
}

Outcome OperationEngine::add(const PairSet &args) {
    Outcome out;
    const char *required[] = {"id", "pri", "dur", "due", "tag"};
    for (const char *key : required) {
        if (!present(args, key)) {
            out.code = "BAD_ARG missing " + std::string(key);
            return out;
        }
    }
    std::string tid;
    std::string tag;
    i64 pri = 0;
    i64 dur = 0;
    i64 due = 0;
    std::string error;
    if (!decodeText(args, "id", ID_MAX, &tid, &error)
        || !decodeScalar(args, "pri", PRI_MIN, PRI_MAX, &pri, &error)
        || !decodeScalar(args, "dur", DUR_MIN, DUR_MAX, &dur, &error)
        || !decodeScalar(args, "due", DUE_MIN, DUE_MAX, &due, &error)
        || !decodeText(args, "tag", TAG_MAX, &tag, &error)) {
        out.code = "BAD_ARG " + error;
        return out;
    }
    Task task(tid, pri, dur, due, tag);
    const std::string detail = checkInvariants(task);
    if (!detail.empty()) {
        out.code = "BAD_ARG " + detail;
        return out;
    }
    if (registry_.has(task.tid)) {
        out.code = "DUPLICATE " + task.tid;
        return out;
    }
    mutate();
    registry_.insert(task);
    if (task.band() == "NOW") {
        alerts_ += 1;
    }
    out.ok = true;
    out.lines.push_back("OK ADD " + task.tid + " score=" + std::to_string(task.score()));
    return out;
}

Outcome OperationEngine::update(const PairSet &args) {
    Outcome out;
    std::string error;
    if (!present(args, "id")) {
        out.code = "BAD_ARG missing id";
        return out;
    }
    std::string tid;
    if (!decodeText(args, "id", ID_MAX, &tid, &error)) {
        out.code = "BAD_ARG " + error;
        return out;
    }
    bool hasPri = present(args, "pri");
    bool hasDur = present(args, "dur");
    bool hasDue = present(args, "due");
    bool hasTag = present(args, "tag");
    i64 pri = 0;
    i64 dur = 0;
    i64 due = 0;
    std::string tag;
    if ((hasPri && !decodeScalar(args, "pri", PRI_MIN, PRI_MAX, &pri, &error))
        || (hasDur && !decodeScalar(args, "dur", DUR_MIN, DUR_MAX, &dur, &error))
        || (hasDue && !decodeScalar(args, "due", DUE_MIN, DUE_MAX, &due, &error))
        || (hasTag && !decodeText(args, "tag", TAG_MAX, &tag, &error))) {
        out.code = "BAD_ARG " + error;
        return out;
    }
    if (!hasPri && !hasDur && !hasDue && !hasTag) {
        out.code = "BAD_ARG empty";
        return out;
    }
    const Task *previous = registry_.get(tid);
    if (previous == NULL) {
        out.code = "NOT_FOUND " + tid;
        return out;
    }
    Task merged(tid, hasPri ? pri : previous->pri, hasDur ? dur : previous->dur,
                hasDue ? due : previous->due, hasTag ? tag : previous->tag);
    const std::string detail = checkInvariants(merged);
    if (!detail.empty()) {
        out.code = "BAD_ARG " + detail;
        return out;
    }
    mutate();
    registry_.replace(merged);
    out.ok = true;
    out.lines.push_back("OK UPDATE " + tid + " score=" + std::to_string(merged.score()));
    return out;
}

Outcome OperationEngine::remove(const PairSet &args) {
    Outcome out;
    if (!present(args, "id")) {
        out.code = "BAD_ARG missing id";
        return out;
    }
    std::string tid;
    std::string error;
    if (!decodeText(args, "id", ID_MAX, &tid, &error)) {
        out.code = "BAD_ARG " + error;
        return out;
    }
    if (!registry_.has(tid)) {
        out.code = "NOT_FOUND " + tid;
        return out;
    }
    mutate();
    Task removed;
    registry_.erase(tid, &removed);
    out.ok = true;
    out.lines.push_back("OK REMOVE " + tid + " remaining=" + std::to_string(registry_.size()));
    return out;
}

Outcome OperationEngine::plan(const PairSet &args) {
    Outcome out;
    std::string error;
    i64 budget = 0;
    if (!decodeScalar(args, "budget", 5, 2400, &budget, &error)) {
        out.code = "BAD_ARG " + error;
        return out;
    }
    i64 remaining = budget;
    i64 used = 0;
    i64 skipped = 0;
    i64 start = 0;
    std::vector<Task> ranked = registry_.all();
    std::sort(ranked.begin(), ranked.end(), taskLess);
    std::vector<std::string> slots;
    for (const auto &task : ranked) {
        if (task.dur > remaining) {
            skipped += 1;
            continue;
        }
        slots.push_back("SLOT " + task.tid + " start=" + std::to_string(start) + " end="
                        + std::to_string(start + task.dur) + " pri=" + std::to_string(task.pri));
        start += task.dur;
        used += task.dur;
        remaining -= task.dur;
    }
    const i64 util = (used * 10000) / budget;
    out.ok = true;
    out.lines.push_back("PLAN budget=" + std::to_string(budget) + " used=" + std::to_string(used)
                        + " skipped=" + std::to_string(skipped) + " util=" + std::to_string(util));
    out.lines.insert(out.lines.end(), slots.begin(), slots.end());
    out.lines.push_back("END used=" + std::to_string(used));
    return out;
}

Outcome OperationEngine::rollback(const PairSet &args) {
    Outcome out;
    std::string error;
    i64 steps = 0;
    if (!decodeScalar(args, "steps", 1, static_cast<i64>(JournalLog::LIMIT), &steps, &error)) {
        out.code = "BAD_ARG " + error;
        return out;
    }
    std::vector<Task> restored;
    i64 revision = revision_;
    if (!journal_.rollback(static_cast<std::size_t>(steps), &restored, &revision)) {
        out.code = "ROLLBACK_RANGE steps=" + std::to_string(steps)
                   + " avail=" + std::to_string(journal_.depth());
        return out;
    }
    registry_.restore(restored);
    revision_ = revision;
    out.ok = true;
    out.lines.push_back("OK ROLLBACK " + std::to_string(steps) + " rev="
                        + std::to_string(revision_));
    return out;
}

}  // namespace engine
