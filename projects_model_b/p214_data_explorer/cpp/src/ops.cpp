#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository &repo, JournalLog &journal)
    : repo_(repo), journal_(journal) {}

string OperationEngine::validate_observation(const string &dataset_id, const string &key,
                                             const string &raw_value, const string &tag) {
    if (!valid_id(dataset_id)) {
        return render_err("ID");
    }
    if (!valid_id(key)) {
        return render_err("KEY");
    }
    if (!valid_id(tag)) {
        return render_err("TAG");
    }
    i64 parsed = 0;
    if (!parse_int(raw_value, parsed)) {
        return render_err("NUMBER");
    }
    return "";
}

vector<string> OperationEngine::register_command(const vector<string> &args) {
    if (args.size() != 2) {
        return {render_err("ARGS")};
    }
    const string &dataset_id = args[0];
    const string &name = args[1];
    if (!valid_id(dataset_id)) {
        return {render_err("ID")};
    }
    if (!valid_name(name)) {
        return {render_err("NAME")};
    }
    if (repo_.get(dataset_id) != nullptr) {
        return {render_err("DUP_ID")};
    }
    if (!repo_.create(dataset_id, name)) {
        return {render_err("LIMIT")};
    }
    journal_.record_register(dataset_id);
    return {"OK REGISTER " + dataset_id + " " + to_string(repo_.dataset_count())};
}

vector<string> OperationEngine::append_command(const vector<string> &args) {
    if (args.size() != 4) {
        return {render_err("ARGS")};
    }
    const string &dataset_id = args[0];
    const string &key = args[1];
    string invalid = validate_observation(dataset_id, key, args[2], args[3]);
    if (!invalid.empty()) {
        return {invalid};
    }
    Dataset *dataset = repo_.get(dataset_id);
    if (dataset == nullptr) {
        return {render_err("NO_DATASET")};
    }
    if (dataset->get(key) != nullptr) {
        return {render_err("DUP_KEY")};
    }
    i64 value = 0;
    parse_int(args[2], value);
    if (!dataset->put(build_observation(key, value, args[3]))) {
        return {render_err("LIMIT")};
    }
    journal_.record_append(dataset_id, key);
    vector<string> lines = {"OK APPEND " + dataset_id + " " + key + " " +
                            to_string(dataset->count())};
    if (alert_for(value)) {
        lines.push_back("ALERT MAGNITUDE " + dataset_id + " " + key);
    }
    return lines;
}

vector<string> OperationEngine::update_command(const vector<string> &args) {
    if (args.size() != 4) {
        return {render_err("ARGS")};
    }
    const string &dataset_id = args[0];
    const string &key = args[1];
    string invalid = validate_observation(dataset_id, key, args[2], args[3]);
    if (!invalid.empty()) {
        return {invalid};
    }
    Dataset *dataset = repo_.get(dataset_id);
    if (dataset == nullptr) {
        return {render_err("NO_DATASET")};
    }
    Observation *observation = dataset->get(key);
    if (observation == nullptr) {
        return {render_err("NO_KEY")};
    }
    i64 value = 0;
    parse_int(args[2], value);
    journal_.record_update(dataset_id, key, observation->value, observation->tag);
    observation->value = value;
    observation->tag = args[3];
    vector<string> lines = {"OK UPDATE " + dataset_id + " " + key + " " +
                            to_string(dataset->count())};
    if (alert_for(value)) {
        lines.push_back("ALERT MAGNITUDE " + dataset_id + " " + key);
    }
    return lines;
}

vector<string> OperationEngine::remove_command(const vector<string> &args) {
    if (args.size() != 2) {
        return {render_err("ARGS")};
    }
    const string &dataset_id = args[0];
    const string &key = args[1];
    if (!valid_id(dataset_id)) {
        return {render_err("ID")};
    }
    if (!valid_id(key)) {
        return {render_err("KEY")};
    }
    Dataset *dataset = repo_.get(dataset_id);
    if (dataset == nullptr) {
        return {render_err("NO_DATASET")};
    }
    Observation removed;
    if (!dataset->discard(key, removed)) {
        return {render_err("NO_KEY")};
    }
    journal_.record_remove(dataset_id, key, removed.value, removed.tag);
    return {"OK REMOVE " + dataset_id + " " + key + " " + to_string(dataset->count())};
}

vector<string> OperationEngine::rollback_command(const vector<string> &args) {
    if (args.size() != 1) {
        return {render_err("ARGS")};
    }
    const string &raw_steps = args[0];
    if (!digits_only(raw_steps)) {
        return {render_err("NUMBER")};
    }
    if (raw_steps.size() > 5) {
        return {render_err("RANGE")};
    }
    i64 steps = 0;
    for (char ch : raw_steps) {
        steps = steps * 10 + static_cast<i64>(ch - '0');
    }
    if (steps < 1 || steps > MAX_STEPS) {
        return {render_err("RANGE")};
    }
    i64 applied = 0;
    while (applied < steps && journal_.size() > 0) {
        JournalEntry entry = journal_.pop_last();
        if (journal_.apply_undo(entry, repo_)) {
            applied += 1;
        } else {
            break;
        }
    }
    return {"OK ROLLBACK " + to_string(applied)};
}
