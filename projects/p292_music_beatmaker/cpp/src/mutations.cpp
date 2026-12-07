#include "app.hpp"

std::string addHit(App &app, const std::string &id, const std::string &sound,
                   int step, int velocity) {
    if (findHit(app, id) != nullptr) {
        return "DUP";
    }
    if (static_cast<int>(app.hits.size()) >= MAX_HITS) {
        return "CAP";
    }
    Hit hit;
    hit.id = id;
    hit.sound = sound;
    hit.step = step;
    hit.vel = velocity;
    if (!putHit(app, hit)) {
        return "CAP";
    }
    pushUndo(app, KIND_ADD, id, nullptr);
    return "";
}

std::string setHit(App &app, const std::string &id, const std::string &field,
                   const std::string &soundValue, int numberValue) {
    Hit *hit = findHit(app, id);
    if (hit == nullptr) {
        return "NOTFOUND";
    }
    Hit old = *hit;
    if (field == "sound") {
        hit->sound = soundValue;
    } else if (field == "step") {
        hit->step = numberValue;
    } else if (field == "vel") {
        hit->vel = numberValue;
    } else {
        return "FIELD";
    }
    pushUndo(app, KIND_SET, id, &old);
    return "";
}

std::string deleteHit(App &app, const std::string &id) {
    Hit *hit = findHit(app, id);
    if (hit == nullptr) {
        return "NOTFOUND";
    }
    Hit old = *hit;
    dropHit(app, id);
    pushUndo(app, KIND_DEL, id, &old);
    return "";
}

void changeConfig(App &app, int bpm, int swing, int grid) {
    app.bpm = bpm;
    app.swing = swing;
    app.grid = grid;
}
