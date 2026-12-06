#include "app.hpp"

using namespace std;

namespace mutations {

string create_song(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const string &song_id = args[0];
    if (!parser::valid_id(song_id)) {
        return "ERR ID";
    }
    string genre = parser::normalize_token(args[1]);
    if (genre.empty()) {
        return "ERR ARGS";
    }
    if (static_cast<int>(genre.size()) > MAX_GENRE) {
        return "ERR LIMIT";
    }
    if (store.find(song_id) != nullptr) {
        return "ERR EXISTS";
    }
    if (store.create(song_id, genre) == nullptr) {
        return "ERR LIMIT";
    }
    history.record("CREATE", song_id);
    return "OK CREATE " + song_id + " " + genre;
}

string add_line(Store &store, History &history, const vector<string> &args) {
    if (args.size() < 2) {
        return "ERR ARGS";
    }
    const string &song_id = args[0];
    if (!parser::valid_id(song_id)) {
        return "ERR ID";
    }
    Song *song = store.find(song_id);
    if (song == nullptr) {
        return "ERR NO_SONG";
    }
    vector<string> parts(args.begin() + 1, args.end());
    vector<string> words = parser::normalize_words(parts);
    if (words.empty()) {
        return "ERR TEXT";
    }
    string text = parser::join_words(words);
    if (text.size() > static_cast<size_t>(MAX_TEXT) ||
        static_cast<int>(song->lines.size()) >= MAX_LINES) {
        return "ERR LIMIT";
    }
    int number = store.add_line(*song, text);
    history.record("ADD", song_id);
    return "OK ADD " + song_id + " " + to_string(number) + " " +
           to_string(static_cast<int>(words.size()));
}

string update_line(Store &store, History &history, const vector<string> &args) {
    if (args.size() < 3) {
        return "ERR ARGS";
    }
    const string &song_id = args[0];
    if (!parser::valid_id(song_id)) {
        return "ERR ID";
    }
    Song *song = store.find(song_id);
    if (song == nullptr) {
        return "ERR NO_SONG";
    }
    int number = 0;
    if (!parser::positive_int(args[1], number) ||
        number > static_cast<int>(song->lines.size())) {
        return "ERR LINE";
    }
    vector<string> parts(args.begin() + 2, args.end());
    vector<string> words = parser::normalize_words(parts);
    if (words.empty()) {
        return "ERR TEXT";
    }
    string text = parser::join_words(words);
    if (text.size() > static_cast<size_t>(MAX_TEXT)) {
        return "ERR LIMIT";
    }
    int index = number - 1;
    string old_text = song->lines[static_cast<size_t>(index)];
    store.set_line(*song, index, text);
    history.record("SET", song_id, index, old_text);
    return "OK SET " + song_id + " " + to_string(number) + " " +
           to_string(static_cast<int>(words.size()));
}

string remove_line(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const string &song_id = args[0];
    if (!parser::valid_id(song_id)) {
        return "ERR ID";
    }
    Song *song = store.find(song_id);
    if (song == nullptr) {
        return "ERR NO_SONG";
    }
    int number = 0;
    if (!parser::positive_int(args[1], number) ||
        number > static_cast<int>(song->lines.size())) {
        return "ERR LINE";
    }
    int index = number - 1;
    string old_text = store.delete_line(*song, index);
    history.record("DEL", song_id, index, old_text);
    return "OK DEL " + song_id + " " + to_string(number) + " " +
           to_string(static_cast<int>(song->lines.size()));
}

}
