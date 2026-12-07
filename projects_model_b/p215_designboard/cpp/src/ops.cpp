#include "common.hpp"

namespace engine {

namespace {

const vector<string>& define_keys() {
    static const vector<string> keys = {"id", "kind", "x", "y", "w", "h",
                                        "style", "note"};
    return keys;
}

const vector<string>& update_keys() {
    static const vector<string> keys = {"id", "dx", "dy", "scale", "style", "note"};
    return keys;
}

bool is_update_field(const string& key) {
    return key == "dx" || key == "dy" || key == "scale" || key == "style" ||
           key == "note";
}

}  // namespace

Registry& Engine::registry() {
    return registry_;
}

vector<string> Engine::execute(const string& cmd, const map<string, string>& pairs) {
    vector<string> (Engine::*handler)(const map<string, string>&) = nullptr;
    bool mutates = false;
    if (cmd == "DEFINE") {
        handler = &Engine::handle_define;
        mutates = true;
    } else if (cmd == "UPDATE") {
        handler = &Engine::handle_update;
        mutates = true;
    } else if (cmd == "LINK") {
        handler = &Engine::handle_link;
        mutates = true;
    } else if (cmd == "FILTER") {
        handler = &Engine::handle_filter;
    } else if (cmd == "INSPECT") {
        handler = &Engine::handle_inspect;
    } else if (cmd == "ROLLBACK") {
        handler = &Engine::handle_rollback;
    } else if (cmd == "REPORT") {
        handler = &Engine::handle_report;
    }
    if (handler == nullptr) {
        throw Failure("UNKNOWN_CMD");
    }
    Snapshot pre;
    if (mutates) {
        pre = registry_.snapshot();
        registry_.rev += 1;
    }
    vector<string> lines;
    try {
        lines = (this->*handler)(pairs);
    } catch (Failure&) {
        if (mutates) {
            registry_.rev -= 1;
        }
        throw;
    } catch (...) {
        if (mutates) {
            registry_.rev -= 1;
        }
        throw;
    }
    if (mutates) {
        journal_.record(pre);
    }
    return lines;
}

vector<string> Engine::handle_define(const map<string, string>& pairs) {
    reject_extra(pairs, define_keys());
    const string eid = decode_id(require_key(pairs, "id"));
    const string kind = decode_enum(require_key(pairs, "kind"), kinds());
    const int x = static_cast<int>(decode_int(has_key(pairs, "x") ? pairs.at("x") : "0", 0, 1000));
    const int y = static_cast<int>(decode_int(has_key(pairs, "y") ? pairs.at("y") : "0", 0, 1000));
    const int w = static_cast<int>(decode_int(has_key(pairs, "w") ? pairs.at("w") : "100", 1, 1000));
    const int h = static_cast<int>(decode_int(has_key(pairs, "h") ? pairs.at("h") : "100", 1, 1000));
    const string style = decode_enum(has_key(pairs, "style") ? pairs.at("style") : "solid", styles());
    const string note = has_key(pairs, "note") ? decode_note(pairs.at("note")) : "";
    Element element = build_element(eid, kind, x, y, w, h, style, note);
    registry_.add(element);
    return {std::string("OK DEFINE ") + element_fields(element) +
            " total=" + std::to_string(registry_.count())};
}

vector<string> Engine::handle_update(const map<string, string>& pairs) {
    reject_extra(pairs, update_keys());
    const string eid = decode_id(require_key(pairs, "id"));
    bool touched = false;
    for (const pair<const string, string>& entry : pairs) {
        if (is_update_field(entry.first)) {
            touched = true;
        }
    }
    if (!touched) {
        throw Failure("BAD_ARG");
    }
    Element& element = registry_.get_mut(eid);
    const int dx = static_cast<int>(decode_int(has_key(pairs, "dx") ? pairs.at("dx") : "0", -2000, 2000));
    const int dy = static_cast<int>(decode_int(has_key(pairs, "dy") ? pairs.at("dy") : "0", -2000, 2000));
    if (has_key(pairs, "scale")) {
        apply_scale(element, static_cast<int>(decode_int(pairs.at("scale"), 100, 40000)));
    }
    if (has_key(pairs, "dx") || has_key(pairs, "dy")) {
        apply_move(element, dx, dy);
    }
    if (has_key(pairs, "style")) {
        element.style = decode_enum(pairs.at("style"), styles());
    }
    if (has_key(pairs, "note")) {
        element.note = decode_note(pairs.at("note"));
    }
    return {std::string("OK UPDATE id=") + element.eid +
            " x=" + std::to_string(element.x) +
            " y=" + std::to_string(element.y) +
            " w=" + std::to_string(element.w) +
            " h=" + std::to_string(element.h) +
            " style=" + element.style +
            " rev=" + std::to_string(registry_.rev)};
}

vector<string> Engine::handle_link(const map<string, string>& pairs) {
    static const vector<string> allowed = {"from", "to", "label"};
    reject_extra(pairs, allowed);
    const string source = decode_id(require_key(pairs, "from"));
    const string target = decode_id(require_key(pairs, "to"));
    const string label = decode_enum(has_key(pairs, "label") ? pairs.at("label") : "flow", labels());
    registry_.link(source, target, label);
    return {std::string("OK LINK from=") + source + " to=" + target +
            " label=" + label + " edges=" + std::to_string(registry_.edge_count())};
}

vector<string> Engine::handle_inspect(const map<string, string>& pairs) {
    static const vector<string> allowed = {"id"};
    reject_extra(pairs, allowed);
    const string eid = decode_id(require_key(pairs, "id"));
    const Element& element = registry_.get(eid);
    vector<string> lines;
    lines.push_back(std::string("OK INSPECT ") + element_fields(element) +
                    " area=" + std::to_string(box_area(element)) +
                    " rev=" + std::to_string(registry_.rev));
    if (!element.note.empty()) {
        lines.push_back("NOTE text=" + element.note);
    }
    vector<pair<string, string>> outgoing = registry_.outgoing(eid);
    std::sort(outgoing.begin(), outgoing.end());
    for (const pair<string, string>& edge : outgoing) {
        lines.push_back("EDGE to=" + edge.first + " label=" + edge.second);
    }
    return lines;
}

vector<string> Engine::handle_filter(const map<string, string>& pairs) {
    return run_filter(registry_, pairs);
}

vector<string> Engine::handle_rollback(const map<string, string>& pairs) {
    static const vector<string> allowed = {"n"};
    reject_extra(pairs, allowed);
    const int count = static_cast<int>(decode_int(require_key(pairs, "n"), 1, 1000));
    Snapshot base;
    int undone = 0;
    const Status status = journal_.rollback(count, base, undone);
    if (status == Status::Empty) {
        throw Failure("EMPTY");
    }
    if (status != Status::Ok) {
        throw Failure("BAD_ARG");
    }
    registry_.restore(base);
    return {std::string("OK ROLLBACK undone=") + std::to_string(undone) +
            " rev=" + std::to_string(registry_.rev) +
            " elements=" + std::to_string(registry_.count())};
}

vector<string> Engine::handle_report(const map<string, string>& pairs) {
    reject_extra(pairs, vector<string>());
    return render_report(registry_);
}

}  // namespace engine
