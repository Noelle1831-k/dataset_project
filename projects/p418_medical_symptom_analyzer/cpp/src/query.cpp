#include "app.hpp"

void selected_conditions(const Store &store,
                         const std::vector<std::string> &args,
                         std::vector<const Condition *> &out) {
    if (args.empty()) {
        for (std::map<std::string, Condition>::const_iterator it = store.conditions.begin();
             it != store.conditions.end(); ++it) {
            out.push_back(&it->second);
        }
        return;
    }
    if (args.size() == 2) {
        if (args[0] == "SYM" || args[0] == "sym" || args[0] == "Sym") {
            std::string symptom = parse_word(args[1]);
            std::transform(symptom.begin(), symptom.end(), symptom.begin(),
                           [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
            for (std::map<std::string, Condition>::const_iterator it = store.conditions.begin();
                 it != store.conditions.end(); ++it) {
                if (std::find(it->second.symptoms.begin(), it->second.symptoms.end(), symptom)
                    != it->second.symptoms.end()) {
                    out.push_back(&it->second);
                }
            }
            return;
        }
        int low = parse_severity(args[0]);
        int high = parse_severity(args[1]);
        if (low > high) {
            throw ParseError("RANGE");
        }
        for (std::map<std::string, Condition>::const_iterator it = store.conditions.begin();
             it != store.conditions.end(); ++it) {
            if (it->second.severity >= low && it->second.severity <= high) {
                out.push_back(&it->second);
            }
        }
        return;
    }
    throw ParseError("SYNTAX");
}

std::vector<std::string> list_conditions(const Store &store,
                                         const std::vector<std::string> &args) {
    std::vector<const Condition *> conditions;
    selected_conditions(store, args, conditions);
    std::sort(conditions.begin(), conditions.end(),
              [](const Condition *left, const Condition *right) {
                  if (left->severity != right->severity) {
                      return left->severity > right->severity;
                  }
                  return left->cond_id < right->cond_id;
              });
    std::vector<std::string> lines;
    for (std::size_t index = 0; index < conditions.size(); index += 1) {
        const Condition *condition = conditions[index];
        lines.push_back("COND " + condition->cond_id + " " + condition->name + " " +
                        std::to_string(condition->severity) + " " +
                        std::to_string(condition->cost) + " " + condition->csv());
    }
    lines.push_back("END " + std::to_string(conditions.size()));
    return lines;
}
