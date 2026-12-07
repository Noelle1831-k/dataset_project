#include "common.hpp"
namespace engine {
using namespace std;
void dispatch(OperationEngine &engine, const string &command, const Args &args, vector<string> &output) {
    if (command == "REGISTER") output = engine.register_dish(args);
    else if (command == "ORDER") output = engine.order(args);
    else if (command == "MODIFY") output = engine.modify(args);
    else if (command == "CANCEL") output = engine.cancel(args);
    else if (command == "ROLLBACK") output = engine.rollback(args);
    else {
        reject_unknown(args, {"type", "id", "rest", "tag", "maxprice", "minprep", "sort", "order",
                              "top", "status", "mode"});
        if (command == "FILTER") {
            string kind = lower_copy(args.count("type") == 0 ? "dish" : args.at("type"));
            if (kind != "dish" && kind != "order") throw EngineError("BAD_CHOICE");
            if (kind == "dish") {
                for (const Dish &dish : filter_dishes(engine.registry(), args)) output.push_back(render_dish(dish));
            } else {
                for (const OrderHit &hit : filter_orders(engine.registry(), args)) {
                    output.push_back(render_order(hit.order, engine.registry().dishes.at(hit.order.did), hit.total));
                }
            }
            output.push_back("END count=" + to_string(output.size()));
        } else if (command == "REPORT") {
            reject_unknown(args, {"top"});
            output = build_report(engine.registry(), parse_int_arg(args, "top", 1, 5, false, 3));
        } else throw EngineError("UNKNOWN_CMD");
    }
}
int run() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            optional<Command> parsed = tokenize(line);
            if (!parsed || parsed->name == "EXIT" || parsed->name == "QUIT") {
                if (parsed && (parsed->name == "EXIT" || parsed->name == "QUIT")) break;
                continue;
            }
            vector<string> output;
            dispatch(engine, parsed->name, parsed->args, output);
            for (const string &item : output) cout << item << '\n';
        } catch (const EngineError &error) {
            cout << "ERR " << error.code() << '\n';
        }
    }
    return 0;
}
}
int main() { return engine::run(); }
