#include "common.hpp"
#include <sstream>
#include <stdexcept>
using namespace std;
using namespace engine;

const char* engine::statusName(Status code) {
    switch (code) {
    case Status::Ok: return "OK";
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Exists: return "EXISTS";
    case Status::Range: return "RANGE";
    case Status::Mode: return "MODE";
    case Status::State: return "STATE";
    case Status::Syntax: return "SYNTAX";
    case Status::Unknown: return "UNKNOWN";
    default: return "INTERNAL";
    }
}

int engine::arity(Cmd kind) {
    if (kind == Cmd::Create) return 4;
    if (kind == Cmd::Brush) return 6;
    if (kind == Cmd::Noise) return 4;
    if (kind == Cmd::Blend) return 4;
    if (kind == Cmd::Rollback) return 2;
    if (kind == Cmd::Report) return 1;
    if (kind == Cmd::Leaderboard) return 2;
    return 0;
}

Command engine::tokenize(const string& line) {
    istringstream stream(line);
    vector<string> parts;
    string item;
    while (stream >> item) parts.push_back(item);
    if (parts.empty()) throw ProtocolError{Status::Syntax};
    string name = parts[0];
    transform(name.begin(), name.end(), name.begin(), [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    Cmd kind;
    if (name == "CREATE") kind = Cmd::Create;
    else if (name == "BRUSH") kind = Cmd::Brush;
    else if (name == "NOISE") kind = Cmd::Noise;
    else if (name == "BLEND") kind = Cmd::Blend;
    else if (name == "ROLLBACK") kind = Cmd::Rollback;
    else if (name == "REPORT") kind = Cmd::Report;
    else if (name == "LEADERBOARD") kind = Cmd::Leaderboard;
    else if (name == "EXIT") kind = Cmd::Exit;
    else if (name == "QUIT") kind = Cmd::Quit;
    else throw ProtocolError{Status::Unknown};
    vector<string> args(parts.begin() + 1, parts.end());
    if (kind != Cmd::Exit && kind != Cmd::Quit && static_cast<int>(args.size()) != arity(kind)) {
        throw ProtocolError{Status::Syntax};
    }
    return Command{kind, args};
}

string engine::decodeId(const string& text) {
    bool valid = !text.empty() && text.size() <= 8;
    for (unsigned char ch : text) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) valid = false;
    }
    if (!valid) throw ProtocolError{Status::BadArg};
    return text;
}

i64 engine::toInt(const string& text, i64 low, i64 high) {
    size_t used = 0;
    long long value = 0;
    try {
        value = stoll(text, &used);
    } catch (const exception&) {
        throw ProtocolError{Status::BadArg};
    }
    if (used != text.size() || value < low || value > high) throw ProtocolError{Status::BadArg};
    return value;
}
