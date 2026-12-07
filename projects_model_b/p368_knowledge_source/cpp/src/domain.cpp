#include "common.hpp"
#include <cctype>

using namespace std;
using namespace engine;

static bool textShape(const string& value) {
    if (value.empty() || value.size() > 32) {
        return false;
    }
    for (char ch : value) {
        unsigned char byte = static_cast<unsigned char>(ch);
        if (!isalnum(byte) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::isTextToken(const string& value) {
    return textShape(value);
}

string engine::lowerAscii(const string& value) {
    string lowered = value;
    for (char& ch : lowered) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return lowered;
}

static void checkText(const string& value, const string& label) {
    if (!textShape(value)) {
        throw Error{"ARG"};
    }
    if (label == "category" && value.size() > 16) {
        throw Error{"ARG"};
    }
}

Source engine::makeSource(const string& id, const string& title,
                          const string& category, i64 pages, i64 quality) {
    checkText(title, "title");
    checkText(category, "category");
    if (pages < MIN_PAGES || pages > MAX_PAGES || quality < 0 || quality > MAX_QUALITY) {
        throw Error{"DOMAIN"};
    }
    Source source;
    source.id = id;
    source.title = title;
    source.category = category;
    source.pages = pages;
    source.quality = quality;
    return source;
}

void engine::applyUpdate(Source& source, const string& field, const string& raw) {
    if (field != "title" && field != "category" && field != "pages" && field != "quality") {
        throw Error{"ARG"};
    }
    if (field == "title" || field == "category") {
        checkText(raw, field);
        if (field == "title") {
            source.title = raw;
        } else {
            source.category = raw;
        }
        return;
    }
    i64 low = field == "pages" ? MIN_PAGES : 0;
    i64 high = field == "pages" ? MAX_PAGES : MAX_QUALITY;
    i64 value = decodeInt(raw, low, high);
    if (field == "pages") {
        for (const Span& span : source.spans) {
            if (span.end > value) {
                throw Error{"DOMAIN"};
            }
        }
    }
    if (field == "pages") {
        source.pages = value;
    } else {
        source.quality = value;
    }
}

vector<Span> engine::mergeSpan(const vector<Span>& spans, i64 start, i64 end) {
    if (start < 0 || end > MAX_PAGES || start >= end) {
        throw Error{"DOMAIN"};
    }
    vector<Span> ordered = spans;
    sort(ordered.begin(), ordered.end(), [](const Span& left, const Span& right) {
        return left.start < right.start || (left.start == right.start && left.end < right.end);
    });
    vector<Span> merged;
    i64 low = start;
    i64 high = end;
    for (const Span& span : ordered) {
        if (span.end < low || span.start > high) {
            merged.push_back(span);
        } else {
            low = min(low, span.start);
            high = max(high, span.end);
        }
    }
    merged.push_back(Span{low, high});
    sort(merged.begin(), merged.end(), [](const Span& left, const Span& right) {
        return left.start < right.start || (left.start == right.start && left.end < right.end);
    });
    return merged;
}

i64 engine::coveredUnits(const vector<Span>& spans) {
    i64 total = 0;
    for (const Span& span : spans) {
        total += span.end - span.start;
    }
    return total;
}

i64 engine::coverageBp(const vector<Span>& spans, i64 pages) {
    if (pages <= 0) {
        return 0;
    }
    return coveredUnits(spans) * 10000 / pages;
}
