#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lexSplit(const string &line) {
    vector<string> parts;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (start < index) {
            parts.push_back(line.substr(start, index - start));
        }
    }
    return parts;
}

Status engine::lexTokenize(const string &line, Fields &fields) {
    fields.clear();
    vector<string> parts = lexSplit(line);
    if (parts.size() > MAX_TOKENS) {
        return Status::BadArg;
    }
    for (const string &part : parts) {
        size_t marker = part.find('=');
        if (marker == string::npos || marker != part.rfind('=')) {
            return Status::Syntax;
        }
        string key = part.substr(0, marker);
        string value = part.substr(marker + 1);
        if (key.empty() || value.empty() || fields.count(key) != 0) {
            return Status::Syntax;
        }
        fields[key] = value;
    }
    return Status::Ok;
}

Status engine::lexParseInt(const string &value, i64 low, i64 high, i64 &out) {
    if (value.empty()) {
        return Status::BadArg;
    }
    for (char character : value) {
        if (character < '0' || character > '9') {
            return Status::BadArg;
        }
    }
    try {
        i64 number = stoll(value);
        if (number < low || number > high) {
            return Status::BadArg;
        }
        out = number;
        return Status::Ok;
    } catch (const exception &) {
        return Status::BadArg;
    }
}

bool engine::lexValidDate(i64 date) {
    i64 year = date / 10000;
    i64 month = (date / 100) % 100;
    i64 day = date % 100;
    if (month < 1 || month > 12 || day < 1) {
        return false;
    }
    const int lengths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    i64 limit = lengths[month - 1];
    if (month == 2 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))) {
        limit = 29;
    }
    return day <= limit;
}

Status engine::lexValidateId(const string &value, string &out) {
    if (value.empty() || value.size() > 12) {
        return Status::BadArg;
    }
    for (char character : value) {
        unsigned char code = static_cast<unsigned char>(character);
        if (!isalnum(code) && character != '_') {
            return Status::BadArg;
        }
    }
    out = value;
    return Status::Ok;
}

Status engine::lexValidateMerchant(const string &value, string &out) {
    if (value.empty() || value.size() > 24) {
        return Status::BadArg;
    }
    for (char character : value) {
        int code = static_cast<int>(character);
        if (code < 33 || code > 126) {
            return Status::BadArg;
        }
    }
    out = value;
    return Status::Ok;
}

Status engine::lexCategory(const string &value, string &out) {
    if (find(CATEGORY_ORDER.begin(), CATEGORY_ORDER.end(), value) == CATEGORY_ORDER.end()) {
        return Status::BadArg;
    }
    out = value;
    return Status::Ok;
}

Status engine::lexSort(const string &value, string &out) {
    if (value != "id" && value != "amount" && value != "date" && value != "merchant") {
        return Status::BadArg;
    }
    out = value;
    return Status::Ok;
}

Status engine::lexOrder(const string &value, string &out) {
    if (value != "asc" && value != "desc") {
        return Status::BadArg;
    }
    out = value;
    return Status::Ok;
}

string engine::statusName(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Syntax: return "SYNTAX";
        case Status::Exists: return "EXISTS";
        case Status::Unknown: return "UNKNOWN";
    }
    return "INTERNAL";
}
