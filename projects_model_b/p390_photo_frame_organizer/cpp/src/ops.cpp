#include "common.hpp"

using namespace std;

namespace engine {

vector<string> OperationEngine::register_frame(const Pairs &pairs) {
    Frame frame = build_frame(pairs);
    if (registry_.contains(frame.id)) throw ParseError(Status::Conflict);
    registry_.put(frame);
    i64 version_number = journal_.record(registry_, "register");
    return {"OK REGISTERED id=" + frame.id + " version=" +
            to_string(version_number) + " total=" + to_string(registry_.count())};
}

vector<string> OperationEngine::update_frame(const Pairs &pairs) {
    if (pairs.count("id") == 0) throw ParseError(Status::BadArg);
    const Frame *current = registry_.get(pairs.at("id"));
    if (current == nullptr) throw ParseError(Status::NotFound);
    Frame changed = apply_update(*current, pairs);
    registry_.put(changed);
    i64 version_number = journal_.record(registry_, "update");
    return {"OK UPDATED id=" + pairs.at("id") + " version=" + to_string(version_number)};
}

vector<string> OperationEngine::remove_frame(const Pairs &pairs) {
    if (pairs.size() != 1 || pairs.count("id") == 0) throw ParseError(Status::BadArg);
    if (registry_.get(pairs.at("id")) == nullptr) throw ParseError(Status::NotFound);
    registry_.remove(pairs.at("id"));
    i64 version_number = journal_.record(registry_, "remove");
    return {"OK REMOVED id=" + pairs.at("id") + " version=" +
            to_string(version_number) + " total=" + to_string(registry_.count())};
}

vector<string> OperationEngine::inspect_frame(const Pairs &pairs) {
    if (pairs.size() != 1 || pairs.count("id") == 0) throw ParseError(Status::BadArg);
    const Frame *frame = registry_.get(pairs.at("id"));
    if (frame == nullptr) throw ParseError(Status::NotFound);
    return {frame->record()};
}

vector<string> OperationEngine::filter_command(const Pairs &pairs) {
    FilterSpec criteria = parse_filter(pairs);
    vector<Frame> selected = filter_frames(registry_.ordered(), criteria);
    vector<string> lines{"RESULT count=" + to_string(selected.size())};
    for (const Frame &frame : selected) lines.push_back(frame.record());
    lines.push_back(format_stats(selected));
    lines.push_back("END count=" + to_string(selected.size()));
    return lines;
}

vector<string> OperationEngine::leaderboard(const Pairs &pairs) {
    string metric;
    i64 top = 0;
    parse_leaderboard(pairs, metric, top);
    vector<RankRow> ranked = top_frames(registry_.ordered(), metric, top);
    vector<string> lines;
    for (const RankRow &row : ranked) {
        lines.push_back("RANK position=" + to_string(row.position) + " id=" +
                        row.frame.id + " value=" + to_string(row.value));
    }
    lines.push_back("END count=" + to_string(lines.size()));
    return lines;
}

vector<string> OperationEngine::rollback(const Pairs &pairs) {
    if (pairs.size() != 1 || pairs.count("version") == 0) {
        throw ParseError(Status::BadArg);
    }
    i64 target = decode_version(pairs.at("version"));
    optional<i64> version_number = journal_.rollback(registry_, target);
    if (!version_number.has_value()) throw ParseError(Status::NotFound);
    return {"OK ROLLED_BACK to=" + to_string(target) + " version=" +
            to_string(version_number.value()) + " total=" + to_string(registry_.count())};
}

} // namespace engine
