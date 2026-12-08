#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> TRACKS = {"city", "desert", "alpine"};
const vector<string> VEHICLES = {"bolt", "comet", "titan"};
const vector<string> STATUSES = {"active", "finished"};

bool ranked_less(const Racer* left, const Racer* right) {
    if (left->status != right->status) {
        return left->status == "finished";
    }
    if (left->status == "finished") {
        if (left->finish_tick != right->finish_tick) {
            return left->finish_tick < right->finish_tick;
        }
        return left->racer_id < right->racer_id;
    }
    if (left->progress != right->progress) {
        return left->progress > right->progress;
    }
    return left->racer_id < right->racer_id;
}

}  // namespace

namespace engine {

vector<string> leaderboard(Registry& registry, const Params& params) {
    reject_extra(params, {"track", "vehicle", "status", "top"});
    bool has_track = params.count("track") != 0;
    bool has_vehicle = params.count("vehicle") != 0;
    bool has_status = params.count("status") != 0;
    string track = has_track ? parse_choice(params.at("track"), TRACKS) : "";
    string vehicle = has_vehicle ? parse_choice(params.at("vehicle"), VEHICLES) : "";
    string status = has_status ? parse_choice(params.at("status"), STATUSES) : "";
    i64 top = params.count("top") ? parse_int(params.at("top"), 1, 100) : 10;
    vector<const Racer*> selected;
    for (const Racer* racer : registry.view()) {
        if (has_track && racer->track != track) {
            continue;
        }
        if (has_vehicle && racer->vehicle != vehicle) {
            continue;
        }
        if (has_status && racer->status != status) {
            continue;
        }
        selected.push_back(racer);
    }
    sort(selected.begin(), selected.end(), ranked_less);
    size_t shown = min(static_cast<size_t>(top), selected.size());
    ostringstream header;
    header << "LEADERBOARD count=" << shown;
    vector<string> lines = {header.str()};
    for (size_t index = 0; index < shown; ++index) {
        ostringstream row;
        row << "RANK=" << index + 1 << " " << racer_line(*selected[index]);
        lines.push_back(row.str());
    }
    return lines;
}

}  // namespace engine
