#include "app.hpp"

using namespace std;

string add_file(FileStore &store, History &history, const vector<string> &args) {
    FileItem record;
    if (!parse_record(args, record)) {
        return "ERR ARG";
    }
    if (!store.insert(record)) {
        return "ERR CONFLICT";
    }
    history.record("ADD", record);
    return "OK ADD " + to_string(record.id);
}

string update_file(FileStore &store, History &history, const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR SYNTAX";
    }
    FileItem record;
    if (!parse_record(args, record)) {
        return "ERR ARG";
    }
    FileItem *old = store.find(record.id);
    if (old == nullptr) {
        return "ERR NOTFOUND";
    }
    history.record("UPDATE", *old);
    store.replace(record);
    return "OK UPDATE " + to_string(record.id);
}

string delete_file(FileStore &store, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    int id = 0;
    if (!parse_id(args[0], id)) {
        return "ERR ARG";
    }
    FileItem removed;
    if (!store.remove(id, removed)) {
        return "ERR NOTFOUND";
    }
    history.record("DELETE", removed);
    return "OK DELETE " + to_string(id);
}
