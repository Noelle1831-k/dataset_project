#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool decode_number(const string &token, bool (*validator)(i64), i64 &value,
                   string &error) {
    if (!lexer::parse_int(token, value)) {
        error = "ERR ARG";
        return false;
    }
    if (!validator(value)) {
        error = "ERR RANGE";
        return false;
    }
    return true;
}

vector<string> one_line(const string &line) { return vector<string>{line}; }

} // namespace

vector<string> ops::register_task(Registry &registry, Journal &journal,
                                  const vector<string> &args) {
    if (args.size() != 5U) {
        return one_line("ERR SYNTAX");
    }
    i64 id = 0, start = 0, duration = 0, priority = 0;
    string error;
    if (!decode_number(args[0], lexer::valid_id, id, error)) return one_line(error);
    if (!lexer::valid_name(args[1])) return one_line("ERR ARG");
    if (!decode_number(args[2], lexer::valid_start, start, error)) return one_line(error);
    if (!decode_number(args[3], lexer::valid_duration, duration, error)) return one_line(error);
    if (!decode_number(args[4], lexer::valid_priority, priority, error)) return one_line(error);
    if (registry.contains(id)) return one_line("ERR DUP");
    journal.record(registry);
    registry.add(domain::make_task(id, args[1], start, duration, priority));
    return one_line("OK REGISTER " + to_string(id) + " " + to_string(start) + " " +
                    to_string(duration) + " " + to_string(priority));
}

vector<string> ops::update_task(Registry &registry, Journal &journal,
                                const vector<string> &args) {
    if (args.size() != 4U) return one_line("ERR SYNTAX");
    i64 id = 0, start = 0, duration = 0, priority = 0;
    string error;
    if (!decode_number(args[0], lexer::valid_id, id, error)) return one_line(error);
    if (!decode_number(args[1], lexer::valid_start, start, error)) return one_line(error);
    if (!decode_number(args[2], lexer::valid_duration, duration, error)) return one_line(error);
    if (!decode_number(args[3], lexer::valid_priority, priority, error)) return one_line(error);
    const Task *previous = registry.get(id);
    if (previous == nullptr) return one_line("ERR NOTFOUND");
    journal.record(registry);
    registry.replace(domain::build_update(*previous, start, duration, priority));
    return one_line("OK UPDATE " + to_string(id) + " " + to_string(start) + " " +
                    to_string(duration) + " " + to_string(priority));
}

vector<string> ops::remove_task(Registry &registry, Journal &journal,
                                const vector<string> &args) {
    if (args.size() != 1U) return one_line("ERR SYNTAX");
    i64 id = 0;
    string error;
    if (!decode_number(args[0], lexer::valid_id, id, error)) return one_line(error);
    if (!registry.contains(id)) return one_line("ERR NOTFOUND");
    journal.record(registry);
    registry.remove(id);
    return one_line("OK REMOVE " + to_string(id) + " " + to_string(registry.count()));
}

vector<string> ops::rollback(Registry &registry, Journal &journal,
                             const vector<string> &args) {
    if (args.size() != 1U) return one_line("ERR SYNTAX");
    i64 steps = 0;
    string error;
    if (!decode_number(args[0], lexer::valid_steps, steps, error)) return one_line(error);
    i64 applied = journal.rollback(registry, steps);
    return one_line("OK ROLLBACK " + to_string(applied) + " " +
                    to_string(registry.count()));
}
