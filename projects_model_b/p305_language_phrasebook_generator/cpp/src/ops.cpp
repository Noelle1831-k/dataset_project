#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct Pick {
    bool ok = true;
    int value = 0;
};

Pick pick_value(const Fields& fields, const string& key, int low, int high, int fallback) {
    if (!fields.has(key)) return {true, fallback};
    optional<int> parsed = parse_int(fields.values.at(key));
    if (!parsed.has_value() || parsed.value() < low || parsed.value() > high) {
        return {false, 0};
    }
    return {true, parsed.value()};
}

vector<string> fail(const string& code) {
    return {"ERR " + code};
}
}  // namespace

vector<string> OperationEngine::execute(const string& command, const Fields& fields,
                                        Registry& registry, Journal& journal) {
    if (command == "REGISTER") {
        if (!require_fields(fields, {"id", "level", "goal"}, {"id", "level", "goal"}).empty()) return fail("ARG");
        const string& id = fields.values.at("id");
        if (!is_word(id, 10)) return fail("ARG");
        Pick level = pick_value(fields, "level", 1, 5, 0);
        if (!level.ok) return fail("ARG");
        if (!is_goal(fields.values.at("goal"))) return fail("ARG");
        if (registry.get(id) != nullptr) return fail("EXISTS");
        if (registry.count() >= MAX_BOOKS) return fail("LIMIT");
        Book book = make_book(id, level.value, fields.values.at("goal"));
        registry.add(book);
        journal.record("REGISTER", nullptr, id);
        return {"OK REGISTER " + id + " level=" + to_string(level.value) + " goal=" + book.goal};
    }
    if (command == "ADD") {
        if (!require_fields(fields, {"id", "text", "cat", "level"}, {"id", "text", "cat"}).empty()) return fail("ARG");
        Book* book = registry.get(fields.values.at("id"));
        if (book == nullptr) return fail("NOT_FOUND");
        if (!is_word(fields.values.at("text")) || !is_category(fields.values.at("cat"))) return fail("ARG");
        Pick level = pick_value(fields, "level", 1, 5, 1);
        if (!level.ok) return fail("ARG");
        if (static_cast<int>(book->phrases.size()) >= MAX_PHRASES) return fail("LIMIT");
        Book before = copy_book(*book);
        int pid = book->next_pid++;
        book->phrases.push_back({pid, fields.values.at("text"), fields.values.at("cat"), level.value, 0, 0});
        journal.record("ADD", &before, book->id);
        return {"OK ADD " + book->id + " pid=" + to_string(pid) + " cat=" + fields.values.at("cat") + " level=" + to_string(level.value)};
    }
    if (command == "UPDATE") {
        if (!require_fields(fields, {"id", "level", "goal"}, {"id"}).empty()) return fail("ARG");
        if (fields.values.size() == 1) return fail("ARG");
        Book* book = registry.get(fields.values.at("id"));
        if (book == nullptr) return fail("NOT_FOUND");
        Pick level = pick_value(fields, "level", 1, 5, book->level);
        if (!level.ok) return fail("ARG");
        string goal = fields.has("goal") ? fields.values.at("goal") : book->goal;
        if (!is_goal(goal)) return fail("ARG");
        Book before = copy_book(*book);
        book->level = level.value;
        book->goal = goal;
        journal.record("UPDATE", &before, book->id);
        return {"OK UPDATE " + book->id + " level=" + to_string(book->level) + " goal=" + book->goal};
    }
    if (command == "REMOVE") {
        if (!require_fields(fields, {"id", "pid"}, {"id"}).empty()) return fail("ARG");
        Book* book = registry.get(fields.values.at("id"));
        if (book == nullptr) return fail("NOT_FOUND");
        Pick pid = pick_value(fields, "pid", 1, 1000000, 0);
        if (!pid.ok) return fail("ARG");
        Book before = copy_book(*book);
        if (!fields.has("pid")) {
            registry.remove(book->id);
            journal.record("REMOVE_BOOK", &before, before.id);
            return {"OK REMOVE book=" + before.id};
        }
        Phrase* phrase = find_phrase(*book, pid.value);
        if (phrase == nullptr) return fail("NOT_FOUND");
        book->phrases.erase(book->phrases.begin() + (phrase - book->phrases.data()));
        journal.record("REMOVE_PHRASE", &before, book->id);
        return {"OK REMOVE " + book->id + " pid=" + to_string(pid.value)};
    }
    if (command == "QUIZ") {
        if (!require_fields(fields, {"id", "pid", "ok"}, {"id", "pid", "ok"}).empty()) return fail("ARG");
        Book* book = registry.get(fields.values.at("id"));
        if (book == nullptr) return fail("NOT_FOUND");
        Pick pid = pick_value(fields, "pid", 1, 1000000, 0);
        if (!pid.ok) return fail("ARG");
        Pick ok = pick_value(fields, "ok", 0, 1, 0);
        if (!ok.ok) return fail("ARG");
        Phrase* phrase = find_phrase(*book, pid.value);
        if (phrase == nullptr) return fail("NOT_FOUND");
        Book before = copy_book(*book);
        phrase->attempts += 1;
        phrase->correct += ok.value;
        journal.record("QUIZ", &before, book->id);
        return {"OK QUIZ " + book->id + " pid=" + to_string(pid.value) + " attempts=" + to_string(phrase->attempts) + " correct=" + to_string(phrase->correct)};
    }
    if (command == "LEADERBOARD") {
        if (!require_fields(fields, {"top", "category", "level"}, {}).empty()) return fail("ARG");
        Pick top = pick_value(fields, "top", 1, 50, 5);
        if (!top.ok) return fail("ARG");
        string category = fields.has("category") ? fields.values.at("category") : "";
        if (!category.empty() && !is_category(category)) return fail("ARG");
        Pick level = pick_value(fields, "level", 1, 5, 0);
        if (!level.ok) return fail("ARG");
        return build_leaderboard(registry, top.value, category, level.value);
    }
    if (command == "ROLLBACK") {
        if (!require_fields(fields, {"n"}, {"n"}).empty()) return fail("ARG");
        Pick count = pick_value(fields, "n", 1, 100, 0);
        if (!count.ok) return fail("ARG");
        if (journal.size() == 0) return fail("EMPTY");
        if (count.value > journal.size()) return fail("ARG");
        int restored = journal.rollback(registry, count.value);
        return {"OK ROLLBACK restored=" + to_string(restored) + " depth=" + to_string(journal.size())};
    }
    return fail("SYNTAX");
}
