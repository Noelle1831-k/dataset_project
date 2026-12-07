#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Outcome dispatch(OperationEngine &engine, const string &command,
                 const vector<string> &args) {
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            return fail("BAD_ARG");
        }
        return succeed({"BYE"});
    }
    const set<string> commands = {"REGISTER", "UPDATE", "REMOVE", "SEARCH",
                                  "FILTER", "ROLLBACK"};
    if (commands.find(command) == commands.end()) {
        return fail("UNKNOWN_CMD");
    }
    Pairs pairs;
    string error;
    if (!lex_decode_pairs(args, pairs, error)) {
        return fail(error);
    }
    if (command == "REGISTER") {
        return engine.register_book(pairs);
    }
    if (command == "UPDATE") {
        return engine.update_book(pairs);
    }
    if (command == "REMOVE") {
        return engine.remove_book(pairs);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(pairs);
    }
    if (command == "SEARCH") {
        SearchSpec spec;
        if (!srch_parse_search(pairs, spec, error)) {
            return fail(error);
        }
        vector<Book> books = engine.registry().all_books();
        vector<RankedBook> hits = srch_search(books, spec.query, spec.limit);
        vector<Book> selected;
        for (const RankedBook &hit : hits) {
            selected.push_back(hit.book);
        }
        Stats stats = met_evaluate(selected);
        vector<string> lines = {met_render_header("SEARCH", stats.count)};
        for (const RankedBook &hit : hits) {
            lines.push_back(met_render_book(hit.book, hit.score));
        }
        lines.push_back(met_render_stats(stats));
        return succeed(lines);
    }
    FilterSpec spec;
    if (!srch_parse_filter(pairs, spec, error)) {
        return fail(error);
    }
    vector<Book> books = engine.registry().all_books();
    vector<Book> selected = srch_filter(books, spec);
    Stats stats = met_evaluate(selected);
    vector<string> lines = {met_render_header("FILTER", stats.count)};
    for (const Book &book : selected) {
        lines.push_back(met_render_book(book, 0));
    }
    lines.push_back(met_render_stats(stats));
    return succeed(lines);
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        SplitLine parsed = lex_parse_line(line);
        if (parsed.blank) {
            continue;
        }
        Outcome result = dispatch(engine, parsed.command, parsed.args);
        if (!result.ok) {
            cout << "ERR " << result.error << "\n";
        } else {
            for (const string &output : result.lines) {
                cout << output << "\n";
            }
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (result.ok) {
                break;
            }
        }
    }
    return 0;
}
