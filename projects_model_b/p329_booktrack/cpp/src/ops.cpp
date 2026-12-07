#include "common.hpp"

#include <sstream>

using namespace std;
using namespace engine;

namespace {

const string *need(const ParsedLine &line, const string &key, Status &status) {
    const string *value = lex_get(line, key);
    if (value == nullptr) {
        status = Status::BadArg;
    }
    return value;
}

}  // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::execute(const ParsedLine &line, string &output) {
    if (line.command == "PROFILE") {
        return profile(line, output);
    }
    if (line.command == "ADD") {
        return add(line, output);
    }
    if (line.command == "READ") {
        return read(line, output);
    }
    if (line.command == "STATUS") {
        return status(line, output);
    }
    if (line.command == "REMOVE") {
        return remove(line, output);
    }
    if (line.command == "REPORT") {
        return report(line, output);
    }
    if (line.command == "ROLLBACK") {
        return rollback(line, output);
    }
    return Status::Syntax;
}

Status OperationEngine::profile(const ParsedLine &line, string &output) {
    Status statusCode = Status::Ok;
    const string *user = need(line, "user", statusCode);
    const string *name = need(line, "name", statusCode);
    const string *goalText = need(line, "goal", statusCode);
    if (statusCode != Status::Ok) {
        return statusCode;
    }
    i64 goal = 0;
    Status statusResult = lex_int(*goalText, 1, 1000000, goal);
    if (statusResult != Status::Ok) {
        return statusResult;
    }
    Profile built;
    statusResult = dom_profile(*user, *name, goal, built);
    if (statusResult != Status::Ok) {
        return statusResult;
    }
    const Profile *old = registry_.findProfile(*user);
    journal_.recordProfile(*user, old);
    registry_.putProfile(built);
    ostringstream text;
    text << "OK PROFILE user=" << *user << " name=" << *name << " goal=" << goal
         << " created=" << (old == nullptr ? 1 : 0);
    output = text.str();
    return Status::Ok;
}

Status OperationEngine::add(const ParsedLine &line, string &output) {
    Status statusCode = Status::Ok;
    const string *user = need(line, "user", statusCode);
    const string *book = need(line, "book", statusCode);
    const string *title = need(line, "title", statusCode);
    const string *pagesText = need(line, "pages", statusCode);
    if (statusCode != Status::Ok) {
        return statusCode;
    }
    i64 total = 0;
    Status statusResult = lex_int(*pagesText, 1, 1000000, total);
    if (statusResult != Status::Ok) {
        return statusResult;
    }
    string stateToken = "want";
    if (const string *stateValue = lex_get(line, "state")) {
        stateToken = *stateValue;
    }
    int stateCode = 0;
    statusResult = dom_parse_status(stateToken, stateCode);
    if (statusResult != Status::Ok) {
        return statusResult;
    }
    if (registry_.findProfile(*user) == nullptr) {
        return Status::NotFound;
    }
    if (registry_.findEntry(*user, *book) != nullptr) {
        return Status::Exists;
    }
    i64 pages = stateCode == 2 ? total : 0;
    Entry built;
    statusResult = dom_entry(*user, *book, *title, total, pages, stateCode, built);
    if (statusResult != Status::Ok) {
        return statusResult;
    }
    journal_.recordEntry("add", nullptr, &built);
    registry_.putEntry(built);
    ostringstream text;
    text << "OK ADD user=" << *user << " book=" << *book
         << " state=" << dom_status_name(stateCode) << " progress=" << pages
         << "/" << total;
    output = text.str();
    return Status::Ok;
}

Status OperationEngine::read(const ParsedLine &line, string &output) {
    Status statusCode = Status::Ok;
    const string *user = need(line, "user", statusCode);
    const string *book = need(line, "book", statusCode);
    const string *deltaText = need(line, "delta", statusCode);
    if (statusCode != Status::Ok) {
        return statusCode;
    }
    i64 delta = 0;
    Status statusResult = lex_int(*deltaText, 1, 1000000, delta);
    if (statusResult != Status::Ok) {
        return statusResult;
    }
    Entry *entry = registry_.findEntry(*user, *book);
    if (entry == nullptr) {
        return Status::NotFound;
    }
    if (entry->status == 2) {
        return Status::State;
    }
    i64 pages = entry->pages + delta;
    if (pages > entry->total) {
        return Status::Range;
    }
    Entry built = *entry;
    built.pages = pages;
    built.status = pages == built.total ? 2 : 1;
    journal_.recordEntry("entry", entry, &built);
    registry_.putEntry(built);
    ostringstream text;
    text << "OK READ user=" << *user << " book=" << *book
         << " state=" << dom_status_name(built.status) << " progress=" << pages
         << "/" << built.total << " finished=" << (built.status == 2 ? 1 : 0);
    output = text.str();
    return Status::Ok;
}

