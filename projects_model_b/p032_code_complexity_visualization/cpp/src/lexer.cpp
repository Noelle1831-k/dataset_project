#include "common.hpp"

using namespace std;
using namespace engine;

ParsedLine engine::lex_parse_line(const std::string& line) {
    istringstream stream(line);
    string token;
    ParsedLine result;
    if (!(stream >> token)) throw CliError(Status::BadArg);
    result.command = token;
    for (char& ch : result.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    while (stream >> token) {
        size_t marker = token.find('=');
        if (marker == string::npos) throw CliError(Status::Syntax);
        if (marker == 0 || marker + 1 >= token.size()) throw CliError(Status::BadArg);
        string key = token.substr(0, marker);
        string value = token.substr(marker + 1);
        for (char& ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (key.empty() || value.empty() || result.pairs.count(key) != 0) {
            throw CliError(Status::BadArg);
        }
        result.pairs.emplace(key, value);
    }
    return result;
}

i64 engine::lex_parse_uint(const std::string& value, i64 low, i64 high) {
    if (value.empty()) throw CliError(Status::BadArg);
    i64 parsed = 0;
    for (char raw : value) {
        unsigned char ch = static_cast<unsigned char>(raw);
        if (!isdigit(ch)) throw CliError(Status::BadArg);
        parsed = parsed * 10 + static_cast<i64>(ch - '0');
        if (parsed > high) throw CliError(Status::BadArg);
    }
    if (parsed < low) throw CliError(Status::BadArg);
    return parsed;
}

std::string engine::lex_parse_choice(const std::string& value,
                                     std::initializer_list<const char*> choices) {
    string token = value;
    for (char& ch : token) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    for (const char* choice : choices) {
        if (token == string(choice)) return token;
    }
    throw CliError(Status::BadArg);
}

void engine::lex_ensure_keys(const std::unordered_map<std::string, std::string>& pairs,
                             std::initializer_list<const char*> allowed,
                             std::initializer_list<const char*> required) {
    for (const auto& entry : pairs) {
        bool known = false;
        for (const char* key : allowed) {
            if (entry.first == string(key)) known = true;
        }
        if (!known) throw CliError(Status::BadArg);
    }
    for (const char* key : required) {
        if (pairs.count(string(key)) == 0) throw CliError(Status::BadArg);
    }
}

MetricUpdate engine::lex_parse_metrics(
    const std::unordered_map<std::string, std::string>& pairs, bool need_any) {
    MetricUpdate result;
    auto pull = [&](const char* key, bool& present, i64& slot, i64 low, i64 high) {
        if (pairs.count(string(key)) != 0) {
            present = true;
            slot = lex_parse_uint(pairs.at(string(key)), low, high);
        }
    };
    pull("loc", result.has_loc, result.loc, 1, 100000);
    pull("cyclo", result.has_cyclo, result.cyclo, 1, 10000);
    pull("depth", result.has_depth, result.depth, 0, 1000);
    pull("dup", result.has_dup, result.dup, 0, 1000);
    if (need_any && !result.has_loc && !result.has_cyclo &&
        !result.has_depth && !result.has_dup) {
        throw CliError(Status::BadArg);
    }
    if (result.has_loc && result.has_dup && result.dup > result.loc) {
        throw CliError(Status::BadArg);
    }
    return result;
}
