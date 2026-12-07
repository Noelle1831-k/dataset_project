#include "common.hpp"
using namespace std;
using namespace engine;

static const char* KINDS[] = {"art", "music", "dance", "story"};

static bool valid_kind(const string& kind) {
    for (const char* value : KINDS) {
        if (kind == value) return true;
    }
    return false;
}

string engine::dom_status(const Expression& expr) {
    return expr.archived ? "archived" : "active";
}

string engine::dom_line(const Expression& expr) {
    ostringstream out;
    out << "EXPR id=" << expr.id << " kind=" << expr.kind << " region=" << expr.region
        << " duration=" << expr.duration << " score=" << expr.score
        << " status=" << dom_status(expr) << " title=" << expr.title;
    return out.str();
}

Status engine::dom_build(const Args& args, Expression& expr) {
    Status status = lex_text(args, "id", 24, true, "", expr.id);
    if (status != Status::Ok) return status;
    status = lex_text(args, "kind", 8, true, "", expr.kind);
    if (status != Status::Ok) return status;
    if (!valid_kind(expr.kind)) return Status::BadArg;
    status = lex_text(args, "region", 16, true, "", expr.region);
    if (status != Status::Ok) return status;
    status = lex_int(args, "duration", 1, 600, true, 0, expr.duration);
    if (status != Status::Ok) return status;
    status = lex_int(args, "score", 0, 10000, true, 0, expr.score);
    if (status != Status::Ok) return status;
    status = lex_text(args, "title", 32, false, "-", expr.title);
    if (status != Status::Ok) return status;
    expr.archived = false;
    return Status::Ok;
}

Status engine::dom_mutate(Expression& expr, const Args& args) {
    i64 score = expr.score;
    i64 duration = expr.duration;
    bool archived = expr.archived;
    bool changed = false;
    if (args.has("score")) {
        const Status status = lex_int(args, "score", 0, 10000, true, 0, score);
        if (status != Status::Ok) return status;
        changed = true;
    }
    if (args.has("duration")) {
        const Status status = lex_int(args, "duration", 1, 600, true, 0, duration);
        if (status != Status::Ok) return status;
        changed = true;
    }
    if (args.has("status")) {
        string value;
        const Status status = lex_text(args, "status", 8, true, "", value);
        if (status != Status::Ok) return status;
        if (value != "active" && value != "archived") return Status::BadArg;
        archived = value == "archived";
        changed = true;
    }
    if (!changed) return Status::BadArg;
    expr.score = score;
    expr.duration = duration;
    expr.archived = archived;
    return Status::Ok;
}
