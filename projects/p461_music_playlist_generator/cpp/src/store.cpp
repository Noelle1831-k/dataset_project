#include "app.hpp"

bool add_song(Store &store, const Song &song) {
    if ((int)store.songs.size() >= MAX_SONGS) {
        return false;
    }
    store.songs[song.id] = song;
    return true;
}

Song *get_song(Store &store, const std::string &sid) {
    std::map<std::string, Song>::iterator it = store.songs.find(sid);
    if (it == store.songs.end()) {
        return NULL;
    }
    return &it->second;
}

bool remove_song(Store &store, const std::string &sid, Song &out_song,
                 std::vector<std::pair<std::string, int> > &placements) {
    std::map<std::string, Song>::iterator it = store.songs.find(sid);
    if (it == store.songs.end()) {
        return false;
    }
    out_song = it->second;
    store.songs.erase(it);
    placements.clear();
    for (std::map<std::string, Playlist>::iterator pit = store.playlists.begin();
         pit != store.playlists.end(); ++pit) {
        std::vector<std::string> kept;
        std::vector<std::string> &tracks = pit->second.tracks;
        for (size_t idx = 0; idx < tracks.size(); idx += 1) {
            if (tracks[idx] == sid) {
                placements.push_back(std::make_pair(pit->first, (int)idx));
            } else {
                kept.push_back(tracks[idx]);
            }
        }
        tracks = kept;
    }
    return true;
}

void restore_song(Store &store, const Song &song,
                  const std::vector<std::pair<std::string, int> > &placements) {
    store.songs[song.id] = song;
    std::vector<std::pair<std::string, int> > ordered = placements;
    std::sort(ordered.begin(), ordered.end(),
              [](const std::pair<std::string, int> &left,
                 const std::pair<std::string, int> &right) {
                  return left.second < right.second;
              });
    for (size_t i = 0; i < ordered.size(); i += 1) {
        Playlist *playlist = get_playlist(store, ordered[i].first);
        if (playlist == NULL) {
            continue;
        }
        int idx = ordered[i].second;
        if (idx >= (int)playlist->tracks.size()) {
            playlist->tracks.push_back(song.id);
        } else {
            playlist->tracks.insert(playlist->tracks.begin() + idx, song.id);
        }
    }
}

bool add_playlist(Store &store, const Playlist &playlist) {
    if ((int)store.playlists.size() >= MAX_PLAYLISTS) {
        return false;
    }
    store.playlists[playlist.id] = playlist;
    return true;
}

Playlist *get_playlist(Store &store, const std::string &pid) {
    std::map<std::string, Playlist>::iterator it = store.playlists.find(pid);
    if (it == store.playlists.end()) {
        return NULL;
    }
    return &it->second;
}

bool remove_playlist(Store &store, const std::string &pid) {
    std::map<std::string, Playlist>::iterator it = store.playlists.find(pid);
    if (it == store.playlists.end()) {
        return false;
    }
    store.playlists.erase(it);
    return true;
}

void set_word_field(Song &song, const std::string &field, const std::string &value) {
    if (field == "title") {
        song.title = value;
    } else if (field == "genre") {
        song.genre = value;
    } else if (field == "mood") {
        song.mood = value;
    }
}

void set_num_field(Song &song, const std::string &field, int value) {
    if (field == "energy") {
        song.energy = value;
    } else if (field == "dur") {
        song.dur = value;
    } else if (field == "pop") {
        song.pop = value;
    }
}
