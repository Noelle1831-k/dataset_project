#include "common.hpp"
using namespace std;
namespace engine {
const vector<string>& media() {
    static const vector<string> values = {"book", "music", "art", "film"};
    return values;
}

bool medium_ok(const string& value) {
    const auto& values = media();
    return find(values.begin(), values.end(), value) != values.end();
}

bool parse_entity(const vector<string>& args, Item& out) {
    if (args.size() != 6) {
        return false;
    }
    i64 year = 0;
    i64 score = 0;
    if (!parse_bound(args[4], 1000, 2100, year) ||
        !parse_bound(args[5], 0, 100, score)) {
        return false;
    }
    if (!medium_ok(args[2]) || args[1].empty() || args[3].empty()) {
        return false;
    }
    out.id = args[0];
    out.title = args[1];
    out.medium = args[2];
    out.culture = args[3];
    out.year = year;
    out.score = score;
    return true;
}

string Item::line() const {
    ostringstream stream;
    stream << "ITEM " << id << '|' << title << '|' << medium << '|'
           << culture << '|' << year << '|' << score;
    return stream.str();
}
}
