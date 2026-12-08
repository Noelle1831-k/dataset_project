#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
vector<string> splitPipe(const string &text) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        const size_t at = text.find('|', start);
        parts.push_back(text.substr(start, at == string::npos ? string::npos : at - start));
        if (at == string::npos) break;
        start = at + 1;
    }
    return parts;
}
}

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry_ref() {
    return registry_;
}

string OperationEngine::define(const string &idText, const string &formatText,
                               const string &schemaText) {
    const string id = parseIdent(idText);
    const string format = parseFormat(formatText);
    vector<Column> columns;
    if (id.empty() || format.empty() || !parseSchema(schemaText, columns)) return "ERR SYNTAX";
    if (registry_.get(id) != nullptr) return "ERR EXISTS";
    Dataset dataset;
    dataset.id = id;
    dataset.format = format;
    dataset.cols = columns;
    if (!registry_.add(std::move(dataset))) return "ERR LIMIT";
    journal_.record("create", id);
    return "OK DEFINE id=" + id + " format=" + format + " cols=" + to_string(columns.size());
}

string OperationEngine::append(const string &idText, const string &valuesText) {
    const string id = parseIdent(idText);
    Dataset *dataset = id.empty() ? nullptr : registry_.get(id);
    if (dataset == nullptr) return "ERR NOT_FOUND";
    if (static_cast<int>(dataset->rows.size()) >= MAX_ROWS) return "ERR LIMIT";
    const vector<string> tokens = splitPipe(valuesText);
    if (tokens.size() != dataset->cols.size()) return "ERR ARG";
    vector<string> row;
    for (size_t i = 0; i < tokens.size(); ++i) {
        const string cell = canonicalCell(tokens[i], dataset->cols[i].kind);
        if (cell.empty()) return "ERR TYPE";
        row.push_back(cell);
    }
    dataset->rows.push_back(row);
    journal_.record("append", id);
    return "OK APPEND id=" + id + " rows=" + to_string(dataset->rows.size());
}

string OperationEngine::convert(const string &sourceText, const string &newText,
                                const string &formatText, const string &specsText) {
    const string sourceId = parseIdent(sourceText);
    const string newId = parseIdent(newText);
    const string format = parseFormat(formatText);
    Dataset *source = sourceId.empty() ? nullptr : registry_.get(sourceId);
    if (source == nullptr) return "ERR NOT_FOUND";
    const bool duplicate = registry_.get(newId) != nullptr;
    if (format.empty() || newId.empty() || duplicate) return duplicate ? "ERR EXISTS" : "ERR SYNTAX";
    struct Projection {
        const Column *column;
        string kind;
    };
    vector<Projection> projections;
    for (const string &part : splitList(specsText)) {
        const size_t colon = part.find(':');
        if (colon == string::npos || part.find(':', colon + 1) != string::npos) return "ERR SYNTAX";
        const string name = part.substr(0, colon);
        const string kind = parseType(part.substr(colon + 1));
        const Column *column = source->column(name);
        if (column == nullptr) return "ERR NOT_FOUND";
        bool duplicateColumn = false;
        for (const Projection &projection : projections) {
            if (projection.column->name == name) duplicateColumn = true;
        }
        if (kind.empty() || duplicateColumn) return kind.empty() ? "ERR TYPE" : "ERR ARG";
        projections.push_back(Projection{column, kind});
    }
    if (projections.empty() || static_cast<int>(projections.size()) > MAX_COLS) return "ERR ARG";
    Dataset target;
    target.id = newId;
    target.format = format;
    for (const Projection &projection : projections) {
        target.cols.push_back(Column{projection.column->name, projection.kind});
    }
    for (const vector<string> &row : source->rows) {
        vector<string> converted;
        for (const Projection &projection : projections) {
            int sourceIndex = 0;
            for (size_t i = 0; i < source->cols.size(); ++i) {
                if (source->cols[i].name == projection.column->name) {
                    sourceIndex = static_cast<int>(i);
                    break;
                }
            }
            const string cell = convertCell(row[static_cast<size_t>(sourceIndex)],
                                            projection.column->kind, projection.kind);
            if (cell.empty()) return "ERR TYPE";
            converted.push_back(cell);
        }
        target.rows.push_back(converted);
    }
    const int rowCount = static_cast<int>(target.rows.size());
    const int colCount = static_cast<int>(projections.size());
    if (!registry_.add(std::move(target))) return "ERR LIMIT";
    journal_.record("create", newId);
    return "OK CONVERT id=" + newId + " source=" + sourceId + " format=" + format
        + " rows=" + to_string(rowCount) + " cols=" + to_string(colCount);
}
