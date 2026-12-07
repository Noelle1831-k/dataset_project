#include "app.hpp"

using namespace std;

vector<string> handle_def(Store &store, SnapshotList &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 4) {
        out.push_back("ERR ARG");
        return out;
    }
    string gid = args[0];
    string gtype;
    int angle = 0;
    int opacity = 0;
    if (!valid_id(gid)) {
        out.push_back("ERR ID");
        return out;
    }
    if (!pick_option(args[1], {"linear", "radial"}, gtype)) {
        out.push_back("ERR TYPE");
        return out;
    }
    if (!parse_int(args[2], angle) || !in_range(angle, 0, 360)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (!parse_int(args[3], opacity) || !in_range(opacity, 0, 100)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (store_has(store, gid)) {
        out.push_back("ERR EXISTS");
        return out;
    }
    if ((int)store.items.size() >= MAX_GRADIENTS) {
        out.push_back("ERR CAP");
        return out;
    }
    push_history(hist, snapshot_store(store));
    create_gradient(store, gid, gtype, angle, opacity);
    out.push_back("OK DEF " + gid);
    return out;
}

vector<string> handle_stop(Store &store, SnapshotList &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 3) {
        out.push_back("ERR ARG");
        return out;
    }
    string gid = args[0];
    int pos = 0;
    string hx;
    if (!valid_id(gid)) {
        out.push_back("ERR ID");
        return out;
    }
    Gradient *g = find_gradient(store, gid);
    if (g == nullptr) {
        out.push_back("ERR NOID");
        return out;
    }
    if (!parse_int(args[1], pos) || !in_range(pos, 0, 100)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (!norm_hex(args[2], hx)) {
        out.push_back("ERR HEX");
        return out;
    }
    if (stop_index(*g, pos) < 0 && stop_count(*g) >= MAX_STOPS) {
        out.push_back("ERR FULL");
        return out;
    }
    push_history(hist, snapshot_store(store));
    put_stop(*g, pos, hx);
    out.push_back("OK STOP " + gid + " " + to_string(pos) + " " + to_string(stop_count(*g)));
    return out;
}

vector<string> handle_set(Store &store, SnapshotList &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 3) {
        out.push_back("ERR ARG");
        return out;
    }
    string gid = args[0];
    string field;
    if (!valid_id(gid)) {
        out.push_back("ERR ID");
        return out;
    }
    Gradient *g = find_gradient(store, gid);
    if (g == nullptr) {
        out.push_back("ERR NOID");
        return out;
    }
    if (!pick_option(args[1], {"type", "angle", "opacity"}, field)) {
        out.push_back("ERR FIELD");
        return out;
    }
    if (field == "type") {
        string gtype;
        if (!pick_option(args[2], {"linear", "radial"}, gtype)) {
            out.push_back("ERR TYPE");
            return out;
        }
        push_history(hist, snapshot_store(store));
        g->gtype = gtype;
        out.push_back("OK SET " + gid + " type " + gtype);
        return out;
    }
    if (field == "angle") {
        int angle = 0;
        if (!parse_int(args[2], angle) || !in_range(angle, 0, 360)) {
            out.push_back("ERR RANGE");
            return out;
        }
        push_history(hist, snapshot_store(store));
        g->angle = angle;
        out.push_back("OK SET " + gid + " angle " + to_string(angle));
        return out;
    }
    int opacity = 0;
    if (!parse_int(args[2], opacity) || !in_range(opacity, 0, 100)) {
        out.push_back("ERR RANGE");
        return out;
    }
    push_history(hist, snapshot_store(store));
    g->opacity = opacity;
    out.push_back("OK SET " + gid + " opacity " + to_string(opacity));
    return out;
}

vector<string> handle_del(Store &store, SnapshotList &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARG");
        return out;
    }
    string gid = args[0];
    if (!valid_id(gid)) {
        out.push_back("ERR ID");
        return out;
    }
    if (!store_has(store, gid)) {
        out.push_back("ERR NOID");
        return out;
    }
    push_history(hist, snapshot_store(store));
    remove_gradient(store, gid);
    out.push_back("OK DEL " + gid);
    return out;
}
