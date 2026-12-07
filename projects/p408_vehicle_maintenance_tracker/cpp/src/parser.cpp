#include "app.hpp"

Parsed::Parsed()
    : is_error(false), is_quit(false), cmd(), err(), vid(), stype(), a(0), b(0) {
}

bool split_line(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t' ||
                                     line[pos] == '\r' || line[pos] == '\n')) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < line.size() && line[pos] != ' ' && line[pos] != '\t' &&
               line[pos] != '\r' && line[pos] != '\n') {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens.size() > 0;
}

bool valid_id(const std::string &text) {
    if (text.size() == 0 || text.size() > 20) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parse_integer(const std::string &text, long long &value) {
    if (text.size() == 0) {
        return false;
    }
    std::size_t pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (pos == text.size()) {
        return false;
    }
    long long acc = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (acc > 3000000000LL) {
            acc = 3000000000LL;
        } else {
            acc = acc * 10 + static_cast<long long>(ch - '0');
        }
        pos += 1;
    }
    value = sign * acc;
    return true;
}

bool integer_range(const std::string &text, long long low, long long high,
                   long long &value, std::string &err) {
    long long parsed = 0;
    if (!parse_integer(text, parsed)) {
        err = "INT";
        return false;
    }
    if (parsed < low || parsed > high) {
        err = "RANGE";
        return false;
    }
    value = parsed;
    return true;
}

Parsed parse_command(const std::vector<std::string> &tokens) {
    Parsed result;
    if (tokens.size() == 0) {
        return result;
    }
    const std::string &cmd = tokens[0];
    if (cmd == "QUIT") {
        if (tokens.size() != 1) {
            result.is_error = true;
            result.err = "ARGS";
        } else {
            result.is_quit = true;
        }
        return result;
    }
    result.cmd = cmd;
    if (cmd == "ADD") {
        if (tokens.size() != 4) {
            result.is_error = true;
            result.err = "ARGS";
            return result;
        }
        if (!valid_id(tokens[1])) {
            result.is_error = true;
            result.err = "ID";
            return result;
        }
        if (!integer_range(tokens[2], 1, 1000000, result.a, result.err)) {
            result.is_error = true;
            return result;
        }
        if (!integer_range(tokens[3], 0, MILE_CAP, result.b, result.err)) {
            result.is_error = true;
            return result;
        }
        result.vid = tokens[1];
    } else if (cmd == "SERVICE") {
        if (tokens.size() != 5) {
            result.is_error = true;
            result.err = "ARGS";
            return result;
        }
        if (!valid_id(tokens[1])) {
            result.is_error = true;
            result.err = "ID";
            return result;
        }
        if (!integer_range(tokens[2], 0, MILE_CAP, result.a, result.err)) {
            result.is_error = true;
            return result;
        }
        if (!integer_range(tokens[3], 0, 1000000000, result.b, result.err)) {
            result.is_error = true;
            return result;
        }
        if (tokens[4] != "OIL" && tokens[4] != "TIRE" &&
            tokens[4] != "BRAKE" && tokens[4] != "INSPECT") {
            result.is_error = true;
            result.err = "TYPE";
            return result;
        }
        result.vid = tokens[1];
        result.stype = tokens[4];
    } else if (cmd == "DRIVE") {
        if (tokens.size() != 3) {
            result.is_error = true;
            result.err = "ARGS";
            return result;
        }
        if (!valid_id(tokens[1])) {
            result.is_error = true;
            result.err = "ID";
            return result;
        }
        if (!integer_range(tokens[2], 1, 1000000000, result.a, result.err)) {
            result.is_error = true;
            return result;
        }
        result.vid = tokens[1];
    } else if (cmd == "DUE") {
        if (tokens.size() != 2) {
            result.is_error = true;
            result.err = "ARGS";
            return result;
        }
        if (!integer_range(tokens[1], 0, MILE_CAP, result.a, result.err)) {
            result.is_error = true;
            return result;
        }
    } else if (cmd == "HIST") {
        if (tokens.size() != 2) {
            result.is_error = true;
            result.err = "ARGS";
            return result;
        }
        if (!valid_id(tokens[1])) {
            result.is_error = true;
            result.err = "ID";
            return result;
        }
        result.vid = tokens[1];
    } else if (cmd == "RANK") {
        if (tokens.size() != 2) {
            result.is_error = true;
            result.err = "ARGS";
            return result;
        }
        if (!integer_range(tokens[1], 1, 1000, result.a, result.err)) {
            result.is_error = true;
            return result;
        }
    } else if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            result.is_error = true;
            result.err = "ARGS";
            return result;
        }
    } else {
        result.is_error = true;
        result.err = "CMD";
    }
    return result;
}
