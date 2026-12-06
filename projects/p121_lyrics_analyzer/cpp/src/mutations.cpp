#include "app.hpp"

static int countLines(const std::vector<std::vector<std::string>> &lines) {
    int total = 0;
    for (size_t i = 0; i < lines.size(); ++i) {
        total += static_cast<int>(lines[i].size());
    }
    return total;
}

Rows doLoad(Store &store, History &history, const Rows &args) {
    if (args.size() != 3) {
        return Rows{"ERR ARGS"};
    }
    const std::string &sid = args[0];
    const std::string &title = args[1];
    const std::string &lyrics = args[2];
    if (!validId(sid)) {
        return Rows{"ERR ID"};
    }
    if (store.has(sid)) {
        return Rows{"ERR DUP"};
    }
    if (title.size() > static_cast<size_t>(MAX_TITLE)) {
        return Rows{"ERR ARGS"};
    }
    std::vector<std::vector<std::string>> lines = parseLyrics(lyrics);
    if (lines.empty()) {
        return Rows{"ERR EMPTY"};
    }
    int total = countLines(lines);
    if (total > MAX_WORDS) {
        return Rows{"ERR RANGE"};
    }
    if (store.size() >= MAX_SONGS) {
        return Rows{"ERR RANGE"};
    }
    history.push(store);
    Song song;
    song.sid = sid;
    song.title = title;
    song.lines = lines;
    if (!store.put(song)) {
        history.drop();
        return Rows{"ERR RANGE"};
    }
    return Rows{"OK LOAD " + sid + " " + std::to_string(total)};
}

Rows doAppend(Store &store, History &history, const Rows &args) {
    if (args.size() != 2) {
        return Rows{"ERR ARGS"};
    }
    const std::string &sid = args[0];
    const std::string &lyrics = args[1];
    if (!validId(sid)) {
        return Rows{"ERR ID"};
    }
    Song *song = store.get(sid);
    if (song == nullptr) {
        return Rows{"ERR NOTFOUND"};
    }
    std::vector<std::vector<std::string>> lines = parseLyrics(lyrics);
    if (lines.empty()) {
        return Rows{"ERR EMPTY"};
    }
    if (song->words() + countLines(lines) > MAX_WORDS) {
        return Rows{"ERR RANGE"};
    }
    history.push(store);
    for (size_t i = 0; i < lines.size(); ++i) {
        song->lines.push_back(lines[i]);
    }
    return Rows{"OK APPEND " + sid + " " + std::to_string(song->words())};
}

Rows doUpdate(Store &store, History &history, const Rows &args) {
    if (args.size() != 3) {
        return Rows{"ERR ARGS"};
    }
    const std::string &sid = args[0];
    const std::string &title = args[1];
    const std::string &lyrics = args[2];
    if (!validId(sid)) {
        return Rows{"ERR ID"};
    }
    if (title.size() > static_cast<size_t>(MAX_TITLE)) {
        return Rows{"ERR ARGS"};
    }
    Song *song = store.get(sid);
    if (song == nullptr) {
        return Rows{"ERR NOTFOUND"};
    }
    std::vector<std::vector<std::string>> lines = parseLyrics(lyrics);
    if (lines.empty()) {
        return Rows{"ERR EMPTY"};
    }
    int total = countLines(lines);
    if (total > MAX_WORDS) {
        return Rows{"ERR RANGE"};
    }
    history.push(store);
    song->title = title;
    song->lines = lines;
    return Rows{"OK UPDATE " + sid + " " + std::to_string(total)};
}

Rows doDelete(Store &store, History &history, const Rows &args) {
    if (args.size() != 1) {
        return Rows{"ERR ARGS"};
    }
    const std::string &sid = args[0];
    if (!validId(sid)) {
        return Rows{"ERR ID"};
    }
    if (!store.has(sid)) {
        return Rows{"ERR NOTFOUND"};
    }
    history.push(store);
    store.remove(sid);
    return Rows{"OK DEL " + sid};
}
