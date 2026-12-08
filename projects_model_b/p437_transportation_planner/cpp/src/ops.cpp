#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

FieldSpec specInt(i64 low, i64 high) {
    FieldSpec spec;
    spec.kind = FieldKind::Int;
    spec.low = low;
    spec.high = high;
    return spec;
}

FieldSpec specId() {
    FieldSpec spec;
    spec.kind = FieldKind::Id;
    return spec;
}

FieldSpec specMode() {
    FieldSpec spec;
    spec.kind = FieldKind::Mode;
    return spec;
}

FieldSpec specChoice(const vector<string> &options, const string &code) {
    FieldSpec spec;
    spec.kind = FieldKind::Choice;
    spec.options = options;
    spec.code = code;
    return spec;
}

Schema buildAddSchema() {
    Schema schema;
    schema["id"] = specId();
    schema["mode"] = specMode();
    schema["dist"] = specInt(1, 1000000);
    schema["dur"] = specInt(1, 100000);
    schema["cost"] = specInt(0, 10000000);
    return schema;
}

Schema buildUpdateSchema() {
    Schema schema;
    schema["id"] = specId();
    schema["field"] = specChoice({"dist", "dur", "cost"}, "BAD_VALUE");
    schema["value"] = specInt(0, 10000000);
    return schema;
}

Schema buildIdSchema() {
    Schema schema;
    schema["id"] = specId();
    return schema;
}

Schema buildRollbackSchema() {
    Schema schema;
    schema["n"] = specInt(1, 1000);
    return schema;
}

Schema buildFilterSchema() {
    Schema schema;
    schema["mode"] = specMode();
    schema["maxcost"] = specInt(0, 10000000);
    schema["mindist"] = specInt(1, 1000000);
    schema["minscore"] = specInt(0, 10000);
    schema["sort"] = specChoice({"score", "dist", "dur", "cost", "id"}, "BAD_SORT");
    schema["k"] = specInt(1, 1000);
    return schema;
}

Schema buildRankSchema() {
    Schema schema;
    schema["mode"] = specMode();
    schema["k"] = specInt(1, 1000);
    return schema;
}

const Schema kAddSchema = buildAddSchema();
const Schema kUpdateSchema = buildUpdateSchema();
const Schema kIdSchema = buildIdSchema();
const Schema kRollbackSchema = buildRollbackSchema();
const Schema kFilterSchema = buildFilterSchema();
const Schema kRankSchema = buildRankSchema();

}  // namespace

const Schema &engine::opsAddSchema() {
    return kAddSchema;
}

const Schema &engine::opsUpdateSchema() {
    return kUpdateSchema;
}

const Schema &engine::opsIdSchema() {
    return kIdSchema;
}

const Schema &engine::opsRollbackSchema() {
    return kRollbackSchema;
}

const Schema &engine::opsFilterSchema() {
    return kFilterSchema;
}

const Schema &engine::opsRankSchema() {
    return kRankSchema;
}

void engine::opsInit(Engine &engine) {
    regInit(engine.registry);
    jrnInit(engine.journal);
}

bool engine::opsIsMutation(const string &verb) {
    return verb == "ADD" || verb == "UPDATE" || verb == "REMOVE" || verb == "ROLLBACK";
}

void engine::opsApply(Engine &engine, const Request &request, vector<string> &lines) {
    ValueSet values;
    string err;
    if (request.verb == "ADD") {
        if (!decodeRequest(request.fields, kAddSchema, {"id", "mode", "dist", "dur", "cost"},
                           values, err)) {
            lines.push_back("ERR " + err);
            return;
        }
        string rid = textValue(values, "id");
        if (regHas(engine.registry, rid)) {
            lines.push_back("ERR DUP_ID");
            return;
        }
        Route route = domBuild(values);
        jrnRecord(engine.journal, "ADD", regSnapshot(engine.registry), 512);
        regAdd(engine.registry, route);
        lines.push_back("OK ADD id=" + rid + " total=" +
                        to_string(static_cast<i64>(engine.registry.routes.size())));
        return;
    }
    if (request.verb == "UPDATE") {
        if (!decodeRequest(request.fields, kUpdateSchema, {"id", "field", "value"}, values,
                           err)) {
            lines.push_back("ERR " + err);
            return;
        }
        string rid = textValue(values, "id");
        string field = textValue(values, "field");
        if (!regHas(engine.registry, rid)) {
            lines.push_back("ERR NOT_FOUND");
            return;
        }
        i64 low = 0;
        i64 high = 0;
        if (!domFieldBounds(field, low, high)) {
            lines.push_back("ERR BAD_VALUE");
            return;
        }
        i64 value = numValue(values, "value");
        if (value < low || value > high) {
            lines.push_back("ERR BAD_VALUE");
            return;
        }
        jrnRecord(engine.journal, "UPDATE", regSnapshot(engine.registry), 512);
        regUpdate(engine.registry, rid, field, value);
        lines.push_back("OK UPDATE id=" + rid + " field=" + field + " value=" + to_string(value));
        return;
    }
    if (request.verb == "REMOVE") {
        if (!decodeRequest(request.fields, kIdSchema, {"id"}, values, err)) {
            lines.push_back("ERR " + err);
            return;
        }
        string rid = textValue(values, "id");
        if (!regHas(engine.registry, rid)) {
            lines.push_back("ERR NOT_FOUND");
            return;
        }
        jrnRecord(engine.journal, "REMOVE", regSnapshot(engine.registry), 512);
        regRemove(engine.registry, rid);
        lines.push_back("OK REMOVE id=" + rid + " remaining=" +
                        to_string(static_cast<i64>(engine.registry.routes.size())));
        return;
    }
    if (request.verb == "ROLLBACK") {
        if (!decodeRequest(request.fields, kRollbackSchema, {"n"}, values, err)) {
            lines.push_back("ERR " + err);
            return;
        }
        Snapshot state;
        string undoErr;
        i64 actual = 0;
        if (!jrnUndo(engine.journal, numValue(values, "n"), state, undoErr, actual)) {
            lines.push_back("ERR " + undoErr);
            return;
        }
        regRestore(engine.registry, state);
        lines.push_back("OK ROLLBACK restored=" + to_string(actual) + " depth=" +
                        to_string(jrnDepth(engine.journal)));
        return;
    }
}
