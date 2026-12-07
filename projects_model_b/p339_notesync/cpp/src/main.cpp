#include "common.hpp"
using namespace std;
using namespace engine;

struct Result {
    bool stop = false;
    vector<string> lines;
};

vector<string> handle_filter(const vector<string> &tokens, Registry &registry) {
    map<string, string> fields = parse_options(tokens,
        {"owner", "tag", "min_words", "sort", "order", "top"});
    optional<string> owner;
    optional<string> tag;
    optional<i64> minimum;
    if (fields.count("owner") != 0) {
        owner = parse_identifier(fields["owner"]);
    }
    if (fields.count("tag") != 0) {
        tag = parse_identifier(fields["tag"]);
    }
    if (fields.count("min_words") != 0) {
        minimum = parse_integer(fields["min_words"], 0, MAX_WORDS);
    }
    string sort_key = fields.count("sort") != 0 ? fields["sort"] : "words";
    string order = fields.count("order") != 0 ? fields["order"] : "desc";
    for (char &character : sort_key) {
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    for (char &character : order) {
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    if (!(sort_key == "words" || sort_key == "id" || sort_key == "version") ||
        !(order == "asc" || order == "desc")) {
        throw ProtocolError("ARG");
    }
    optional<i64> top;
    if (fields.count("top") != 0) {
        top = parse_integer(fields["top"], 1, MAX_TOP);
    }
    vector<Note> rows = filter_notes(registry.active_notes(), owner, tag,
        minimum, sort_key, order, top);
    vector<string> lines;
    lines.push_back(format_filter(rows.size()));
    for (const Note &note : rows) {
        lines.push_back(format_note(note));
    }
    return lines;
}

vector<string> handle_report(const vector<string> &tokens, Registry &registry,
                             JournalLog &journal) {
    map<string, string> fields = parse_options(tokens, {"id", "top"});
    if (fields.count("id") != 0 && fields.count("top") != 0) {
        throw ProtocolError("ARG");
    }
    vector<Note> active = registry.active_notes();
    if (fields.count("id") != 0) {
        string note_id = parse_identifier(fields["id"]);
        Note &note = registry.lookup(note_id, true);
        vector<string> lines;
        lines.push_back(format_note(note));
        for (const Revision &revision : journal.revisions(note_id)) {
            lines.push_back(format_history(revision));
        }
        return lines;
    }
    i64 limit = fields.count("top") != 0
        ? parse_integer(fields["top"], 1, MAX_TOP) : 5;
    vector<OwnerRow> rows = owner_leaderboard(active, limit);
    vector<string> ranks = format_ranks(rows, limit);
    if (fields.count("top") != 0) {
        return ranks;
    }
    vector<string> lines;
    lines.push_back(format_stats(active, registry.counters().deleted));
    lines.insert(lines.end(), ranks.begin(), ranks.end());
    return lines;
}

Result dispatch(const Line &line, OperationEngine &engine, Registry &registry,
                JournalLog &journal) {
    Result result;
    const string &command = line.command;
    const vector<string> &tokens = line.tokens;
    if (command == "CREATE") {
        parse_exact(tokens, 4);
        result.lines.push_back(engine.create(parse_identifier(tokens[0]),
            parse_identifier(tokens[1]),
            parse_integer(tokens[2], 0, MAX_WORDS),
            parse_identifier(tokens[3])));
    } else if (command == "EDIT") {
        parse_exact(tokens, 3);
        result.lines.push_back(engine.edit(parse_identifier(tokens[0]),
            parse_integer(tokens[1], -MAX_WORDS, MAX_WORDS),
            parse_identifier(tokens[2])));
    } else if (command == "SHARE") {
        parse_exact(tokens, 2);
        result.lines.push_back(engine.share(parse_identifier(tokens[0]),
            parse_identifier(tokens[1])));
    } else if (command == "REMOVE") {
        parse_exact(tokens, 1);
        result.lines.push_back(engine.remove(parse_identifier(tokens[0])));
    } else if (command == "RESTORE") {
        parse_exact(tokens, 2);
        result.lines.push_back(engine.restore(parse_identifier(tokens[0]),
            parse_integer(tokens[1], 1, MAX_WORDS)));
    } else if (command == "FILTER") {
        result.lines = handle_filter(tokens, registry);
    } else if (command == "REPORT") {
        result.lines = handle_report(tokens, registry, journal);
    } else {
        throw ProtocolError("SYNTAX");
    }
    return result;
}

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        Line line;
        if (!tokenize(raw, line)) {
            continue;
        }
        if (line.command == "EXIT" || line.command == "QUIT") {
            if (!line.tokens.empty()) {
                cout << "ERR ARG\n";
                continue;
            }
            break;
        }
        try {
            Result result = dispatch(line, engine, registry, journal);
            for (const string &output : result.lines) {
                cout << output << "\n";
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code << "\n";
        } catch (const exception &) {
            cout << "ERR STATE\n";
        }
    }
    return 0;
}
