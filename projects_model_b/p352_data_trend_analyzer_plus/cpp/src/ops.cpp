#include "common.hpp"

#include <sstream>

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

CommandResult OperationEngine::register_series(const Args &args) {
    Status status = require_args(args, {"id", "label"}, {"id", "label"});
    if (status != Status::Ok) {
        return {status, {}};
    }
    Series series;
    if (!make_series(args.at("id"), args.at("label"), series)) {
        return {Status::BadId, {}};
    }
    status = registry_.add(series);
    if (status != Status::Ok) {
        return {status, {}};
    }
    journal_.record_register(series.id);
    ostringstream out;
    out << "OK REGISTER id=" << series.id << " label=" << series.label;
    return {Status::Ok, {out.str()}};
}

CommandResult OperationEngine::ingest(const Args &args) {
    Status status = require_args(args, {"id", "value"}, {"id", "value"});
    if (status != Status::Ok) {
        return {status, {}};
    }
    if (!valid_id(args.at("id"))) {
        return {Status::BadId, {}};
    }
    Series *series = registry_.find_mutable(args.at("id"));
    if (series == nullptr) {
        return {Status::NotFound, {}};
    }
    i64 value = 0;
    status = parse_value(args.at("value"), value);
    if (status != Status::Ok) {
        return {status, {}};
    }
    if (!append_value(*series, value)) {
        return {Status::Limit, {}};
    }
    journal_.record_ingest(series->id);
    ostringstream out;
    out << "OK INGEST id=" << series->id << " n=" << series->values.size()
        << " value=" << series->values.back();
    return {Status::Ok, {out.str()}};
}

CommandResult OperationEngine::revise(const Args &args) {
    Status status = require_args(args, {"id", "point", "value"},
                                 {"id", "point", "value"});
    if (status != Status::Ok) {
        return {status, {}};
    }
    if (!valid_id(args.at("id"))) {
        return {Status::BadId, {}};
    }
    Series *series = registry_.find_mutable(args.at("id"));
    if (series == nullptr) {
        return {Status::NotFound, {}};
    }
    if (series->values.empty()) {
        return {Status::Empty, {}};
    }
    i64 point_value = 0;
    status = parse_integer(args.at("point"), 1, MAX_POINTS, point_value);
    if (status != Status::Ok) {
        return {status, {}};
    }
    if (point_value > static_cast<i64>(series->values.size())) {
        return {Status::Range, {}};
    }
    i64 value = 0;
    status = parse_value(args.at("value"), value);
    if (status != Status::Ok) {
        return {status, {}};
    }
    const size_t point = static_cast<size_t>(point_value);
    const i64 old_value = series->values[point - 1];
    series->values[point - 1] = value;
    journal_.record_revise(series->id, static_cast<int>(point - 1), old_value);
    ostringstream out;
    out << "OK REVISE id=" << series->id << " point=" << point
        << " value=" << value << " n=" << series->values.size();
    return {Status::Ok, {out.str()}};
}

CommandResult OperationEngine::rollback(const Args &args) {
    Status status = require_args(args, {"steps"}, {"steps"});
    if (status != Status::Ok) {
        return {status, {}};
    }
    if (journal_.size() == 0) {
        return {Status::Empty, {}};
    }
    int steps = 0;
    status = parse_steps(args.at("steps"), steps);
    if (status != Status::Ok) {
        return {status, {}};
    }
    if (static_cast<size_t>(steps) > journal_.size()) {
        return {Status::Range, {}};
    }
    journal_.undo(registry_, static_cast<size_t>(steps));
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps << " undone=" << steps;
    return {Status::Ok, {out.str()}};
}
