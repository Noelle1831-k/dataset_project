#include "app.hpp"

std::string song_line(const Song &song) {
    return "SONG " + song.id + " " + song.title + " " + song.genre + " " +
           song.mood + " " + std::to_string(song.energy) + " " +
           std::to_string(song.dur) + " " + std::to_string(song.pop) + " " +
           std::to_string(song_score(song));
}

std::string cmd_list(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR ARGS";
    }
    const std::string &genre = args[1];
    const std::string &mood = args[2];
    if (genre != "any" && !valid_word(genre)) {
        return "ERR ARGS";
    }
    if (mood != "any" && !valid_word(mood)) {
        return "ERR ARGS";
    }
    int low = 0;
    int high = 0;
    if (!int_in(args[3], 0, 100, low) || !int_in(args[4], 0, 100, high)) {
        return "ERR VALUE";
    }
    if (low > high) {
        return "ERR RANGE";
    }
    std::vector<Song> found;
    for (std::map<std::string, Song>::iterator it = store.songs.begin();
         it != store.songs.end(); ++it) {
        Song &song = it->second;
        if (genre != "any" && song.genre != genre) {
            continue;
        }
        if (mood != "any" && song.mood != mood) {
            continue;
        }
        if (song.energy < low || song.energy > high) {
            continue;
        }
        found.push_back(song);
    }
    std::sort(found.begin(), found.end(), [](const Song &left, const Song &right) {
        return left.id < right.id;
    });
    std::string out = "LIST " + std::to_string(found.size());
    for (size_t i = 0; i < found.size(); i += 1) {
        out += "\n" + song_line(found[i]);
    }
    out += "\nEND";
    return out;
}

std::string cmd_show(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    Playlist *playlist = get_playlist(store, args[1]);
    if (playlist == NULL) {
        return "ERR NOTFOUND";
    }
    std::string out = "PLAYLIST " + playlist->id + " " + playlist->name + " " +
                      std::to_string(playlist->tracks.size());
    int rank = 1;
    for (size_t i = 0; i < playlist->tracks.size(); i += 1) {
        Song *song = get_song(store, playlist->tracks[i]);
        if (song == NULL) {
            continue;
        }
        out += "\nTRACK " + std::to_string(rank) + " " + song->id + " " +
               song->title + " " + song->genre + " " + song->mood + " " +
               std::to_string(song->energy) + " " + std::to_string(song->dur) +
               " " + std::to_string(song->pop) + " " +
               std::to_string(song_score(*song));
        rank += 1;
    }
    out += "\nEND";
    return out;
}
