#include "common.hpp"

using namespace std;
using namespace engine;

static const i64 MAX_RESOURCE = 1000000;

static string lower_copy(string word) {
    for (char &ch : word) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return word;
}

static const vector<string> SORT_KEYS = {"id", "value", "count", "species"};
static const vector<string> ORDERS = {"asc", "desc"};

Frame OperationEngine::snapshot() const {
    Frame frame;
    frame.energy = energy;
    frame.supplies = supplies;
    frame.days = days;
    frame.turn = turn;
    frame.credits = credits;
    frame.conservation = conservation;
    frame.photos_total = photos_total;
    frame.registry = registry.to_state();
    return frame;
}

void OperationEngine::restore(const Frame &frame) {
    energy = frame.energy;
    supplies = frame.supplies;
    days = frame.days;
    turn = frame.turn;
    credits = frame.credits;
    conservation = frame.conservation;
    photos_total = frame.photos_total;
    registry.restore(frame.registry);
}

void OperationEngine::require_resources(i64 need_energy, i64 need_supplies) const {
    if (days < 1) throw CommandError("EXHAUSTED");
    if (energy < need_energy || supplies < need_supplies) throw CommandError("INSUFFICIENT");
}

vector<string> OperationEngine::init(const Args &args) {
    ensure_keys(args, {"energy", "supplies", "days"});
    i64 next_energy = int_arg(args, "energy", false, 120, 1, MAX_RESOURCE);
    i64 next_supplies = int_arg(args, "supplies", false, 40, 1, MAX_RESOURCE);
    i64 next_days = int_arg(args, "days", false, 8, 1, MAX_RESOURCE);
    initialized = true;
    registry.clear();
    journal.clear();
    energy = next_energy;
    supplies = next_supplies;
    days = next_days;
    turn = 0;
    credits = 0;
    conservation = 0;
    photos_total = 0;
    return {"OK INIT turn=0 energy=" + to_string(energy) + " supplies=" +
            to_string(supplies) + " days=" + to_string(days)};
}

vector<string> OperationEngine::register_sighting(const Args &args) {
    if (!initialized) throw CommandError("NO_INIT");
    ensure_keys(args, {"id", "species", "zone", "count", "distance"});
    i64 ident = int_arg(args, "id", true, 0, 1, 9999);
    i64 count = int_arg(args, "count", true, 0, 1, 50);
    i64 distance = int_arg(args, "distance", true, 0, 0, 99);
    string species = token_arg(args, "species", true);
    string zone = token_arg(args, "zone", true);
    Sighting item = create_sighting(ident, species, zone, count, distance);
    if (registry.has(ident)) throw CommandError("DUPLICATE");
    i64 energy_cost = 1 + distance / 10;
    require_resources(energy_cost, 1);
    journal.record(snapshot());
    registry.add(item);
    energy -= energy_cost;
    supplies -= 1;
    days -= 1;
    ++turn;
    return {"OK REGISTER id=" + to_string(ident) + " value=" + to_string(item.value()) +
            " energy=" + to_string(energy) + " supplies=" + to_string(supplies)};
}

vector<string> OperationEngine::act(const Args &args, const vector<string> &positionals) {
    if (!initialized) throw CommandError("NO_INIT");
    if (positionals.size() != 1) throw CommandError("BAD_ARG");
    if (positionals[0] == "PHOTO") return photo(args);
    if (positionals[0] == "CONSERVE") return conserve(args);
    throw CommandError("BAD_ARG");
}

