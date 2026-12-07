#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::registerClip(const vector<string> &args) {
    if (args.size() != 4) {
        return {"ERR ARGS"};
    }
    string clipId;
    string tag;
    i64 duration = 0;
    i64 motion = 0;
    bool idOk = decodeClipId(args[0], clipId);
    bool durationOk = decodeInt(args[1], duration);
    bool motionOk = decodeInt(args[2], motion);
    bool tagOk = decodeTag(args[3], tag);
    if (!idOk || !durationOk || !motionOk || !tagOk) {
        return {"ERR SYNTAX"};
    }
    if (!inRange(duration, MIN_DURATION_MS, MAX_DURATION_MS)) {
        return {"ERR RANGE"};
    }
    if (!inRange(motion, MIN_MOTION, MAX_MOTION)) {
        return {"ERR RANGE"};
    }
    if (registry->hasClip(clipId)) {
        return {"ERR DUPLICATE"};
    }
    if (registry->clipCount() >= MAX_CLIPS) {
        return {"ERR LIMIT"};
    }
    journal->record(registry->snapshot());
    registry->addClip(makeClip(clipId, duration, motion, tag));
    vector<string> lines;
    lines.push_back("OK REGISTER id=" + clipId + " clips=" + to_string(registry->clipCount()));
    if (motion >= 900) {
        lines.push_back("ALERT HIGH_MOTION id=" + clipId + " motion=" + to_string(motion) +
                        " band=" + motionBand(motion));
    }
    return lines;
}

vector<string> OperationEngine::removeClip(const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    string clipId;
    if (!decodeClipId(args[0], clipId)) {
        return {"ERR SYNTAX"};
    }
    if (!registry->hasClip(clipId)) {
        return {"ERR NOT_FOUND"};
    }
    journal->record(registry->snapshot());
    registry->dropClip(clipId);
    return {"OK REMOVE id=" + clipId + " clips=" + to_string(registry->clipCount()) +
            " cells=" + to_string(registry->cellCount())};
}

vector<string> OperationEngine::setGrid(const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    i64 rows = 0;
    i64 cols = 0;
    if (!decodeInt(args[0], rows) || !decodeInt(args[1], cols)) {
        return {"ERR SYNTAX"};
    }
    if (!fitsGrid(rows, cols)) {
        return {"ERR RANGE"};
    }
    journal->record(registry->snapshot());
    i64 dropped = registry->resize(rows, cols);
    return {"OK GRID rows=" + to_string(rows) + " cols=" + to_string(cols) +
            " cells=" + to_string(registry->capacity()) +
            " filled=" + to_string(registry->cellCount()) + " dropped=" + to_string(dropped)};
}

vector<string> OperationEngine::layer(const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    i64 index = 0;
    string clipId;
    if (!decodeInt(args[0], index) || !decodeClipId(args[1], clipId)) {
        return {"ERR SYNTAX"};
    }
    if (index >= registry->capacity()) {
        return {"ERR RANGE"};
    }
    if (!registry->hasClip(clipId)) {
        return {"ERR NOT_FOUND"};
    }
    journal->record(registry->snapshot());
    i64 previous = registry->place(index, clipId);
    i64 moved = (previous >= 0 && previous != index) ? 1 : 0;
    return {"OK LAYER cell=" + to_string(index) + " id=" + clipId +
            " filled=" + to_string(registry->cellCount()) + " moved=" + to_string(moved)};
}

vector<string> OperationEngine::filter(const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    i64 floor = 0;
    if (!decodeInt(args[0], floor)) {
        return {"ERR SYNTAX"};
    }
    if (!inRange(floor, MIN_MOTION, MAX_MOTION)) {
        return {"ERR RANGE"};
    }
    string tag = args[1];
    if (tag != TAG_ANY) {
        string decodedTag;
        if (!decodeTag(tag, decodedTag)) {
            return {"ERR SYNTAX"};
        }
        tag = decodedTag;
    }
    vector<Clip> found = filterClips(registry->clips, floor, tag);
    if (found.empty()) {
        return {"EMPTY FILTER min_motion=" + to_string(floor) + " tag=" + tag + " matched=0"};
    }
    vector<string> lines;
    lines.push_back(formatFilter(floor, tag, static_cast<i64>(found.size())));
    for (size_t i = 0; i < found.size(); ++i) {
        lines.push_back(formatMatch(found[i], registry->cellOf(found[i].id)));
    }
    return lines;
}

vector<string> OperationEngine::render(const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    i64 speed = 0;
    if (!decodeInt(args[0], speed)) {
        return {"ERR SYNTAX"};
    }
    if (!inRange(speed, MIN_SPEED_BP, MAX_SPEED_BP)) {
        return {"ERR RANGE"};
    }
    if (registry->cellCount() == 0) {
        return {"ERR EMPTY"};
    }
    vector<Effect> effects = cellEffects(*registry, speed);
    RenderStats stats = summarize(effects, registry->capacity());
    vector<string> lines;
    lines.push_back(formatRender(stats, speed));
    vector<Effect> top = topRows(effects, 3);
    for (size_t i = 0; i < top.size(); ++i) {
        lines.push_back(formatTop(static_cast<i64>(i + 1), top[i]));
    }
    return lines;
}

vector<string> OperationEngine::rollback(const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    i64 steps = 0;
    if (!decodeInt(args[0], steps)) {
        return {"ERR SYNTAX"};
    }
    if (steps < 1) {
        return {"ERR RANGE"};
    }
    Snapshot snap;
    if (!journal->rollback(steps, snap)) {
        return {"ERR EMPTY"};
    }
    registry->restore(snap);
    return {"OK ROLLBACK steps=" + to_string(steps) + " depth=" + to_string(journal->depth()) +
            " clips=" + to_string(registry->clipCount()) +
            " cells=" + to_string(registry->cellCount())};
}
