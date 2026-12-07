#include "common.hpp"

using namespace std;
using namespace engine;

CommandRouter::CommandRouter()
    : repo_(), journal_(), engine_(repo_, journal_) {
    routes_["REGISTER"] = 1;
    routes_["APPEND"] = 2;
    routes_["UPDATE"] = 3;
    routes_["REMOVE"] = 4;
    routes_["ROLLBACK"] = 5;
    routes_["FILTER"] = 6;
    routes_["REPORT"] = 7;
}

RouteResult CommandRouter::dispatch(const string &cmd, const vector<string> &args) {
    RouteResult result;
    if (cmd == "EXIT" || cmd == "QUIT") {
        if (!args.empty()) {
            result.lines.push_back(render_err("ARGS"));
            return result;
        }
        result.stop = true;
        return result;
    }
    auto route = routes_.find(cmd);
    if (route == routes_.end()) {
        result.lines.push_back(render_err("CMD"));
        return result;
    }
    switch (route->second) {
    case 1:
        result.lines = engine_.register_command(args);
        break;
    case 2:
        result.lines = engine_.append_command(args);
        break;
    case 3:
        result.lines = engine_.update_command(args);
        break;
    case 4:
        result.lines = engine_.remove_command(args);
        break;
    case 5:
        result.lines = engine_.rollback_command(args);
        break;
    case 6:
        result.lines = handle_filter(args);
        break;
    case 7:
        result.lines = handle_report(args);
        break;
    default:
        result.lines.push_back(render_err("CMD"));
        break;
    }
    return result;
}

vector<string> CommandRouter::handle_filter(const vector<string> &args) {
    if (args.size() != 3 && args.size() != 4) {
        return {render_err("ARGS")};
    }
    const string &dataset_id = args[0];
    const string &op = args[1];
    i64 threshold = 0;
    bool has_tag = args.size() == 4;
    if (!valid_id(dataset_id)) {
        return {render_err("ID")};
    }
    if (!is_filter_op(op)) {
        return {render_err("OP")};
    }
    if (!parse_int(args[2], threshold)) {
        return {render_err("NUMBER")};
    }
    if (has_tag && !valid_id(args[3])) {
        return {render_err("TAG")};
    }
    Dataset *dataset = repo_.get(dataset_id);
    if (dataset == nullptr) {
        return {render_err("NO_DATASET")};
    }
    const string *tag = has_tag ? &args[3] : nullptr;
    return format_filter(filter_observations(*dataset, op, threshold, tag));
}

vector<string> CommandRouter::handle_report(const vector<string> &args) {
    if (args.size() != 1) {
        return {render_err("ARGS")};
    }
    const string &dataset_id = args[0];
    if (!valid_id(dataset_id)) {
        return {render_err("ID")};
    }
    Dataset *dataset = repo_.get(dataset_id);
    if (dataset == nullptr) {
        return {render_err("NO_DATASET")};
    }
    return {format_report(dataset_id, summarize(*dataset))};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    CommandRouter router;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        RouteResult result;
        try {
            result = router.dispatch(tokens[0], args);
        } catch (const exception &) {
            result.lines = {render_err("INTERNAL")};
        } catch (...) {
            result.lines = {render_err("INTERNAL")};
        }
        for (const string &output : result.lines) {
            cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
