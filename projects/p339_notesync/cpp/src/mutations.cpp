#include "app.hpp"

using namespace std;

vector<string> cmd_create(Store &st, History &hist, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 4) {
        out.push_back("ERR ARG");
        return out;
    }
    const string &nid = argv[0];
    const string &title = argv[1];
    const string &body = argv[2];
    const string &tag = argv[3];
    if (!valid_ident(nid, 16)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!valid_token(title, 24) || !valid_token(body, 64)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!valid_ident(tag, 16)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (find_note(st, nid) != NULL) {
        out.push_back("ERR EXISTS");
        return out;
    }
    if (st.live_count() >= MAX_NOTES) {
        out.push_back("ERR CAP");
        return out;
    }
    hist.push(st);
    int stamp = st.next_seq();
    st.put(Note(nid, title, body, tag, stamp));
    st.bump("create", 1);
    out.push_back("OK CREATE " + nid + " 1");
    return out;
}

vector<string> cmd_edit(Store &st, History &hist, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!valid_ident(argv[0], 16) || !valid_token(argv[1], 64)) {
        out.push_back("ERR ARG");
        return out;
    }
    Note *note = find_note(st, argv[0]);
    if (note == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    hist.push(st);
    note->body = argv[1];
    note->record(argv[1]);
    note->rev += 1;
    note->mod_seq = st.next_seq();
    st.bump("edit", 1);
    out.push_back("OK EDIT " + note->id + " " + to_string(note->rev));
    return out;
}

vector<string> cmd_tag(Store &st, History &hist, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!valid_ident(argv[0], 16) || !valid_ident(argv[1], 16)) {
        out.push_back("ERR ARG");
        return out;
    }
    Note *note = find_note(st, argv[0]);
    if (note == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    hist.push(st);
    note->tag = argv[1];
    note->rev += 1;
    note->mod_seq = st.next_seq();
    st.bump("tag", 1);
    out.push_back("OK TAG " + note->id + " " + to_string(note->rev));
    return out;
}

vector<string> cmd_del(Store &st, History &hist, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 1) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!valid_ident(argv[0], 16)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (st.get(argv[0]) == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    hist.push(st);
    st.remove(argv[0]);
    st.bump("del", 1);
    out.push_back("OK DEL " + argv[0]);
    return out;
}

vector<string> cmd_sync(Store &st, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 1) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!valid_ident(argv[0], 16)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (st.devices.find(argv[0]) == st.devices.end()) {
        if (static_cast<int>(st.devices.size()) >= MAX_DEVICES) {
            out.push_back("ERR CAP");
            return out;
        }
        st.devices[argv[0]] = 0;
    }
    int cursor = st.devices[argv[0]];
    vector<const Note *> pending = pending_for_device(st, cursor);
    int count = 0;
    for (size_t i = 0; i < pending.size(); i += 1) {
        const Note *note = pending[i];
        if (note->mod_seq <= cursor) {
            continue;
        }
        out.push_back("SYNC " + note->id + " " + to_string(note->rev));
        count += 1;
        cursor = note->mod_seq;
    }
    st.devices[argv[0]] = st.seq;
    st.bump("sync", 1);
    st.bump("synced", count);
    out.push_back("SYNC END " + to_string(count));
    return out;
}
