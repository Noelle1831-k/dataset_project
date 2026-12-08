#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::define(const Fields &fields) const {
    reject_unknown(fields, {"id", "motif", "scale", "rotation", "opacity", "blend", "tiles"});
    Pattern pattern = build_pattern(fields);
    if (registry_.has(pattern.pid)) fail("ERR_EXISTS");
    journal_.capture(registry_);
    registry_.add(pattern);
    return {"OK DEFINE id=" + pattern.pid + " rev=" + to_string(pattern.rev) +
            " score=" + to_string(pattern.score) + " alert=" + alert_label(pattern.score, pattern.opacity)};
}

vector<string> OperationEngine::update(const Fields &fields) const {
    reject_unknown(fields, {"id", "motif", "scale", "rotation", "opacity", "blend", "tiles"});
    const string pid = decode_id(require_field(fields, "id"));
    if (fields.values.size() == 1) fail("ERR_ARG");
    const Pattern *found = registry_.get(pid);
    if (found == nullptr) fail("ERR_NOT_FOUND");
    const Pattern &current = *found;
    string motif = current.motif;
    string blend = current.blend;
    i64 scale = current.scale;
    i64 rotation = current.rotation;
    i64 opacity = current.opacity;
    i64 tiles = current.tiles;
    if (has_field(fields, "motif")) motif = decode_choice(fields.values.at("motif"), {"dot", "stripe", "wave", "grid"});
    if (has_field(fields, "blend")) blend = decode_choice(fields.values.at("blend"), {"normal", "multiply", "screen"});
    if (has_field(fields, "scale")) scale = decode_int(fields.values.at("scale"), 10, 1000);
    if (has_field(fields, "rotation")) rotation = decode_int(fields.values.at("rotation"), -180, 180);
    if (has_field(fields, "opacity")) opacity = decode_int(fields.values.at("opacity"), 0, 10000);
    if (has_field(fields, "tiles")) tiles = decode_int(fields.values.at("tiles"), 1, 64);
    journal_.capture(registry_);
    Pattern next = revise_pattern(current, motif, scale, rotation, opacity, blend, tiles);
    registry_.replace(next);
    return {"OK UPDATE id=" + next.pid + " rev=" + to_string(next.rev) +
            " score=" + to_string(next.score) + " alert=" + alert_label(next.score, next.opacity)};
}

vector<string> OperationEngine::remove(const Fields &fields) const {
    reject_unknown(fields, {"id"});
    const string pid = decode_id(require_field(fields, "id"));
    if (!registry_.has(pid)) fail("ERR_NOT_FOUND");
    journal_.capture(registry_);
    registry_.remove(pid);
    return {"OK REMOVE id=" + pid};
}

vector<string> OperationEngine::rollback(const Fields &fields) const {
    reject_unknown(fields, {"steps"});
    const i64 steps = decode_int(require_field(fields, "steps"), 1, 100000);
    if (!journal_.rollback(registry_, static_cast<size_t>(steps))) fail("ERR_ROLLBACK_RANGE");
    return {"OK ROLLBACK steps=" + to_string(steps) + " remaining=" + to_string(journal_.remaining())};
}
