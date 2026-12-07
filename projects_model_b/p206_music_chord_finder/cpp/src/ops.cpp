#include "common.hpp"

namespace engine {
namespace {

Result success(const std::string &line) {
    return Result{Status::Ok, std::vector<std::string>{line}};
}

}  // namespace

Result OperationEngine::add(const Args &args) {
    const EventResult built = dom_build(args);
    if (built.event.has_value() == false) {
        return fail(built.status);
    }
    if (registry_.contains(built.event->id)) {
        return fail(Status::Exists);
    }
    journal_.record(registry_.snapshot());
    registry_.add(*built.event);
    return success("OK ADD " + dom_fields(*built.event));
}

Result OperationEngine::update(const Args &args) {
    const auto id_it = args.find("id");
    if (id_it == args.end()) {
        return fail(Status::BadArg);
    }
    i64 event_id = 0;
    if (!dom_number("id", id_it->second, event_id)) {
        return fail(Status::BadArg);
    }
    const auto base = registry_.get(event_id);
    if (base.has_value() == false) {
        return fail(Status::NotFound);
    }
    Args patch;
    for (const auto &pair : args) {
        if (pair.first != "id") {
            patch[pair.first] = pair.second;
        }
    }
    const EventResult changed = dom_patch(*base, patch);
    if (changed.event.has_value() == false) {
        return fail(changed.status);
    }
    journal_.record(registry_.snapshot());
    registry_.replace(*changed.event);
    return success("OK UPDATE " + dom_fields(*changed.event));
}

Result OperationEngine::remove(const Args &args) {
    if (args.size() != 1 || args.count("id") == 0) {
        return fail(Status::BadArg);
    }
    i64 event_id = 0;
    if (!dom_number("id", args.at("id"), event_id)) {
        return fail(Status::BadArg);
    }
    if (registry_.contains(event_id) == false) {
        return fail(Status::NotFound);
    }
    journal_.record(registry_.snapshot());
    registry_.remove(event_id);
    return success("OK REMOVE id=" + std::to_string(event_id)
        + " count=" + std::to_string(registry_.count()));
}

Result OperationEngine::inspect(const Args &args) {
    if (args.size() != 1 || args.count("id") == 0) {
        return fail(Status::BadArg);
    }
    i64 event_id = 0;
    if (!dom_number("id", args.at("id"), event_id)) {
        return fail(Status::BadArg);
    }
    const auto event = registry_.get(event_id);
    if (event.has_value() == false) {
        return fail(Status::NotFound);
    }
    return success(dom_render(*event));
}

Result OperationEngine::rollback(const Args &args) {
    if (args.size() != 1 || args.count("steps") == 0) {
        return fail(Status::BadArg);
    }
    i64 steps = 0;
    if (!lex_parse_int(args.at("steps"), 1, 64, steps)) {
        return fail(Status::BadArg);
    }
    return journal_.rollback(registry_, steps);
}

}  // namespace engine