Status OperationEngine::status(const ParsedLine &line, string &output) {
    Status statusCode = Status::Ok;
    const string *user = need(line, "user", statusCode);
    const string *book = need(line, "book", statusCode);
    const string *stateText = need(line, "state", statusCode);
    if (statusCode != Status::Ok) {
        return statusCode;
    }
    int target = 0;
    Status statusResult = dom_parse_status(*stateText, target);
    if (statusResult != Status::Ok) {
        return statusResult;
    }
    Entry *entry = registry_.findEntry(*user, *book);
    if (entry == nullptr) {
        return Status::NotFound;
    }
    ostringstream text;
    if (target == entry->status) {
        text << "OK STATUS user=" << *user << " book=" << *book
             << " state=" << dom_status_name(target) << " progress=" << entry->pages
             << "/" << entry->total;
        output = text.str();
        return Status::Ok;
    }
    i64 pages = entry->pages;
    if (target == 2) {
        pages = entry->total;
    } else if (entry->status == 2) {
        return Status::State;
    } else if (target == 0) {
        if (entry->pages != 0) {
            return Status::State;
        }
        pages = 0;
    }
    Entry built = *entry;
    built.pages = pages;
    built.status = target;
    journal_.recordEntry("entry", entry, &built);
    registry_.putEntry(built);
    text << "OK STATUS user=" << *user << " book=" << *book
         << " state=" << dom_status_name(target) << " progress=" << pages
         << "/" << built.total;
    output = text.str();
    return Status::Ok;
}

Status OperationEngine::remove(const ParsedLine &line, string &output) {
    Status statusCode = Status::Ok;
    const string *user = need(line, "user", statusCode);
    const string *book = need(line, "book", statusCode);
    if (statusCode != Status::Ok) {
        return statusCode;
    }
    Entry *entry = registry_.findEntry(*user, *book);
    if (entry == nullptr) {
        return Status::NotFound;
    }
    journal_.recordEntry("remove", entry, nullptr);
    registry_.removeEntry(*user, *book);
    output = "OK REMOVE user=" + *user + " book=" + *book;
    return Status::Ok;
}

Status OperationEngine::report(const ParsedLine &line, string &output) {
    string scope = "user";
    if (const string *scopeValue = lex_get(line, "scope")) {
        scope = *scopeValue;
    }
    if (scope == "user") {
        Status statusCode = Status::Ok;
        const string *user = need(line, "user", statusCode);
        if (statusCode != Status::Ok) {
            return statusCode;
        }
        if (registry_.findProfile(*user) == nullptr) {
            return Status::NotFound;
        }
        output = met_render_user(*user, met_user_stats(registry_, *user));
        return Status::Ok;
    }
    if (scope == "filter") {
        return reportFilter(line, output);
    }
    if (scope == "leaderboard") {
        string topText = "5";
        if (const string *topValue = lex_get(line, "top")) {
            topText = *topValue;
        }
        i64 top = 0;
        Status statusResult = lex_int(topText, 1, 20, top);
        if (statusResult != Status::Ok) {
            return statusResult;
        }
        auto rows = srch_leaderboard(registry_, top);
        ostringstream text;
        text << "OK LEADERBOARD count=" << rows.size();
        for (size_t index = 0; index < rows.size(); ++index) {
            text << "\n" << met_render_rank(static_cast<i64>(index + 1),
                                           rows[index].first, rows[index].second);
        }
        output = text.str();
        return Status::Ok;
    }
    return Status::BadArg;
}

Status OperationEngine::reportFilter(const ParsedLine &line, string &output) {
    Status statusCode = Status::Ok;
    const string *user = need(line, "user", statusCode);
    if (statusCode != Status::Ok) {
        return statusCode;
    }
    if (registry_.findProfile(*user) == nullptr) {
        return Status::NotFound;
    }
    optional<int> state;
    if (const string *stateValue = lex_get(line, "state")) {
        int parsedState = 0;
        Status statusResult = dom_parse_status(*stateValue, parsedState);
        if (statusResult != Status::Ok) {
            return statusResult;
        }
        state = parsedState;
    }
    string minimumText = "0";
    if (const string *minimumValue = lex_get(line, "min")) {
        minimumText = *minimumValue;
    }
    i64 minimum = 0;
    Status statusResult = lex_int(minimumText, 0, 1000000, minimum);
    if (statusResult != Status::Ok) {
        return statusResult;
    }
    string sortKey;
    if (lex_choice(lex_get(line, "sort") ? *lex_get(line, "sort") : string("book"),
                   {"book", "title", "progress"}, sortKey) != Status::Ok) {
        return Status::BadArg;
    }
    string order;
    if (lex_choice(lex_get(line, "order") ? *lex_get(line, "order") : string("asc"),
                   {"asc", "desc"}, order) != Status::Ok) {
        return Status::BadArg;
    }
    auto rows = srch_filter(registry_, *user, state, minimum, sortKey, order == "desc");
    ostringstream text;
    text << "OK FILTER user=" << *user << " count=" << rows.size();
    for (const Entry &entry : rows) {
        text << "\n" << met_render_row(entry);
    }
    output = text.str();
    return Status::Ok;
}

Status OperationEngine::rollback(const ParsedLine &line, string &output) {
    Status statusCode = Status::Ok;
    const string *stepsText = need(line, "steps", statusCode);
    if (statusCode != Status::Ok) {
        return statusCode;
    }
    i64 steps = 0;
    Status statusResult = lex_int(*stepsText, 1, 1000, steps);
    if (statusResult != Status::Ok) {
        return statusResult;
    }
    i64 undone = 0;
    while (undone < steps && journal_.undo(registry_)) {
        undone += 1;
    }
    ostringstream text;
    text << "OK ROLLBACK undone=" << undone << " remaining=" << journal_.size();
    output = text.str();
    return Status::Ok;
}
