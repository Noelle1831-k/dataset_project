#include "common.hpp"

using namespace std;
using namespace engine;

string engine::toUpper(string text) {
    for (char &ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return text;
}

string engine::toLower(string text) {
    for (char &ch : text) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return text;
}

Command engine::parseLine(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    if (tokens.empty()) throw ParseError("SYNTAX");
    Command command;
    command.name = toUpper(tokens[0]);
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &item = tokens[index];
        size_t equal = item.find('=');
        if (equal == string::npos || item.find('=', equal + 1) != string::npos
            || equal == 0 || equal + 1 == item.size()) {
            throw ParseError("SYNTAX");
        }
        string key = toLower(item.substr(0, equal));
        string value = item.substr(equal + 1);
        if (command.pairs.count(key) != 0) throw ParseError("DUP_KEY");
        command.pairs[key] = value;
    }
    return command;
}

void engine::checkKeys(const Command &command, const vector<string> &allowed) {
    for (const auto &entry : command.pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw ParseError("BAD_KEY");
        }
    }
}

i64 engine::decodeInt(const Command &command, const string &key, i64 minimum,
                      i64 maximum, bool required, i64 fallback) {
    auto found = command.pairs.find(key);
    if (found == command.pairs.end()) {
        if (required) throw ParseError("MISSING_ARG");
        return fallback;
    }
    const string &text = found->second;
    size_t start = text[0] == '-' ? 1 : 0;
    if (start >= text.size()) throw ParseError("BAD_VALUE");
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) throw ParseError("BAD_VALUE");
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        int digit = text[index] - '0';
        if (value > (numeric_limits<i64>::max() - digit) / 10) throw ParseError("RANGE");
        value = value * 10 + digit;
    }
    if (start == 1) value = -value;
    if (value < minimum || value > maximum) throw ParseError("RANGE");
    return value;
}

string engine::decodeId(const Command &command, const string &key, bool required) {
    auto found = command.pairs.find(key);
    if (found == command.pairs.end()) {
        if (required) throw ParseError("MISSING_ARG");
        return "";
    }
    const string &value = found->second;
    if (value.empty() || value.size() > 12) throw ParseError("BAD_ID");
    for (char ch : value) {
        if (!(ch >= 'a' && ch <= 'z') && !(ch >= '0' && ch <= '9') && ch != '_') {
            throw ParseError("BAD_ID");
        }
    }
    return value;
}

Car engine::decodeCar(const Command &command, const string &key, bool required) {
    auto found = command.pairs.find(key);
    if (found == command.pairs.end()) {
        if (required) throw ParseError("MISSING_ARG");
        return Car::Viper;
    }
    Car car = Car::Viper;
    if (!carFromName(toUpper(found->second), car)) throw ParseError("BAD_CAR");
    return car;
}

RacerStatus engine::decodeStatus(const Command &command, const string &key, bool required) {
    auto found = command.pairs.find(key);
    if (found == command.pairs.end()) {
        if (required) throw ParseError("MISSING_ARG");
        return RacerStatus::Ready;
    }
    RacerStatus status = RacerStatus::Ready;
    if (!statusFromName(toUpper(found->second), status)) throw ParseError("BAD_STATUS");
    return status;
}

Weather engine::decodeWeather(const Command &command, const string &key, bool required) {
    auto found = command.pairs.find(key);
    if (found == command.pairs.end()) {
        if (required) throw ParseError("MISSING_ARG");
        return Weather::Dry;
    }
    Weather weather = Weather::Dry;
    if (!weatherFromName(toUpper(found->second), weather)) throw ParseError("BAD_WEATHER");
    return weather;
}

Metric engine::decodeMetric(const Command &command, const string &key, bool required) {
    auto found = command.pairs.find(key);
    if (found == command.pairs.end()) {
        if (required) throw ParseError("MISSING_ARG");
        return Metric::Net;
    }
    Metric metric = Metric::Net;
    if (!metricFromName(toUpper(found->second), metric)) throw ParseError("BAD_METRIC");
    return metric;
}
