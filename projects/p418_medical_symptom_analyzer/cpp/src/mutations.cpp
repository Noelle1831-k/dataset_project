#include "app.hpp"

Condition condition_from_args(const std::vector<std::string> &args) {
    if (args.size() != 5) {
        throw ParseError("SYNTAX");
    }
    std::string cond_id = parse_word(args[0]);
    std::string name = parse_word(args[1]);
    int severity = parse_severity(args[2]);
    int cost = parse_cost(args[3]);
    std::vector<std::string> symptoms = parse_csv(args[4]);
    return Condition(cond_id, name, severity, cost, symptoms);
}

std::vector<std::string> add_condition(Store &store, History &history,
                                       const std::vector<std::string> &args) {
    Condition condition = condition_from_args(args);
    if (store.has_condition(condition.cond_id)) {
        throw ParseError("DUP_ID");
    }
    store.put_condition(condition);
    history.record("ADD", condition.cond_id);
    return {std::string("OK ADD ") + condition.cond_id};
}

std::vector<std::string> update_condition(Store &store, History &history,
                                          const std::vector<std::string> &args) {
    Condition condition = condition_from_args(args);
    const Condition *found = store.get_condition(condition.cond_id);
    if (found == nullptr) {
        throw ParseError("NOT_FOUND");
    }
    Condition before = found->clone();
    store.put_condition(condition);
    history.record("UPDATE", condition.cond_id, &before);
    return {std::string("OK UPDATE ") + condition.cond_id};
}

std::vector<std::string> delete_condition(Store &store, History &history,
                                          const std::vector<std::string> &args) {
    if (args.size() != 1) {
        throw ParseError("SYNTAX");
    }
    std::string cond_id = parse_word(args[0]);
    const Condition *found = store.get_condition(cond_id);
    if (found == nullptr) {
        throw ParseError("NOT_FOUND");
    }
    Condition before = found->clone();
    store.delete_condition(cond_id);
    history.record("DEL", cond_id, &before);
    return {std::string("OK DEL ") + cond_id};
}

std::vector<std::string> analyze(Store &store, History &history,
                                 const std::vector<std::string> &args) {
    if (args.size() != 2) {
        throw ParseError("SYNTAX");
    }
    std::string patient = parse_case_id(args[0]);
    std::vector<std::string> symptoms = parse_csv(args[1]);
    std::vector<Ranked> ranked = rank_conditions(store, symptoms);
    std::string case_id = store.next_case_id();
    std::vector<CaseMatch> matches;
    for (std::size_t index = 0; index < ranked.size(); index += 1) {
        matches.push_back(CaseMatch(ranked[index].condition->cond_id, ranked[index].match));
    }
    store.add_case(CaseRecord(case_id, patient, symptoms, matches));
    history.record("ANALYZE", case_id);
    std::vector<std::string> lines;
    lines.push_back("CASE " + case_id + " " + patient + " " + std::to_string(symptoms.size()));
    if (ranked.empty()) {
        lines.push_back("NONE");
    }
    for (std::size_t index = 0; index < ranked.size(); index += 1) {
        const Condition *condition = ranked[index].condition;
        lines.push_back("MATCH " + condition->cond_id + " " + condition->name + " " +
                        std::to_string(ranked[index].match) + " " +
                        std::to_string(condition->severity) + " " +
                        std::to_string(condition->cost));
    }
    return lines;
}
