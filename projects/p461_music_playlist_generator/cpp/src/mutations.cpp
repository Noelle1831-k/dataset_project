#include "app.hpp"

std::string cmd_add(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 8) {
        return "ERR ARGS";
    }
    const std::string &sid = args[1];
    if (!valid_id(sid)) {
        return "ERR ID";
    }
    if (!valid_word(args[2]) || !valid_word(args[3]) || !valid_word(args[4])) {
        return "ERR ARGS";
    }
    int energy = 0;
    int dur = 0;
    int pop = 0;
    if (!int_in(args[5], 0, 100, energy) || !int_in(args[6], 1, 3600, dur) ||
        !int_in(args[7], 0, 100, pop)) {
        return "ERR VALUE";
    }
    if (get_song(store, sid) != NULL) {
        return "ERR DUP";
    }
    Song song;
    song.id = sid;
    song.title = args[2];
    song.genre = args[3];
    song.mood = args[4];
    song.energy = energy;
    song.dur = dur;
    song.pop = pop;
    if (!add_song(store, song)) {
        return "ERR FULL";
    }
    HistoryEntry entry;
    entry.op = "ADD";
    entry.id = sid;
    hist_record(store, entry);
    return "OK ADD " + sid;
}

std::string cmd_upd(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    const std::string &sid = args[1];
    const std::string &field = args[2];
    const std::string &raw = args[3];
    if (!valid_id(sid)) {
        return "ERR ID";
    }
    Song *song = get_song(store, sid);
    if (song == NULL) {
        return "ERR NOTFOUND";
    }
    bool numeric = false;
    int number = 0;
    std::string word;
    if (field == "title" || field == "genre" || field == "mood") {
        if (!valid_word(raw)) {
            return "ERR VALUE";
        }
        word = raw;
    } else if (field == "energy") {
        if (!int_in(raw, 0, 100, number)) {
            return "ERR VALUE";
        }
        numeric = true;
    } else if (field == "dur") {
        if (!int_in(raw, 1, 3600, number)) {
            return "ERR VALUE";
        }
        numeric = true;
    } else if (field == "pop") {
        if (!int_in(raw, 0, 100, number)) {
            return "ERR VALUE";
        }
        numeric = true;
    } else {
        return "ERR FIELD";
    }
    HistoryEntry entry;
    entry.op = "UPD";
    entry.id = sid;
    entry.field = field;
    entry.numeric = numeric;
    if (numeric) {
        if (field == "energy") {
            entry.old_num = song->energy;
        } else if (field == "dur") {
            entry.old_num = song->dur;
        } else {
            entry.old_num = song->pop;
        }
        set_num_field(*song, field, number);
    } else {
        if (field == "title") {
            entry.old_word = song->title;
        } else if (field == "genre") {
            entry.old_word = song->genre;
        } else {
            entry.old_word = song->mood;
        }
        set_word_field(*song, field, word);
    }
    hist_record(store, entry);
    return "OK UPD " + sid + " " + field;
}

std::string cmd_del(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const std::string &sid = args[1];
    if (!valid_id(sid)) {
        return "ERR ID";
    }
    Song removed;
    std::vector<std::pair<std::string, int> > placements;
    if (!remove_song(store, sid, removed, placements)) {
        return "ERR NOTFOUND";
    }
    HistoryEntry entry;
    entry.op = "DEL";
    entry.id = sid;
    entry.song = removed;
    entry.placements = placements;
    hist_record(store, entry);
    return "OK DEL " + sid;
}

std::string cmd_gen(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR ARGS";
    }
    const std::string &pid = args[1];
    const std::string &name = args[2];
    if (!valid_id(pid)) {
        return "ERR ID";
    }
    if (!valid_word(name)) {
        return "ERR ARGS";
    }
    const std::string &mood = args[3];
    const std::string &genre = args[4];
    if (mood != "any" && !valid_word(mood)) {
        return "ERR ARGS";
    }
    if (genre != "any" && !valid_word(genre)) {
        return "ERR ARGS";
    }
    int count = 0;
    if (!int_in(args[5], 1, 50, count)) {
        return "ERR VALUE";
    }
    if (get_playlist(store, pid) != NULL) {
        return "ERR DUP";
    }
    if ((int)store.playlists.size() >= MAX_PLAYLISTS) {
        return "ERR FULL";
    }
    std::vector<Song> all;
    for (std::map<std::string, Song>::iterator it = store.songs.begin();
         it != store.songs.end(); ++it) {
        all.push_back(it->second);
    }
    std::vector<Song> pool = rank_songs(all, mood, genre);
    if (pool.empty()) {
        return "ERR EMPTY";
    }
    Playlist playlist;
    playlist.id = pid;
    playlist.name = name;
    playlist.mood = mood;
    playlist.genre = genre;
    for (size_t i = 0; i < pool.size() && (int)i < count; i += 1) {
        playlist.tracks.push_back(pool[i].id);
    }
    if (!add_playlist(store, playlist)) {
        return "ERR FULL";
    }
    HistoryEntry entry;
    entry.op = "GEN";
    entry.pid = pid;
    hist_record(store, entry);
    return "OK GEN " + pid + " " + std::to_string(playlist.tracks.size());
}
