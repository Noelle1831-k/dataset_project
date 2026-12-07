#include "common.hpp"
namespace engine {
using namespace std;

const vector<string> GENRES = {"pop", "rock", "folk", "rap", "jazz"};
const vector<string> THEMES = {"love", "loss", "hope", "city", "nature", "time"};

vector<vector<string>> parseLyrics(const string& raw) {
    if (raw.empty() || raw.size() > 420) throw Error(Status::BadArg);
    vector<vector<string>> lines;
    size_t start = 0;
    while (true) {
        size_t slash = raw.find('/', start);
        string raw_line = raw.substr(start, slash == string::npos ? string::npos : slash - start);
        if (raw_line.empty() || lines.size() >= 20) throw Error(Status::BadArg);
        vector<string> words;
        size_t word_start = 0;
        while (true) {
            size_t plus = raw_line.find('+', word_start);
            string word = raw_line.substr(word_start, plus == string::npos ? string::npos : plus - word_start);
            if (word.size() > 16 || word.empty()) throw Error(Status::BadArg);
            transform(word.begin(), word.end(), word.begin(), [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
            for (char ch : word) {
                bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
                if (!letter && ch != '\'') throw Error(Status::BadArg);
            }
            words.push_back(word);
            if (plus == string::npos) break;
            word_start = plus + 1;
        }
        if (words.size() > 12) throw Error(Status::BadArg);
        lines.push_back(words);
        if (slash == string::npos) break;
        start = slash + 1;
    }
    return lines;
}

Song buildSong(const FieldMap& fields, const Song* base) {
    Song song;
    if (base == nullptr) {
        song.sid = textArg(fields, "id", true, 20);
        song.title = textArg(fields, "title");
        song.artist = textArg(fields, "artist");
        song.genre = allowedArg(fields, "genre", GENRES);
        song.bpm = intArg(fields, "bpm", 40, 220);
        song.theme = allowedArg(fields, "theme", THEMES);
        song.lines = parseLyrics(fields.has("lyrics") ? fields.values.at("lyrics") : "");
    } else {
        song = *base;
        if (fields.has("title")) song.title = textArg(fields, "title");
        if (fields.has("artist")) song.artist = textArg(fields, "artist");
        if (fields.has("genre")) song.genre = allowedArg(fields, "genre", GENRES);
        if (fields.has("bpm")) song.bpm = intArg(fields, "bpm", 40, 220);
        if (fields.has("theme")) song.theme = allowedArg(fields, "theme", THEMES);
        if (fields.has("lyrics")) song.lines = parseLyrics(fields.values.at("lyrics"));
    }
    return song;
}

Song cloneSong(const Song& song) {
    return song;
}

vector<string> songWords(const Song& song) {
    vector<string> result;
    for (const auto& line : song.lines) {
        for (const auto& word : line) result.push_back(word);
    }
    return result;
}

} // namespace engine
