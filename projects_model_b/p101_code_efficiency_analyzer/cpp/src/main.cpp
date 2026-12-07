#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool is_blank(const string &raw) {
    for (char ch : raw) {
        if (!isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

vector<string> handle_filter(const Fields &fields, Registry &registry) {
    FilterSpec spec = read_spec(fields);
    vector<Record> kept = select(registry.records(), spec);
    vector<string> lines;
    lines.push_back(render_filter_header(kept.size()));
    for (const Record &record : kept) {
        lines.push_back(render_row(record));
    }
    return lines;
}

vector<string> handle_board(const Fields &fields, Registry &registry) {
    BoardArgs args = read_board_args(fields);
    vector<Record> ranked = leaderboard(registry.records(), args.metric, args.top);
    vector<string> lines;
    lines.push_back(render_board_header(ranked.size(), args.metric));
    int position = 0;
    while (position < static_cast<int>(ranked.size())) {
        const Record &record = ranked[static_cast<size_t>(position)];
        lines.push_back(render_rank(position + 1, record, args.metric,
                                    sort_value(record, args.metric)));
        position += 1;
    }
    return lines;
}

vector<string> handle_report(const Fields &fields, Registry &registry) {
    reject_extra(fields, {"id"});
    i64 rid = decode_int(require_field(fields, "id"), 1, 99999);
    const Record *record = registry.get(rid);
    if (record == nullptr) {
        throw Fault("NOT_FOUND");
    }
    vector<string> lines;
    lines.push_back(render_report(*record));
    return lines;
}

vector<string> handle_inspect(const Fields &fields, Registry &registry, Journal &journal) {
    if (!fields.empty()) {
        throw Fault("BAD_ARG");
    }
    vector<string> lines;
    lines.push_back(render_inspect(compute_stats(registry.records()), registry, journal));
    return lines;
}

Status dispatch(const string &verb, const Fields &fields, Engine &engine,
                Registry &registry, Journal &journal, vector<string> &lines) {
    if (verb == "REGISTER") {
        lines = engine.run_register(fields);
    } else if (verb == "UPDATE") {
        lines = engine.run_update(fields);
    } else if (verb == "REMOVE") {
        lines = engine.run_remove(fields);
    } else if (verb == "ROLLBACK") {
        lines = engine.run_rollback(fields);
    } else if (verb == "FILTER") {
        lines = handle_filter(fields, registry);
    } else if (verb == "LEADERBOARD") {
        lines = handle_board(fields, registry);
    } else if (verb == "REPORT") {
        lines = handle_report(fields, registry);
    } else if (verb == "INSPECT") {
        lines = handle_inspect(fields, registry, journal);
    } else {
        throw Fault("UNKNOWN");
    }
    return Status::Ok;
}

int run_stream(istream &input, ostream &output) {
    Registry registry;
    Journal journal;
    Engine engine(registry, journal);
    string raw;
    while (getline(input, raw)) {
        if (is_blank(raw)) {
            continue;
        }
        string verb;
        vector<string> tokens;
        Fields fields;
        vector<string> lines;
        try {
            split_line(raw, verb, tokens);
            if (verb == "EXIT" || verb == "QUIT") {
                break;
            }
            fields = parse_pairs(tokens);
            dispatch(verb, fields, engine, registry, journal, lines);
        } catch (const Fault &fault) {
            output << "ERR " << fault.code << "\n";
            continue;
        } catch (const exception &) {
            output << "ERR BAD_ARG\n";
            continue;
        }
        for (const string &line : lines) {
            output << line << "\n";
        }
    }
    return 0;
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    return run_stream(cin, cout);
}