vector<string> OperationEngine::photo(const Args &args) {
    ensure_keys(args, {"id", "shots"});
    i64 ident = int_arg(args, "id", true, 0, 1, 9999);
    i64 shots = int_arg(args, "shots", true, 0, 1, 5);
    Sighting *item = registry.get(ident);
    if (item == nullptr) throw CommandError("NOT_FOUND");
    if (item->photos + shots > item->max_shots()) throw CommandError("BAD_VALUE");
    require_resources(shots, shots * 2);
    journal.record(snapshot());
    item->photos += shots;
    energy -= shots;
    supplies -= shots * 2;
    days -= 1;
    photos_total += shots;
    ++turn;
    i64 gain = shots * max<i64>(1, item->value() / 8);
    credits += gain;
    return {"OK PHOTO id=" + to_string(ident) + " shots=" + to_string(shots) +
            " credits=" + to_string(gain) + " total_credits=" + to_string(credits) +
            " energy=" + to_string(energy) + " supplies=" + to_string(supplies)};
}

vector<string> OperationEngine::conserve(const Args &args) {
    ensure_keys(args, {"id", "effort"});
    i64 ident = int_arg(args, "id", true, 0, 1, 9999);
    i64 effort = int_arg(args, "effort", true, 0, 1, 5);
    Sighting *item = registry.get(ident);
    if (item == nullptr) throw CommandError("NOT_FOUND");
    require_resources(effort, effort * 2);
    i64 gain = effort * (3 + item->count / 2);
    if (item->distance <= 20) gain += 2;
    journal.record(snapshot());
    item->conservation += gain;
    conservation += gain;
    energy -= effort;
    supplies -= effort * 2;
    days -= 1;
    ++turn;
    return {"OK CONSERVE id=" + to_string(ident) + " effort=" + to_string(effort) +
            " gain=" + to_string(gain) + " total_conservation=" +
            to_string(conservation) + " energy=" + to_string(energy) + " supplies=" +
            to_string(supplies)};
}

vector<string> OperationEngine::query(const Args &args) {
    if (!initialized) throw CommandError("NO_INIT");
    ensure_keys(args, {"species", "zone", "min_count", "min_value", "sort", "order",
                       "limit", "mode"});
    optional<string> species;
    optional<string> zone;
    if (args.count("species")) species = token_arg(args, "species", true);
    if (args.count("zone")) zone = token_arg(args, "zone", true);
    if (species) species_base(*species);
    if (zone) zone_code(*zone);
    string mode = lower_copy(token_arg(args, "mode", false, "list"));
    if (mode != "list" && mode != "leaderboard") throw CommandError("BAD_ARG");
    string default_sort = mode == "leaderboard" ? "value" : "id";
    string default_order = mode == "leaderboard" ? "desc" : "asc";
    string sort_key = lower_copy(token_arg(args, "sort", false, default_sort));
    string order = lower_copy(token_arg(args, "order", false, default_order));
    if (find(SORT_KEYS.begin(), SORT_KEYS.end(), sort_key) == SORT_KEYS.end() ||
        find(ORDERS.begin(), ORDERS.end(), order) == ORDERS.end()) {
        throw CommandError("BAD_ARG");
    }
    optional<i64> limit;
    if (args.count("limit")) limit = int_arg(args, "limit", true, 0, 1, 1000);
    i64 min_count = int_arg(args, "min_count", false, 0, 0, 50);
    i64 min_value = int_arg(args, "min_value", false, 0, 0, 100000);
    SearchCriteria criteria;
    criteria.species = species;
    criteria.zone = zone;
    criteria.min_count = min_count;
    criteria.min_value = min_value;
    criteria.sort_key = sort_key;
    criteria.order = order;
    criteria.limit = limit;
    return format_query(select_sightings(registry.all(), criteria));
}

vector<string> OperationEngine::rollback(const Args &args) {
    if (!initialized) throw CommandError("NO_INIT");
    ensure_keys(args, {"steps"});
    i64 steps = int_arg(args, "steps", false, 1, 1, 100);
    optional<Frame> frame = journal.take(steps);
    if (!frame) throw CommandError("EMPTY");
    restore(*frame);
    return {"OK ROLLBACK steps=" + to_string(steps) + " turn=" + to_string(turn)};
}

vector<string> OperationEngine::report(const Args &args) {
    if (!initialized) throw CommandError("NO_INIT");
    if (!args.empty()) throw CommandError("BAD_ARG");
    return render_report(*this);
}
