#include "common.hpp"

namespace engine::lex {
using namespace std;

static bool fieldName(const string& name) {
    if (name.empty()) return false;
    if (!islower(static_cast<unsigned char>(name[0])) && name[0] != '_') return false;
    for (char ch : name) {
        if (!islower(static_cast<unsigned char>(ch)) && ch != '_' &&
            !isdigit(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

Line tokenizeLine(const string& raw) {
    Line line;
    size_t begin = 0;
    while (begin < raw.size() && isspace(static_cast<unsigned char>(raw[begin]))) ++begin;
    size_t end = raw.size();
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) --end;
    if (begin == end) return line;
    istringstream stream(raw.substr(begin, end - begin));
    stream >> line.command;
    string part;
    while (stream >> part) {
        size_t equals = part.find('=');
        if (equals == string::npos || equals == 0 || part.find('=', equals + 1) != string::npos)
            throw CliError{Status::Syntax, ""};
        string name = part.substr(0, equals);
        string value = part.substr(equals + 1);
        if (!fieldName(name) || value.empty() || line.fields.count(name))
            throw CliError{Status::Syntax, ""};
        line.fields[name] = value;
    }
    line.present = true;
    return line;
}

void requireFields(const Line& line, const vector<string>& required,
                   const vector<string>& optional) {
    for (const auto& item : line.fields) {
        bool allowed = false;
        for (const string& key : required) allowed = allowed || key == item.first;
        for (const string& key : optional) allowed = allowed || key == item.first;
        if (!allowed) throw CliError{Status::BadArg, ""};
    }
    for (const string& key : required) {
        if (!line.fields.count(key)) throw CliError{Status::BadArg, ""};
    }
}

bool hasField(const Line& line, const string& name) {
    return line.fields.count(name) != 0;
}

const string& field(const Line& line, const string& name) {
    return line.fields.at(name);
}

i64 decodeInt(const string& text, i64 low, i64 high) {
    if (text.empty()) throw CliError{Status::BadArg, ""};
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') throw CliError{Status::BadArg, ""};
        value = value * 10 + (ch - '0');
        if (value > high) throw CliError{Status::BadArg, ""};
    }
    if (value < low || value > high) throw CliError{Status::BadArg, ""};
    return value;
}

string decodeId(const string& text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_ID)
        throw CliError{Status::BadArg, ""};
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-')
            throw CliError{Status::BadArg, ""};
    }
    return text;
}

string decodeMode(const string& text) {
    string mode = text;
    for (char& ch : mode) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (mode != "major" && mode != "minor") throw CliError{Status::BadArg, ""};
    return mode;
}

static int pitchParts(const string& text, bool allowOctave) {
    static const map<char, int> letters = {
        {'C', 0}, {'D', 2}, {'E', 4}, {'F', 5}, {'G', 7}, {'A', 9}, {'B', 11}
    };
    if (text.empty() || letters.count(text[0]) == 0) throw CliError{Status::BadArg, ""};
    size_t pos = 1;
    char accidental = '\0';
    if (pos < text.size() && (text[pos] == '#' || text[pos] == 'b')) {
        accidental = text[pos];
        ++pos;
    }
    if (allowOctave && pos < text.size()) {
        if (pos != text.size() - 1 || text[pos] < '0' || text[pos] > '8')
            throw CliError{Status::BadArg, ""};
        ++pos;
    }
    if (pos != text.size()) throw CliError{Status::BadArg, ""};
    int pc = letters.at(text[0]) + (accidental == '#' ? 1 : accidental == 'b' ? -1 : 0);
    return (pc + 12) % 12;
}

int decodeTonic(const string& text) {
    return pitchParts(text, false);
}

vector<int> decodeNotes(const string& text) {
    vector<int> notes;
    size_t begin = 0;
    while (begin <= text.size()) {
        size_t comma = text.find(',', begin);
        if (comma == string::npos) comma = text.size();
        string piece = text.substr(begin, comma - begin);
        if (piece.empty() || static_cast<int>(notes.size()) >= MAX_NOTES)
            throw CliError{Status::BadArg, ""};
        notes.push_back(pitchParts(piece, true));
        if (comma == text.size()) break;
        begin = comma + 1;
    }
    if (notes.empty()) throw CliError{Status::BadArg, ""};
    return notes;
}
}
