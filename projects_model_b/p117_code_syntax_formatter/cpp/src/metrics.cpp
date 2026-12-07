#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool only_closing_brace(const string& line) {
    size_t first = 0;
    while (first < line.size() && isspace(static_cast<unsigned char>(line[first]))) ++first;
    if (first >= line.size() || line[first] != '}') return false;
    ++first;
    while (first < line.size() && isspace(static_cast<unsigned char>(line[first]))) ++first;
    return first == line.size();
}
}

string engine::normalize_source(const string& text) {
    string compact;
    for (char character : text) {
        if (!isspace(static_cast<unsigned char>(character))) compact.push_back(character);
    }
    const string keywords[] = {"if", "for", "while", "switch", "return"};
    for (const string& keyword : keywords) {
        if (compact.compare(0, keyword.size() + 1, keyword + "(") == 0) {
            return keyword + " " + compact.substr(keyword.size());
        }
    }
    return compact;
}

FormatResult engine::format_source(const string& code, int indent_width) {
    vector<string> lines;
    string buffer;
    int depth = 0;
    int max_depth = 0;
    auto emit = [&](const string& text) {
        lines.push_back(string(static_cast<size_t>(indent_width * depth), ' ') + text);
    };
    auto flush = [&](const string& suffix) {
        const string text = normalize_source(buffer);
        buffer.clear();
        if (!text.empty()) emit(text + suffix);
        else if (!suffix.empty()) emit(suffix);
    };
    for (char character : code) {
        if (character == '{') {
            const string text = normalize_source(buffer);
            buffer.clear();
            if (text == "else" && !lines.empty() && only_closing_brace(lines.back())) {
                lines.back() += " else {";
            } else if (!text.empty()) {
                emit(text + " {");
            } else {
                emit("{");
            }
            depth += 1;
            max_depth = max(max_depth, depth);
        } else if (character == '}') {
            flush("");
            depth = max(0, depth - 1);
            emit("}");
        } else if (character == ';') {
            flush(";");
        } else {
            buffer.push_back(character);
        }
    }
    flush("");
    const int count = static_cast<int>(lines.size());
    int score = 100 - 3 * (count - 1) - 5 * max_depth
                - static_cast<int>(code.size() / 20);
    score = max(0, min(100, score));
    return FormatResult{lines, max_depth, score};
}

GradeStats engine::summarize(const vector<Document>& documents) {
    if (documents.empty()) return GradeStats{};
    vector<int> scores;
    for (const Document& document : documents) scores.push_back(document.score);
    sort(scores.begin(), scores.end());
    const int count = static_cast<int>(scores.size());
    const int middle = count / 2;
    int median = scores[static_cast<size_t>(middle)];
    if (count % 2 == 0) {
        median = (scores[static_cast<size_t>(middle - 1)] + scores[static_cast<size_t>(middle)]) / 2;
    }
    int total = 0;
    int high = 0;
    for (int score : scores) {
        total += score;
        if (score >= 80) high += 1;
    }
    GradeStats stats;
    stats.count = count;
    stats.mean = total / count;
    stats.median = median;
    stats.maximum = scores.back();
    stats.high = high;
    return stats;
}

vector<string> engine::render_format(const Document& document,
                                     const vector<string>& rendered) {
    vector<string> output;
    output.push_back("OK FORMAT id=" + document.ident + " rev=" + to_string(document.revision)
                     + " score=" + to_string(document.score) + " grade=" + document.grade
                     + " lines=" + to_string(document.lines) + " depth=" + to_string(document.depth));
    output.push_back("BEGIN " + document.ident);
    for (const string& line : rendered) output.push_back("| " + line);
    output.push_back("END " + document.ident);
    return output;
}

vector<string> engine::render_leaderboard(const vector<Document>& documents,
                                          const GradeStats& stats) {
    vector<string> output;
    output.push_back("OK LEADERBOARD matched=" + to_string(stats.count) + " shown="
                     + to_string(documents.size()) + " mean=" + to_string(stats.mean)
                     + " median=" + to_string(stats.median) + " max=" + to_string(stats.maximum)
                     + " high=" + to_string(stats.high));
    int rank = 1;
    for (const Document& document : documents) {
        output.push_back("# " + to_string(rank) + " id=" + document.ident + " lang="
                         + document.lang + " score=" + to_string(document.score) + " grade="
                         + document.grade + " lines=" + to_string(document.lines) + " depth="
                         + to_string(document.depth));
        rank += 1;
    }
    return output;
}
