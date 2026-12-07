#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::ops_register(Registry& registry, Journal& journal, const Args& args) {
    if (lex_unknown(args, {"id", "kind", "region", "duration", "score", "title"})) return {"ERR ARG"};
    Expression expr;
    const Status status = dom_build(args, expr);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    if (registry.contains(expr.id)) return {"ERR DUP"};
    if (registry.size() >= 300) return {"ERR STATE"};
    journal.record(registry);
    registry.add(expr);
    return {"OK id=" + expr.id + " total=" + to_string(registry.size())};
}

vector<string> engine::ops_update(Registry& registry, Journal& journal, const Args& args) {
    if (lex_unknown(args, {"id", "score", "duration", "status"})) return {"ERR ARG"};
    string id;
    const Status text = lex_text(args, "id", 24, true, "", id);
    if (text != Status::Ok) return {"ERR " + lex_code(text)};
    Expression* old = registry.get(id);
    if (old == nullptr) return {"ERR NOTFOUND"};
    Expression work = *old;
    const Status status = dom_mutate(work, args);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    journal.record(registry);
    registry.replace(work);
    return {"OK id=" + id + " score=" + to_string(work.score) + " status=" + dom_status(work)};
}

vector<string> engine::ops_remove(Registry& registry, Journal& journal, const Args& args) {
    if (lex_unknown(args, {"id"})) return {"ERR ARG"};
    string id;
    const Status status = lex_text(args, "id", 24, true, "", id);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    if (!registry.contains(id)) return {"ERR NOTFOUND"};
    journal.record(registry);
    registry.remove(id);
    return {"OK id=" + id + " total=" + to_string(registry.size())};
}

vector<string> engine::ops_rollback(Registry& registry, Journal& journal, const Args& args) {
    if (lex_unknown(args, {"n"})) return {"ERR ARG"};
    i64 count = 0;
    const Status status = lex_int(args, "n", 1, 256, true, 0, count);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    if (journal.empty()) return {"ERR EMPTY"};
    if (static_cast<size_t>(count) > journal.checkpoint()) return {"ERR ARG"};
    journal.rollback(registry, static_cast<int>(count));
    return {"OK undone=" + to_string(count) + " total=" + to_string(registry.size())};
}
