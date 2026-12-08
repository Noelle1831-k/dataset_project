#include "common.hpp"

using namespace std;
using namespace engine;

string engine::renderAck(const string &action, const Flow &flow) {
    ostringstream out;
    out << "OK " << action << " id=" << flow.id << " bytes=" << flow.bytes
        << " score=" << flow.score << " severity=" << severityName(flow.severity)
        << " alert=" << flow.alert;
    return out.str();
}

Lines OperationEngine::registerFlow(const Pairs &pairs) {
    requireKeys(pairs, Lines{"id", "src", "dst", "proto", "bytes", "port"});
    string id = validateId(pairs.at("id"));
    string src = validateIp(pairs.at("src"));
    string dst = validateIp(pairs.at("dst"));
    string proto = validateProto(pairs.at("proto"));
    i64 bytes = validateBytes(pairs.at("bytes"));
    i64 port = validatePort(pairs.at("port"));
    if (registry.find(id) != nullptr) {
        throw LexError("DUPLICATE");
    }
    Flow flow = createFlow(id, src, dst, proto, bytes, port);
    journal.record("REGISTER", id, registry.snapshot());
    registry.add(flow);
    return Lines{renderAck("REGISTER", flow)};
}

Lines OperationEngine::updateFlow(const Pairs &pairs) {
    requireKeys(pairs, Lines{"id", "bytes"});
    string id = validateId(pairs.at("id"));
    i64 bytes = validateBytes(pairs.at("bytes"));
    const Flow *previous = registry.find(id);
    if (previous == nullptr) {
        throw LexError("NOT_FOUND");
    }
    Flow flow = rescoreFlow(*previous, bytes);
    journal.record("UPDATE", id, registry.snapshot());
    registry.replace(flow);
    return Lines{renderAck("UPDATE", flow)};
}

Lines OperationEngine::removeFlow(const Pairs &pairs) {
    requireKeys(pairs, Lines{"id"});
    string id = validateId(pairs.at("id"));
    if (registry.find(id) == nullptr) {
        throw LexError("NOT_FOUND");
    }
    journal.record("REMOVE", id, registry.snapshot());
    registry.remove(id);
    ostringstream out;
    out << "OK REMOVE id=" << id << " remaining=" << registry.count();
    return Lines{out.str()};
}

Lines OperationEngine::rollbackFlow(const Pairs &pairs) {
    requireKeys(pairs, Lines{});
    JournalEntry entry;
    if (journal.pop(entry) == Status::Empty) {
        throw LexError("EMPTY_JOURNAL");
    }
    registry.restore(entry.frames);
    ostringstream out;
    out << "OK ROLLBACK action=" << entry.action << " id=" << entry.id
        << " depth=" << journal.depth();
    return Lines{out.str()};
}
