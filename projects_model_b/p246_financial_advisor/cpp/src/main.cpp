#include "common.hpp"

using namespace std;
using namespace engine;

struct App {
    Registry registry;
    Journal journal;
};

struct Outcome {
    Result result;
    bool stop = false;
};

static const map<string, set<string>> kAllowed = {
    {"REGISTER", {"client", "name", "budget", "risk"}},
    {"ADVISE", {"client", "product", "amount"}},
    {"REPORT", {"client"}},
    {"FILTER", {"risk", "min_budget", "max_budget", "product", "sort", "limit"}},
    {"LEADERBOARD", {"k"}},
    {"ROLLBACK", {"steps"}},
    {"EXIT", {}},
    {"QUIT", {}},
};

static Result failure(Status status) {
    return {status, {}};
}

static Result handle_filter(App &app, const FieldMap &fields) {
    FilterSpec spec;
    auto it = fields.find("risk");
    if (it != fields.end()) {
        const int risk = dom_risk_index(it->second);
        if (risk < 0) {
            return failure(Status::BadArg);
        }
        spec.hasRisk = true;
        spec.risk = risk;
    }
    it = fields.find("product");
    if (it != fields.end()) {
        const int product = dom_product_index(it->second);
        if (product < 0) {
            return failure(Status::Product);
        }
        spec.hasProduct = true;
        spec.product = product;
    }
    i64 value = 0;
    it = fields.find("min_budget");
    if (it != fields.end()) {
        if (lex_parse_int(it->second, 0, kMaxBudget, value) != Status::Ok) {
            return failure(Status::BadArg);
        }
        spec.hasMin = true;
        spec.minBudget = value;
    }
    it = fields.find("max_budget");
    if (it != fields.end()) {
        if (lex_parse_int(it->second, 0, kMaxBudget, value) != Status::Ok) {
            return failure(Status::BadArg);
        }
        spec.hasMax = true;
        spec.maxBudget = value;
    }
    if (spec.hasMin && spec.hasMax && spec.minBudget > spec.maxBudget) {
        return failure(Status::BadArg);
    }
    it = fields.find("sort");
    if (it != fields.end()) {
        if (it->second != "id" && it->second != "budget" && it->second != "score") {
            return failure(Status::BadArg);
        }
        spec.sort = it->second;
    }
    it = fields.find("limit");
    if (it != fields.end()) {
        if (lex_parse_int(it->second, 1, 1000, value) != Status::Ok) {
            return failure(Status::BadArg);
        }
        spec.hasLimit = true;
        spec.limit = static_cast<int>(value);
    }
    const vector<const Client *> rows = srch_filter(app.registry, spec);
    vector<string> lines;
    if (rows.empty()) {
        lines.push_back("EMPTY");
    }
    for (const Client *client : rows) {
        lines.push_back(met_client_line(*client));
    }
    lines.push_back("COUNT " + to_string(static_cast<int>(rows.size())));
    return {Status::Ok, lines};
}

static Result handle_leaderboard(App &app, const FieldMap &fields) {
    i64 k = 10;
    auto it = fields.find("k");
    if (it != fields.end() && lex_parse_int(it->second, 1, 1000, k) != Status::Ok) {
        return failure(Status::BadArg);
    }
    const vector<const Client *> rows = srch_top(app.registry, static_cast<int>(k));
    vector<string> lines;
    if (rows.empty()) {
        lines.push_back("EMPTY");
    }
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("RANK " + to_string(static_cast<int>(index + 1)) + " " + rows[index]->cid +
                        " " + to_string(dom_score(*rows[index])));
    }
    lines.push_back(met_stats_line(met_stats(reg_ordered(app.registry))));
    lines.push_back("COUNT " + to_string(static_cast<int>(rows.size())));
    return {Status::Ok, lines};
}

static Result handle_command(App &app, const string &command, const FieldMap &fields) {
    if (command == "EXIT" || command == "QUIT") {
        if (!fields.empty()) {
            return failure(Status::Syntax);
        }
        return {Status::Ok, {"BYE"}};
    }
    if (command == "REGISTER") {
        if (lex_require(fields, {"client", "name", "budget", "risk"}) != Status::Ok) {
            return failure(Status::Syntax);
        }
        return ops_register(app.registry, app.journal, fields);
    }
    if (command == "ADVISE") {
        if (lex_require(fields, {"client", "product", "amount"}) != Status::Ok) {
            return failure(Status::Syntax);
        }
        return ops_advise(app.registry, app.journal, fields);
    }
    if (command == "REPORT") {
        if (lex_require(fields, {"client"}) != Status::Ok) {
            return failure(Status::Syntax);
        }
        string cid;
        const Status status = lex_ident(fields.at("client"), kMaxId, false, cid);
        if (status != Status::Ok) {
            return failure(status);
        }
        const Client *client = reg_find(app.registry, cid);
        if (client == nullptr) {
            return failure(Status::NotFound);
        }
        return {Status::Ok, met_report(*client)};
    }
    if (command == "FILTER") {
        return handle_filter(app, fields);
    }
    if (command == "LEADERBOARD") {
        return handle_leaderboard(app, fields);
    }
    if (command == "ROLLBACK") {
        i64 steps = 1;
        auto it = fields.find("steps");
        if (it != fields.end() && lex_parse_int(it->second, 1, 1000, steps) != Status::Ok) {
            return failure(Status::BadArg);
        }
        if (jrn_empty(app.journal)) {
            return failure(Status::Empty);
        }
        const int reverted = jrn_rollback(app.journal, app.registry, static_cast<int>(steps));
        return {Status::Ok, {"OK ROLLBACK reverted=" + to_string(reverted) +
                                 " remaining=" + to_string(jrn_size(app.journal))}};
    }
    return failure(Status::Syntax);
}

static Outcome dispatch(App &app, const string &command, const FieldMap &fields) {
    Outcome outcome;
    outcome.result = handle_command(app, command, fields);
    outcome.stop = command == "EXIT" || command == "QUIT";
    return outcome;
}

static void emit(const Result &result) {
    if (result.status != Status::Ok) {
        cout << "ERR " << met_status_text(result.status) << '\n';
        return;
    }
    for (const string &line : result.lines) {
        cout << line << '\n';
    }
}

int main() {
    App app;
    reg_init(app.registry);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        if (lex_split(line, tokens) != Status::Ok) {
            continue;
        }
        string command;
        if (lex_command(tokens, command) != Status::Ok ||
            kAllowed.find(command) == kAllowed.end()) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        FieldMap fields;
        const auto allowed = kAllowed.at(command);
        if (lex_fields(vector<string>(tokens.begin() + 1, tokens.end()), allowed, fields) !=
            Status::Ok) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        const Outcome outcome = dispatch(app, command, fields);
        emit(outcome.result);
        if (outcome.stop) {
            break;
        }
    }
    return 0;
}
