#include "common.hpp"

using namespace std;
using namespace engine;

class TycoonCLI {
  public:
    TycoonCLI()
        : state_(), journal_(), registry_(state_.employees), engine_(journal_) {}

    bool handle(const string &raw, vector<string> &output, bool &stop) {
        stop = false;
        string command;
        vector<string> tokens;
        if (!split_line(raw, command, tokens)) {
            return true;
        }
        try {
            unordered_map<string, string> fields;
            decode_fields(tokens, fields);
            if (command == "INIT") {
                require_fields(fields, {"capital"});
                i64 capital = validate_capital(fields.at("capital"));
                reset_state(state_, capital);
                journal_.clear();
                output.push_back("OK INIT capital=" + to_string(capital) +
                                 " turn=0 staff=0");
            } else if (command == "HIRE") {
                require_fields(fields, {"id", "role", "skill", "salary"});
                Employee employee = create_employee(
                    fields.at("id"), fields.at("role"),
                    fields.at("skill"), fields.at("salary"));
                output.push_back(engine_.hire(state_, registry_, employee));
            } else if (command == "UPDATE") {
                require_fields(fields, {"id"}, {"skill", "salary"});
                string id = parse_id(fields.at("id"));
                bool has_skill = fields.count("skill") != 0;
                bool has_salary = fields.count("salary") != 0;
                i64 skill = has_skill ? parse_int(fields.at("skill"), 0, MAX_SKILL) : 0;
                i64 salary =
                    has_salary ? parse_int(fields.at("salary"), 0, MAX_SALARY) : 0;
                output.push_back(engine_.update(state_, registry_, id, has_skill,
                                                skill, has_salary, salary));
            } else if (command == "REMOVE") {
                require_fields(fields, {"id"});
                output.push_back(
                    engine_.remove(state_, registry_, parse_id(fields.at("id"))));
            } else if (command == "STEP") {
                require_fields(fields, {"demand", "price", "marketing"});
                i64 demand = parse_int(fields.at("demand"), 0, 100000);
                i64 price = parse_int(fields.at("price"), 0, 10000);
                i64 marketing = parse_int(fields.at("marketing"), 0, 1000000);
                vector<string> lines =
                    engine_.step(state_, registry_, demand, price, marketing);
                output.insert(output.end(), lines.begin(), lines.end());
            } else if (command == "ROLLBACK") {
                require_fields(fields, {"steps"});
                i64 steps = parse_int(fields.at("steps"), 1, JOURNAL_LIMIT);
                restore_state(state_, journal_.rollback(steps));
                output.push_back("OK ROLLBACK steps=" + to_string(steps) +
                                 " turn=" + to_string(state_.turn) +
                                 " capital=" + to_string(state_.capital) +
                                 " staff=" + to_string(registry_.count()));
            } else if (command == "REPORT") {
                ensure_initialized(state_);
                require_fields(fields, {}, {"role", "sort", "top"});
                string role;
                if (fields.count("role") != 0) {
                    role = parse_choice(fields.at("role"), {"ENG", "SALES", "OPS"});
                }
                string sort_key =
                    fields.count("sort") != 0 ? fields.at("sort") : "skill";
                if (sort_key != "skill" && sort_key != "salary" && sort_key != "id") {
                    throw Failure(Status::BadArg);
                }
                i64 top = fields.count("top") != 0
                              ? parse_int(fields.at("top"), 1, 20)
                              : 20;
                i64 capacity = OperationEngine::capacity(registry_.all());
                vector<string> lines = report_lines(
                    state_, registry_, capacity, role, sort_key, top);
                output.insert(output.end(), lines.begin(), lines.end());
            } else if (command == "EXIT" || command == "QUIT") {
                if (!tokens.empty()) {
                    output.push_back("ERR ARG");
                } else {
                    stop = true;
                }
            } else {
                output.push_back("ERR UNKNOWN");
            }
        } catch (const Failure &failure) {
            output.push_back(string("ERR ") + status_code(failure.status));
        } catch (const exception &) {
            output.push_back("ERR INTERNAL");
        }
        return true;
    }

    int run() {
        string raw;
        while (getline(cin, raw)) {
            vector<string> output;
            bool stop = false;
            handle(raw, output, stop);
            for (const string &line : output) {
                cout << line << '\n';
            }
            if (stop) {
                break;
            }
        }
        return 0;
    }

  private:
    State state_;
    JournalLog journal_;
    Registry registry_;
    OperationEngine engine_;
};

int main(void) {
    TycoonCLI cli;
    return cli.run();
}
