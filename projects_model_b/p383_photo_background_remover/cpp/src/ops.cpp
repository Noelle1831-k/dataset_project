// Stateful commands and policy triggers for the background remover.

#include "common.hpp"

namespace engine {
using namespace std;

OperationEngine::OperationEngine(Registry& registry) : registry_(registry) {}

JournalLog& OperationEngine::logFor(const string& pid) {
    auto it = journals_.find(pid);
    if (it == journals_.end()) {
        journals_.emplace(pid, JournalLog());
    }
    return journals_[pid];
}

void OperationEngine::commit(Photo& photo) {
    photo.version += 1;
    logFor(photo.pid).push(photo);
}

vector<string> OperationEngine::load(const vector<string>& tokens) {
    if (tokens.size() != 5) {
        return {ERR_SYNTAX};
    }
    string pid;
    i64 w = 0;
    i64 h = 0;
    i64 bg = 0;
    if (!parseId(tokens[1], pid) ||
        !parseRange(tokens[2], 1, MAX_DIM, w) ||
        !parseRange(tokens[3], 1, MAX_DIM, h) ||
        !parseRange(tokens[4], 0, 255, bg)) {
        return {ERR_BAD_ARG};
    }
    if (registry_.find(pid) != nullptr) {
        return {ERR_DUP_ID};
    }
    Photo photo = buildPhoto(pid, static_cast<int>(w), static_cast<int>(h), bg);
    registry_.add(photo);
    logFor(pid).push(photo);
    return {"OK LOAD " + pid + " w=" + to_string(w) + " h=" + to_string(h) +
            " pixels=" + to_string(w * h) + " bg=" + to_string(bg)};
}

vector<string> OperationEngine::paint(const vector<string>& tokens) {
    if (tokens.size() != 5) {
        return {ERR_SYNTAX};
    }
    string pid;
    bool validId = parseId(tokens[1], pid);
    Photo* photo = registry_.find(pid);
    if (photo == nullptr) {
        return {validId ? ERR_NO_PHOTO : ERR_BAD_ARG};
    }
    i64 x = 0;
    i64 y = 0;
    i64 color = 0;
    if (!parseInteger(tokens[2], x) || !parseInteger(tokens[3], y) ||
        !parseInteger(tokens[4], color)) {
        return {ERR_BAD_ARG};
    }
    const int ix = static_cast<int>(x);
    const int iy = static_cast<int>(y);
    if (!photo->inside(ix, iy) || !validColor(color)) {
        return {ERR_BAD_ARG};
    }
    photo->colors[static_cast<size_t>(photo->index(ix, iy))] = color;
    commit(*photo);
    return {"OK PAINT " + pid + " x=" + to_string(x) + " y=" + to_string(y) +
            " c=" + to_string(color) + " version=" + to_string(photo->version)};
}

vector<string> OperationEngine::mask(const vector<string>& tokens) {
    if (tokens.size() != 5) {
        return {ERR_SYNTAX};
    }
    string pid;
    bool validId = parseId(tokens[1], pid);
    Photo* photo = registry_.find(pid);
    if (photo == nullptr) {
        return {validId ? ERR_NO_PHOTO : ERR_BAD_ARG};
    }
    i64 x = 0;
    i64 y = 0;
    i64 value = 0;
    if (!parseInteger(tokens[2], x) || !parseInteger(tokens[3], y) ||
        !parseInteger(tokens[4], value)) {
        return {ERR_BAD_ARG};
    }
    const int ix = static_cast<int>(x);
    const int iy = static_cast<int>(y);
    if (!photo->inside(ix, iy) || value < 0 || value > 1) {
        return {ERR_BAD_ARG};
    }
    photo->masks[static_cast<size_t>(photo->index(ix, iy))] = static_cast<int>(value);
    commit(*photo);
    return {"OK MASK " + pid + " x=" + to_string(x) + " y=" + to_string(y) +
            " v=" + to_string(value) + " subject=" +
            to_string(subjectCount(*photo)) + " version=" + to_string(photo->version)};
}

int OperationEngine::cutout(Photo& photo) {
    int changed = 0;
    for (size_t i = 0; i < photo.colors.size(); ++i) {
        if (photo.masks[i] == 0 && photo.colors[i] != TRANSPARENT) {
            photo.colors[i] = TRANSPARENT;
            changed += 1;
        }
    }
    return changed;
}

int OperationEngine::replace(Photo& photo, i64 color) {
    int changed = 0;
    for (size_t i = 0; i < photo.colors.size(); ++i) {
        if (photo.masks[i] == 0 && photo.colors[i] != color) {
            photo.colors[i] = color;
            changed += 1;
        }
    }
    return changed;
}

int OperationEngine::refine(Photo& photo, int radius) {
    const vector<int> oldMasks = photo.masks;
    int changed = 0;
    for (int y = 0; y < photo.h; ++y) {
        for (int x = 0; x < photo.w; ++x) {
            if (oldMasks[static_cast<size_t>(y * photo.w + x)] != 1) {
                continue;
            }
            bool fringe = false;
            for (int dy = -radius; dy <= radius && !fringe; ++dy) {
                for (int dx = -radius; dx <= radius; ++dx) {
                    const int nx = x + dx;
                    const int ny = y + dy;
                    if (photo.inside(nx, ny) &&
                        oldMasks[static_cast<size_t>(ny * photo.w + nx)] == 0) {
                        fringe = true;
                        break;
                    }
                }
            }
            if (fringe) {
                photo.masks[static_cast<size_t>(y * photo.w + x)] = 0;
                changed += 1;
            }
        }
    }
    return changed;
}

vector<string> OperationEngine::apply(const vector<string>& tokens) {
    if (tokens.size() < 3 || tokens.size() > 4) {
        return {ERR_SYNTAX};
    }
    string pid;
    bool validId = parseId(tokens[1], pid);
    Photo* photo = registry_.find(pid);
    if (photo == nullptr) {
        return {validId ? ERR_NO_PHOTO : ERR_BAD_ARG};
    }
    string mode;
    if (!modeOf(tokens[2], mode)) {
        return {ERR_BAD_MODE};
    }
    const bool hasArg = tokens.size() == 4;
    int changed = 0;
    if (mode == "CUTOUT") {
        if (hasArg) {
            return {ERR_BAD_ARG};
        }
        changed = cutout(*photo);
    } else if (mode == "REFINE") {
        i64 radius = 0;
        if (!hasArg || !parseRange(tokens[3], 1, 8, radius)) {
            return {ERR_BAD_ARG};
        }
        changed = refine(*photo, static_cast<int>(radius));
    } else {
        i64 color = 0;
        if (!hasArg || !parseRange(tokens[3], 0, 255, color)) {
            return {ERR_BAD_ARG};
        }
        changed = replace(*photo, color);
    }
    commit(*photo);
    vector<string> lines = {"OK APPLY " + pid + " mode=" + mode +
                            " changed=" + to_string(changed) +
                            " version=" + to_string(photo->version)};
    if (subjectCount(*photo) == 0) {
        lines.push_back("ALERT EMPTY_SUBJECT " + pid);
    }
    return lines;
}

vector<string> OperationEngine::rollback(const vector<string>& tokens) {
    if (tokens.size() != 3) {
        return {ERR_SYNTAX};
    }
    string pid;
    bool validId = parseId(tokens[1], pid);
    Photo* photo = registry_.find(pid);
    if (photo == nullptr) {
        return {validId ? ERR_NO_PHOTO : ERR_BAD_ARG};
    }
    i64 steps = 0;
    if (!parseInteger(tokens[2], steps) || steps < 1) {
        return {ERR_BAD_ARG};
    }
    if (!logFor(pid).rollback(*photo, static_cast<int>(steps))) {
        return {ERR_NO_HISTORY};
    }
    return {"OK ROLLBACK " + pid + " steps=" + to_string(steps) +
            " version=" + to_string(photo->version) + " subject=" +
            to_string(subjectCount(*photo))};
}

}  // namespace engine
