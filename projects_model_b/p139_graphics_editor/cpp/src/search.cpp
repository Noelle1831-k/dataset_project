#include "common.hpp"
#include <algorithm>
#include <sstream>

using namespace std;

namespace engine {

namespace {

bool knownSortField(const string& field) {
    return field == "id" || field == "w" || field == "h" || field == "bg" ||
           field == "rev" || field == "ink";
}

bool matches(const Image& image, const vector<FilterTerm>& terms) {
    for (const FilterTerm& term : terms) {
        bool result = false;
        if (term.field == "id") {
            result = image.id == term.text;
        } else if (term.field == "filter") {
            result = image.filterName == term.text;
        } else if (term.field == "state") {
            result = stateName(image) == term.text;
        } else {
            i64 current = 0;
            intFieldValue(image, term.field, current);
            if (term.op == "=") result = current == term.number;
            else if (term.op == "<") result = current < term.number;
            else if (term.op == "<=") result = current <= term.number;
            else if (term.op == ">") result = current > term.number;
            else result = current >= term.number;
        }
        if (!result) return false;
    }
    return true;
}

bool comesBefore(const Image& left, const Image& right, const string& field,
                 bool descending) {
    if (field == "id") {
        return descending ? left.id > right.id : left.id < right.id;
    }
    i64 leftValue = 0;
    i64 rightValue = 0;
    intFieldValue(left, field, leftValue);
    intFieldValue(right, field, rightValue);
    if (leftValue != rightValue) {
        return descending ? leftValue > rightValue : leftValue < rightValue;
    }
    return left.id < right.id;
}

}  // namespace

QuerySpec parseQuery(const vector<string>& tokens) {
    QuerySpec spec;
    for (const string& token : tokens) {
        string field;
        string op;
        string value;
        if (!splitFilter(token, field, op, value)) {
            spec.valid = false;
            spec.error = "ERR SYNTAX";
            return spec;
        }
        if (field == "sort") {
            size_t first = value.find(':');
            size_t second = first == string::npos ? string::npos
                                                 : value.find(':', first + 1);
            if (first == 0 || second != string::npos ||
                (first != string::npos && first + 1 == value.size())) {
                spec.valid = false;
                spec.error = "ERR SYNTAX";
                return spec;
            }
            spec.sortField = first == string::npos ? value : value.substr(0, first);
            if (!knownSortField(spec.sortField)) {
                spec.valid = false;
                spec.error = "ERR ARG";
                return spec;
            }
            string direction = first == string::npos
                                   ? "asc"
                                   : upperText(value.substr(first + 1));
            for (char& ch : direction) {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }
            if (direction != "asc" && direction != "desc") {
                spec.valid = false;
                spec.error = "ERR ARG";
                return spec;
            }
            spec.descending = direction == "desc";
            continue;
        }
        if (field == "limit") {
            if (!parseInteger(value, spec.limit)) {
                spec.valid = false;
                spec.error = "ERR TYPE";
                return spec;
            }
            if (!inRange(spec.limit, 1, 100)) {
                spec.valid = false;
                spec.error = "ERR RANGE";
                return spec;
            }
            continue;
        }
        FilterTerm term;
        term.field = field;
        term.op = op;
        if (field == "id") {
            if (op != "=") {
                spec.valid = false;
                spec.error = "ERR ARG";
                return spec;
            }
            term.text = value;
        } else if (field == "filter") {
            string filter = upperText(value);
            if (op != "=" || !validFilter(filter)) {
                spec.valid = false;
                spec.error = "ERR ARG";
                return spec;
            }
            term.text = filter;
        } else if (field == "state") {
            string state = value;
            for (char& ch : state) {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }
            if (op != "=" || (state != "active" && state != "removed")) {
                spec.valid = false;
                spec.error = "ERR ARG";
                return spec;
            }
            term.text = state;
        } else {
            i64 number = 0;
            if (!intFieldValue(Image(), field, number)) {
                spec.valid = false;
                spec.error = "ERR ARG";
                return spec;
            }
            if (!parseInteger(value, number)) {
                spec.valid = false;
                spec.error = "ERR TYPE";
                return spec;
            }
            term.numeric = true;
            term.number = number;
        }
        spec.terms.push_back(term);
    }
    bool hasState = false;
    for (const FilterTerm& term : spec.terms) {
        if (term.field == "state") hasState = true;
    }
    if (!hasState) {
        FilterTerm scope;
        scope.field = "state";
        scope.op = "=";
        scope.text = "active";
        spec.terms.push_back(scope);
    }
    return spec;
}

string findImages(const Registry& registry, const vector<string>& tokens) {
    QuerySpec spec = parseQuery(tokens);
    if (!spec.valid) return spec.error;
    vector<Image> matched;
    for (const Image& image : registry.allItems()) {
        if (matches(image, spec.terms)) matched.push_back(image);
    }
    sort(matched.begin(), matched.end(), [&spec](const Image& left, const Image& right) {
        return comesBefore(left, right, spec.sortField, spec.descending);
    });
    vector<string> lines;
    size_t shown = min(matched.size(), static_cast<size_t>(spec.limit));
    lines.push_back("FOUND n=" + to_string(shown));
    for (size_t index = 0; index < shown; ++index) {
        lines.push_back(renderRow(matched[index]));
    }
    ostringstream output;
    for (size_t index = 0; index < lines.size(); ++index) {
        if (index > 0) output << '\n';
        output << lines[index];
    }
    return output.str();
}

string rankImages(const Registry& registry, const vector<string>& tokens) {
    if (tokens.size() != 2) return "ERR SYNTAX";
    string field = upperText(tokens[0]);
    for (char& ch : field) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    if (field != "w" && field != "h" && field != "rev" && field != "ink") {
        return "ERR ARG";
    }
    i64 count = 0;
    if (!parseInteger(tokens[1], count)) return "ERR TYPE";
    if (!inRange(count, 1, 50)) return "ERR RANGE";
    vector<Image> images = registry.activeItems();
    sort(images.begin(), images.end(), [&field](const Image& left, const Image& right) {
        return comesBefore(left, right, field, true);
    });
    size_t shown = min(images.size(), static_cast<size_t>(count));
    ostringstream output;
    output << "RANK metric=" << field << " k=" << count;
    for (size_t index = 0; index < shown; ++index) {
        output << "\nROW rank=" << (index + 1) << " id=" << images[index].id
               << " value=" << metricValue(images[index], field);
    }
    return output.str();
}

}  // namespace engine
