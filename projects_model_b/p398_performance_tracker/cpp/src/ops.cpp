#include "common.hpp"

namespace engine {

static OpResult success(std::string output) {
    return OpResult{true, std::move(output), ""};
}

static OpResult failure(std::string error) {
    return OpResult{false, "", std::move(error)};
}

OpResult OperationEngine::handle_register(const Args &args) {
    std::string error;
    if (!lex_check_keys(args, {"name", "sport"}, {"name", "sport"}, error)) {
        return failure(error);
    }
    std::string name;
    std::string sport;
    if (!lex_decode_word(args.at("name"), 24, name) ||
        !lex_decode_word(args.at("sport"), 24, sport)) {
        return failure("ARG");
    }
    if (registry.get(name) != nullptr) {
        return failure("EXISTS");
    }
    registry.add(dom_build(name, sport));
    return success("OK REGISTER name=" + name + " sport=" + sport);
}

OpResult OperationEngine::handle_update(const Args &args) {
    std::string error;
    if (!lex_check_keys(args, {"player", "metric", "value"},
                        {"player", "metric", "value"}, error)) {
        return failure(error);
    }
    std::string name;
    std::string metric;
    i64 value = 0;
    if (!lex_decode_word(args.at("player"), 24, name) ||
        !lex_metric_name(args, metric) ||
        !lex_bounded(args, "value", 0, 100, value, error)) {
        return failure("ARG");
    }
    Player *player = registry.require(name);
    if (player == nullptr) {
        return failure("NOT_FOUND");
    }
    Player before = *player;
    player->metrics[dom_metric_index(metric)] = value;
    registry.note_update();
    journal.record(before, *player);
    return success("OK UPDATE player=" + name + " metric=" + metric +
                   " value=" + std::to_string(value) +
                   " total=" + std::to_string(player->total()));
}

OpResult OperationEngine::handle_remove(const Args &args) {
    std::string error;
    if (!lex_check_keys(args, {"player"}, {"player"}, error)) {
        return failure(error);
    }
    std::string name;
    if (!lex_decode_word(args.at("player"), 24, name)) {
        return failure("ARG");
    }
    if (registry.require(name) == nullptr) {
        return failure("NOT_FOUND");
    }
    registry.remove(name);
    journal.clear(name);
    return success("OK REMOVE player=" + name);
}

OpResult OperationEngine::handle_rollback(const Args &args) {
    std::string error;
    if (!lex_check_keys(args, {"player", "steps"}, {"player", "steps"}, error)) {
        return failure(error);
    }
    std::string name;
    i64 steps = 0;
    if (!lex_decode_word(args.at("player"), 24, name) ||
        !lex_bounded(args, "steps", 1, 100, steps, error)) {
        return failure("ARG");
    }
    Player *player = registry.require(name);
    if (player == nullptr) {
        return failure("NOT_FOUND");
    }
    std::size_t actual = journal.rollback(*player, static_cast<std::size_t>(steps));
    return success("OK ROLLBACK player=" + name +
                   " steps=" + std::to_string(actual) +
                   " total=" + std::to_string(player->total()));
}

} // namespace engine
