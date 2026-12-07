#include "app.hpp"

namespace app {

bool parse_metrics(const std::vector<std::string> &values, std::size_t start, int metrics[5]) {
    if (values.size() != start + 5) {
        return false;
    }
    const int lows[5] = {1, 0, 0, 0, 0};
    const int highs[5] = {100000, 16, 50, 100, 99};
    for (std::size_t index = 0; index < 5; index += 1) {
        if (!parse_int(values[start + index], lows[index], highs[index], metrics[index])) {
            return false;
        }
    }
    return true;
}

std::string add_file(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 7) {
        return "ERR PARSE";
    }
    const std::string file_id = args[0];
    if (!valid_id(file_id)) {
        return "ERR ARG";
    }
    const std::string lang = parse_lang(args[1]);
    int metrics[5] = {0, 0, 0, 0, 0};
    if (lang.empty() || !parse_metrics(args, 2, metrics)) {
        return "ERR ARG";
    }
    if (store.contains(file_id)) {
        return "ERR DUP";
    }
    CodeFile record(file_id, lang, metrics[0], metrics[1], metrics[2], metrics[3], metrics[4]);
    if (!store.add(record)) {
        return "ERR CAP";
    }
    history.record("add", file_id, nullptr);
    return "OK ADD " + file_id;
}

std::string update_file(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR PARSE";
    }
    const std::string file_id = args[0];
    if (!valid_id(file_id)) {
        return "ERR ARG";
    }
    CodeFile *record = store.get(file_id);
    if (record == nullptr) {
        return "ERR NOTFOUND";
    }
    int metrics[5] = {0, 0, 0, 0, 0};
    if (!parse_metrics(args, 1, metrics)) {
        return "ERR ARG";
    }
    CodeFile before = record->copy();
    CodeState state = record->snapshot();
    state.loc = metrics[0];
    state.indent = metrics[1];
    state.depth = metrics[2];
    state.docs = metrics[3];
    state.unused = metrics[4];
    record->restore(state);
    history.record("update", file_id, &before);
    return "OK UPDATE " + file_id;
}

std::string delete_file(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR PARSE";
    }
    const std::string file_id = args[0];
    if (!valid_id(file_id)) {
        return "ERR ARG";
    }
    CodeFile *record = store.get(file_id);
    if (record == nullptr) {
        return "ERR NOTFOUND";
    }
    CodeFile before = record->copy();
    store.remove(file_id);
    history.record("del", file_id, &before);
    return "OK DEL " + file_id;
}

}  // namespace app
