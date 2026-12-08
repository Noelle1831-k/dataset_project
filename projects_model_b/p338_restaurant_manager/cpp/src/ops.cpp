#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {
i64 OperationEngine::parseCount(const Tokens &tokens) const {
    if (tokens.size() == 1 && tokens[0].find('=') == string::npos) return lex::parseInteger(tokens[0]);
    Pairs pairs = lex::parsePairs(tokens);
    lex::onlyKeys(pairs, {"n"});
    return lex::parseInteger(pairs["n"]);
}

string OperationEngine::applyInit(const Tokens &tokens, Journal &journal) {
    Pairs pairs = lex::parsePairs(tokens);
    lex::onlyKeys(pairs, {"budget", "seats"});
    i64 budget = lex::bounded(pairs, "budget", 0, 10000000);
    i64 seats = lex::bounded(pairs, "seats", 1, 100);
    game_ = resetGame(budget, seats);
    journal.start(budget, seats);
    return "OK INIT budget=" + to_string(budget) + " seats=" + to_string(seats);
}

string OperationEngine::applyStaff(const Tokens &tokens, Journal &journal, bool record) {
    if (!game_.initialized) throw Error("NO_INIT");
    if (tokens.empty()) throw Error("SYNTAX");
    string action = tokens[0];
    transform(action.begin(), action.end(), action.begin(), ::toupper);
    Pairs pairs = lex::parsePairs(Tokens(tokens.begin() + 1, tokens.end()));
    Repository repo(game_);
    string id = pairs.count("id") ? pairs["id"] : "";
    if (action == "REMOVE") {
        lex::onlyKeys(pairs, {"id"});
        repo.removeStaff(id);
        if (record) journal.record({"STAFF", "REMOVE", "id=" + id});
        return "OK STAFF_REMOVE id=" + id + " total=" + to_string(game_.staff.size());
    }
    if (action != "ADD") throw Error("BAD_ARG");
    lex::onlyKeys(pairs, {"id", "skill", "wage"});
    i64 skill = lex::bounded(pairs, "skill", 0, 100);
    i64 wage = lex::bounded(pairs, "wage", 0, 1000);
    repo.addStaff(id, skill, wage);
    if (record) journal.record({"STAFF", "ADD", "id=" + id, "skill=" + to_string(skill), "wage=" + to_string(wage)});
    return "OK STAFF_ADD id=" + id + " total=" + to_string(game_.staff.size());
}

string OperationEngine::applyMenu(const Tokens &tokens, Journal &journal, bool record) {
    if (!game_.initialized) throw Error("NO_INIT");
    if (tokens.empty()) throw Error("SYNTAX");
    string action = tokens[0];
    transform(action.begin(), action.end(), action.begin(), ::toupper);
    Pairs pairs = lex::parsePairs(Tokens(tokens.begin() + 1, tokens.end()));
    Repository repo(game_);
    string id = pairs.count("id") ? pairs["id"] : "";
    if (action == "REMOVE") {
        lex::onlyKeys(pairs, {"id"});
        repo.removeMenu(id);
        if (record) journal.record({"MENU", "REMOVE", "id=" + id});
        return "OK MENU_REMOVE id=" + id + " total=" + to_string(game_.menu.size());
    }
    if (action != "ADD") throw Error("BAD_ARG");
    lex::onlyKeys(pairs, {"id", "price", "cost", "quality"});
    i64 price = lex::bounded(pairs, "price", 1, 1000);
    i64 cost = lex::bounded(pairs, "cost", 0, 1000);
    i64 quality = lex::bounded(pairs, "quality", 0, 100);
    repo.addMenu(id, price, cost, quality);
    if (record) journal.record({"MENU", "ADD", "id=" + id, "price=" + to_string(price),
                                "cost=" + to_string(cost), "quality=" + to_string(quality)});
    return "OK MENU_ADD id=" + id + " total=" + to_string(game_.menu.size());
}

string OperationEngine::applyStep(const Tokens &tokens, Journal &journal, bool record) {
    if (!game_.initialized) throw Error("NO_INIT");
    i64 count = parseCount(tokens);
    if (count < 1 || count > 30) throw Error("RANGE");
    if (game_.staff.empty() || game_.menu.empty()) throw Error("EMPTY");
    Repository repo(game_);
    for (i64 offset = 0; offset < count; ++offset) {
        i64 stamp = game_.tick + offset + 1;
        i64 demand = 10 + game_.reputation / 50 + (stamp * 7) % 13;
        i64 capacity = game_.seats + repo.skillTotal() / 25;
        i64 served = min(demand, capacity);
        i64 quality = accumulate(game_.menu.begin(), game_.menu.end(), i64{0},
            [](i64 total, const MenuItem &item) { return total + item.quality; }) / static_cast<i64>(game_.menu.size());
        i64 wages = repo.wages();
        i64 sales = 0;
        i64 food = 0;
        for (i64 slot = 0; slot < served; ++slot) {
            MenuItem &dish = game_.menu[static_cast<size_t>((stamp + slot) % static_cast<i64>(game_.menu.size()))];
            dish.sold += 1;
            dish.revenue += dish.price;
            dish.foodCost += dish.cost;
            sales += dish.price;
            food += dish.cost;
        }
        game_.revenue += sales;
        game_.cost += food + wages;
        game_.budget += sales - food - wages;
        game_.served += served;
        game_.turned += demand - served;
        if (quality >= 75) game_.reputation += 3;
        else if (quality >= 50) game_.reputation += 1;
        else game_.reputation -= 2;
        if (demand - served > capacity / 2) game_.reputation -= 1;
        game_.reputation = clampReputation(game_.reputation);
        game_.tick = stamp;
    }
    if (record) journal.record({"STEP", "n=" + to_string(count)});
    ostringstream out;
    out << "OK STEP tick=" << game_.tick << " served=" << game_.served << " turned=" << game_.turned
        << " budget=" << game_.budget << " reputation=" << game_.reputation;
    return out.str();
}

void OperationEngine::restore(Journal &journal) {
    pair<i64, i64> base = journal.baseline();
    game_ = resetGame(base.first, base.second);
    for (const Tokens &event : journal.events()) handle(event, journal, false);
}

string OperationEngine::applyRollback(const Tokens &tokens, Journal &journal) {
    if (!game_.initialized) throw Error("NO_INIT");
    i64 count = parseCount(tokens);
    i64 remaining = journal.rollback(count);
    restore(journal);
    return "OK ROLLBACK n=" + to_string(count) + " events=" + to_string(remaining) +
           " tick=" + to_string(game_.tick);
}

string OperationEngine::handle(const Tokens &tokens, Journal &journal, bool record) {
    if (tokens.empty()) return "";
    Tokens command(tokens.begin() + 1, tokens.end());
    string verb = tokens[0];
    transform(verb.begin(), verb.end(), verb.begin(), ::toupper);
    if (verb == "INIT") return applyInit(command, journal);
    if (verb == "STAFF") return applyStaff(command, journal, record);
    if (verb == "MENU") return applyMenu(command, journal, record);
    if (verb == "STEP") return applyStep(command, journal, record);
    if (verb == "ROLLBACK") return applyRollback(command, journal);
    throw Error("SYNTAX");
}
} // namespace engine
