#include "common.hpp"
using namespace std;
using namespace engine;
static string upper(string text) {
    for (char& ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return text;
}
static void emit_status(Status status) {
    if (status == Status::Duplicate) cout << "ERR DUPLICATE\n";
    else if (status == Status::NotFound) cout << "ERR NOT_FOUND\n";
    else if (status == Status::Empty) cout << "ERR EMPTY\n";
    else if (status == Status::Unknown) cout << "ERR UNKNOWN\n";
    else cout << "ERR BAD_ARG\n";
}
static void print_lines(const vector<string>& lines) {
    for (const string& line : lines) cout << line << "\n";
}
static bool handle(const string& command, const vector<string>& args, Registry& registry, Engine& engine) {
    if (command == "EXIT" || command == "QUIT") return false;
    if (command == "REGISTER") {
        require_arity(args, 4);
        string pid = decode_id(args[0]);
        Status status = engine.register_profile(pid, decode_int(args[1], 18, 99),
                                                decode_word(args[2]), decode_interests(args[3]));
        if (status == Status::Ok) cout << "OK REGISTER " << pid << "\n"; else emit_status(status);
    } else if (command == "UPDATE") {
        require_arity(args, 4);
        string pid = decode_id(args[0]);
        Status status = engine.update_profile(pid, decode_int(args[1], 18, 99),
                                              decode_word(args[2]), decode_interests(args[3]));
        if (status == Status::Ok) cout << "OK UPDATE " << pid << "\n"; else emit_status(status);
    } else if (command == "REMOVE") {
        require_arity(args, 1);
        string pid = decode_id(args[0]);
        Status status = engine.remove_profile(pid);
        if (status == Status::Ok) cout << "OK REMOVE " << pid << "\n"; else emit_status(status);
    } else if (command == "MATCH") {
        require_arity(args, 2);
        string pid = decode_id(args[0]);
        int limit = decode_int(args[1], 1, 10);
        if (registry.find(pid) == nullptr) emit_status(Status::NotFound);
        else print_lines(render_matches(rank_matches(registry, pid, limit)));
    } else if (command == "FILTER") {
        require_arity(args, 4);
        int low = decode_int(args[0], 0, 120), high = decode_int(args[1], 0, 120);
        if (low > high) throw LexError("BAD_ARG");
        string city = args[2] == "any" ? "" : decode_word(args[2]);
        string interest = args[3] == "any" ? "" : decode_word(args[3]);
        print_lines(render_filter(filter_profiles(registry, low, high, city, interest)));
    } else if (command == "ROLLBACK") {
        require_arity(args, 1);
        int applied = 0, remaining = 0;
        Status status = engine.rollback(decode_int(args[0], 0, 100), applied, remaining);
        if (status == Status::Ok) cout << "ROLLBACK " << applied << " " << remaining << "\n";
        else emit_status(status);
    } else if (command == "REPORT") {
        require_arity(args, 0);
        print_lines(render_report(compute_stats(registry)));
    } else { emit_status(Status::Unknown); }
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    Engine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) continue;
        string command = upper(tokens[0]);
        vector<string> args(tokens.begin() + 1, tokens.end());
        try { if (!handle(command, args, registry, engine)) break; }
        catch (const LexError&) { emit_status(Status::BadArg); }
    }
    return 0;
}
