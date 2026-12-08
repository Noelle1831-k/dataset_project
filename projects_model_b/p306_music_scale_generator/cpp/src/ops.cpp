#include "common.hpp"
using namespace std;
using namespace engine;

OperationResult OperationEngine::create(const Params &params) {
    require_keys(params, {"id", "root", "scale", "tempo"}, {"id", "root", "scale"});
    string entity_id = id_arg(params);
    int root = parse_root(text_arg(params, "root"));
    string scale = lower_arg(params, "scale");
    int tempo = bounded_int(params, "tempo", 40, 240, 100);
    ScaleEntity entity = build_entity(entity_id, root, scale, tempo);
    if (registry.get(entity_id) != nullptr) {
        throw CommandError("DUPLICATE");
    }
    journal.record(registry.snapshot());
    registry.add(entity);
    OperationResult result;
    result.action = "CREATED";
    result.entity = entity;
    return result;
}

OperationResult OperationEngine::transpose(const Params &params) {
    require_keys(params, {"id", "by"}, {"id", "by"});
    string entity_id = id_arg(params);
    int semitones = bounded_int(params, "by", -24, 24);
    ScaleEntity shifted = transpose_entity(registry.require(entity_id), semitones);
    journal.record(registry.snapshot());
    registry.replace(shifted);
    OperationResult result;
    result.action = "TRANSPOSED";
    result.entity = shifted;
    result.by = semitones;
    return result;
}

OperationResult OperationEngine::remove(const Params &params) {
    require_keys(params, {"id"}, {"id"});
    string entity_id = id_arg(params);
    ScaleEntity prior = registry.require(entity_id);
    journal.record(registry.snapshot());
    registry.remove(entity_id);
    OperationResult result;
    result.action = "REMOVED";
    result.entity = prior;
    result.remaining = static_cast<int>(registry.count());
    return result;
}

OperationResult OperationEngine::rollback(const Params &params) {
    require_keys(params, {"steps"}, {"steps"});
    int steps = bounded_int(params, "steps", 0, 1000);
    journal.peek_steps(steps);
    for (int index = 0; index < steps; ++index) {
        registry.restore(journal.restore_last());
    }
    OperationResult result;
    result.action = "ROLLBACK";
    result.steps = steps;
    result.entity_count = static_cast<int>(registry.count());
    return result;
}
