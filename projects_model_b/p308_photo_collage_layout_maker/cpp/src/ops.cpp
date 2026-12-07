#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::apply_command(OperationEngine& engine,
                                     const string& command,
                                     const FieldMap& fields) {
    return engine.apply(command, fields);
}

vector<string> engine::OperationEngine::apply(const string& command, const FieldMap& fields) {
    if (command == "CREATE") {
        return create_layout(fields);
    }
    if (command == "PLACE") {
        return place_photo(fields);
    }
    if (command == "ADJUST") {
        return adjust_photo(fields);
    }
    if (command == "STYLE") {
        return style_photo(fields);
    }
    if (command == "ROLLBACK") {
        return rollback_state(fields);
    }
    throw ProtocolError(Status::Syntax);
}

vector<string> engine::OperationEngine::create_layout(const FieldMap& fields) {
    Template layout = make_template(fields);
    if (registry.has_template(layout.id)) {
        throw ProtocolError(Status::Exists);
    }
    journal.record(registry);
    registry.add_template(layout);
    return {"OK CREATE id=" + layout.id + " slots=" + to_string(layout.capacity)};
}

vector<string> engine::OperationEngine::place_photo(const FieldMap& fields) {
    if (fields.count("template") == 0) {
        throw ProtocolError(Status::Syntax);
    }
    Template layout = registry.get_template(fields.at("template"));
    Photo photo = make_photo(fields, layout);
    if (registry.has_photo(photo.id)) {
        throw ProtocolError(Status::Exists);
    }
    if (registry.slot_used(photo.template_id, photo.slot)) {
        throw ProtocolError(Status::Full);
    }
    journal.record(registry);
    registry.add_photo(photo);
    return {"OK PLACE id=" + photo.id + " template=" + photo.template_id +
            " slot=" + to_string(photo.slot) + " area=" + to_string(photo_area(photo))};
}

vector<string> engine::OperationEngine::adjust_photo(const FieldMap& fields) {
    require_exact(fields, {"id"}, {"x", "y", "w", "h"});
    Photo photo = registry.get_photo(fields.at("id"));
    Template layout = registry.get_template(photo.template_id);
    Photo candidate = adjusted_photo(photo, fields);
    check_frame(candidate.x, candidate.y, candidate.w, candidate.h,
                layout.canvas_w, layout.canvas_h);
    journal.record(registry);
    registry.replace_photo(candidate);
    return {"OK ADJUST id=" + candidate.id + " frame=" + frame_text(candidate) +
            " area=" + to_string(photo_area(candidate))};
}

vector<string> engine::OperationEngine::style_photo(const FieldMap& fields) {
    require_exact(fields, {"id", "border", "effect"});
    Photo photo = registry.get_photo(fields.at("id"));
    Photo candidate = styled_photo(photo, fields);
    journal.record(registry);
    registry.replace_photo(candidate);
    return {"OK STYLE id=" + candidate.id + " border=" + to_string(candidate.border) +
            " effect=" + candidate.effect};
}

vector<string> engine::OperationEngine::rollback_state(const FieldMap& fields) {
    require_exact(fields, {}, {"steps"});
    i64 steps = parse_int(fields.count("steps") > 0 ? fields.at("steps") : "1", 1, 100);
    pair<Registry, i64> result = journal.rollback(registry, steps);
    registry = result.first;
    return {"OK ROLLBACK steps=" + to_string(result.second) +
            " remaining=" + to_string(journal.remaining())};
}
