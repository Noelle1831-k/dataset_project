#include "app.hpp"

using namespace std;

namespace query {

bool matches(const string &text, const string *keyword) {
    if (keyword == nullptr) {
        return true;
    }
    return text.find(*keyword) != string::npos;
}

vector<string> show(Store &store, const vector<string> &args) {
    if (args.empty() || args.size() > 2) {
        return vector<string>{"ERR ARGS"};
    }
    const string &song_id = args[0];
    if (!parser::valid_id(song_id)) {
        return vector<string>{"ERR ID"};
    }
    Song *song = store.find(song_id);
    if (song == nullptr) {
        return vector<string>{"ERR NO_SONG"};
    }
    string keyword;
    const string *filter = nullptr;
    if (args.size() == 2) {
        keyword = parser::normalize_token(args[1]);
        if (keyword.empty()) {
            return vector<string>{"ERR TEXT"};
        }
        filter = &keyword;
    }
    vector<string> output;
    output.push_back("SONG " + song->song_id + " " + song->genre + " " +
                     to_string(static_cast<int>(song->lines.size())));
    int shown = 0;
    size_t index = 0;
    while (index < song->lines.size()) {
        const string &text = song->lines[index];
        if (matches(text, filter)) {
            output.push_back("LINE " + to_string(static_cast<int>(index + 1)) + " " + text);
            shown += 1;
        }
        index += 1;
    }
    output.push_back("END " + to_string(shown) + " " +
                     to_string(static_cast<int>(song->lines.size())));
    return output;
}

}
