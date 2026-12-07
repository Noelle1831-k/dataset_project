#include "common.hpp"
using namespace std;

namespace engine {
OperationEngine::OperationEngine(Registry& registry) : registry_(registry) {}

Source& OperationEngine::reg_get(const string& id) {
    Source* found = registry_.get(id);
    if (found == nullptr) throw CliError(Status::NotFound);
    return *found;
}

vector<string> OperationEngine::reg_register(const Command& command) {
    lex_check(command.args, {"id", "name", "category", "target"},
              {"id", "name", "category", "target"});
    i64 target = lex_int(command.args.at("target"), 0, MAX_MONEY);
    Source source = dom_build(command.args.at("id"), command.args.at("name"),
                              command.args.at("category"), target);
    if (registry_.get(source.id) != nullptr) throw CliError(Status::Duplicate);
    journal_.remember(registry_, "REGISTER");
    registry_.add(source);
    return {"OK REGISTER " + source.id};
}

vector<string> OperationEngine::reg_book(const Command& command) {
    lex_check(command.args, {"id", "amount"}, {"id", "amount"});
    i64 amount = lex_int(command.args.at("amount"), 1, MAX_MONEY);
    Source& source = reg_get(command.args.at("id"));
    journal_.remember(registry_, "BOOK");
    source.revenue += amount;
    return {"OK BOOK " + source.id + " " + to_string(source.revenue)};
}

vector<string> OperationEngine::reg_adjust(const Command& command) {
    lex_check(command.args, {"id", "delta"}, {"id", "delta"});
    i64 delta = lex_int(command.args.at("delta"), -MAX_MONEY, MAX_MONEY);
    Source& source = reg_get(command.args.at("id"));
    if (source.revenue + delta < 0) throw CliError(Status::State);
    journal_.remember(registry_, "ADJUST");
    source.revenue += delta;
    return {"OK ADJUST " + source.id + " " + to_string(source.revenue)};
}

vector<string> OperationEngine::reg_remove(const Command& command) {
    lex_check(command.args, {"id"}, {"id"});
    Source& source = reg_get(command.args.at("id"));
    const string removed = source.id;
    journal_.remember(registry_, "REMOVE");
    registry_.remove(removed);
    return {"OK REMOVE " + removed};
}

vector<string> OperationEngine::reg_filter(const Command& command) {
    lex_check(command.args, {"category", "min", "max"}, {});
    bool use_category = command.args.count("category") != 0;
    string category = use_category ? command.args.at("category") : "";
    if (use_category && category != "product" && category != "service" &&
        category != "subscription" && category != "other") {
        throw CliError(Status::Arg);
    }
    i64 low = command.args.count("min") ? lex_int(command.args.at("min"), 0, FILTER_MAX) : 0;
    i64 high = command.args.count("max") ? lex_int(command.args.at("max"), 0, FILTER_MAX) : FILTER_MAX;
    if (low > high) throw CliError(Status::Range);
    return met_render_filter(srch_filter(registry_.values(), category, use_category, low, high));
}

vector<string> OperationEngine::reg_rollback(const Command& command) {
    lex_check(command.args, {}, {});
    size_t remaining = 0;
    if (!journal_.rollback(registry_, remaining)) throw CliError(Status::Empty);
    return {"OK ROLLBACK " + to_string(remaining)};
}

vector<string> OperationEngine::execute(const Command& command) {
    if (command.name == "REGISTER") return reg_register(command);
    if (command.name == "BOOK") return reg_book(command);
    if (command.name == "ADJUST") return reg_adjust(command);
    if (command.name == "REMOVE") return reg_remove(command);
    if (command.name == "FILTER") return reg_filter(command);
    if (command.name == "ROLLBACK") return reg_rollback(command);
    if (command.name == "REPORT") {
        lex_check(command.args, {}, {});
        return met_render_report(registry_.values());
    }
    throw CliError(Status::Syntax);
}
}
