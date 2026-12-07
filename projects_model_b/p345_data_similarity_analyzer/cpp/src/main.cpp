#include "common.hpp"
#include <iostream>
using namespace std;
using namespace engine;

static void Error(vector<string>& lines, Status status) {
    lines.push_back("ERR " + StatusCode(status));
}

static bool Handle(OperationEngine& engine, const string& line, vector<string>& lines) {
    vector<string> parts = Split(line);
    if (parts.empty()) {
        return false;
    }
    string command = CommandName(parts[0]);
    if (command == "EXIT" || command == "QUIT") {
        if (parts.size() != 1) {
            Error(lines, Status::BadArg);
            return false;
        }
        return true;
    }
    if (command == "REGISTER" || command == "UPDATE") {
        if (parts.size() < 3 || !ValidName(parts[1], 16)) {
            Error(lines, Status::BadArg);
            return false;
        }
        vector<string> raw(parts.begin() + 2, parts.end());
        Result result = command == "REGISTER" ? engine.Register(parts[1], raw)
                                              : engine.Update(parts[1], raw);
        if (result.status != Status::Ok) {
            Error(lines, result.status);
        } else {
            lines.push_back(result.line);
        }
        return false;
    }
    if (command == "REMOVE") {
        if (parts.size() != 2 || !ValidName(parts[1], 16)) {
            Error(lines, Status::BadArg);
            return false;
        }
        Result result = engine.Remove(parts[1]);
        if (result.status != Status::Ok) {
            Error(lines, result.status);
        } else {
            lines.push_back(result.line);
        }
        return false;
    }
    if (command == "INSPECT") {
        if (parts.size() != 2 || !ValidName(parts[1], 16)) {
            Error(lines, Status::BadArg);
            return false;
        }
        const Dataset* dataset = engine.registry.Find(parts[1]);
        if (dataset == nullptr) {
            Error(lines, Status::NotFound);
            return false;
        }
        lines.push_back("INSPECT " + dataset->name + " n=" +
                        to_string(DatasetSize(*dataset)));
        lines.push_back("TOKENS " + TokenCsv(*dataset));
        return false;
    }
    if (command == "COMPARE") {
        if (parts.size() != 4) {
            Error(lines, Status::BadArg);
            return false;
        }
        string metric = NormalizeMetric(parts[3]);
        if (metric.empty()) {
            Error(lines, Status::BadArg);
            return false;
        }
        i64 score = 0;
        Status status = Compare(engine.registry, parts[1], parts[2], metric, score);
        if (status != Status::Ok) {
            Error(lines, status);
            return false;
        }
        lines.push_back("COMPARE " + parts[1] + " " + parts[2] + " " + metric +
                        " " + to_string(score));
        return false;
    }
    if (command == "MATRIX") {
        if (parts.size() != 2) {
            Error(lines, Status::BadArg);
            return false;
        }
        string metric = NormalizeMetric(parts[1]);
        if (metric.empty()) {
            Error(lines, Status::BadArg);
            return false;
        }
        vector<string> ids;
        vector<MatrixRow> rows;
        BuildMatrix(engine.registry, metric, ids, rows);
        lines.push_back("MATRIX " + metric + " n=" + to_string(ids.size()));
        if (ids.empty()) {
            lines.push_back("EMPTY");
        }
        for (const MatrixRow& row : rows) {
            string rendered = row.name;
            for (i64 score : row.scores) {
                rendered += " " + to_string(score);
            }
            lines.push_back(rendered);
        }
        return false;
    }
    if (command == "LEADERBOARD") {
        if (parts.size() != 4) {
            Error(lines, Status::BadArg);
            return false;
        }
        string metric = NormalizeMetric(parts[2]);
        i64 limitValue = 0;
        if (metric.empty() || !ParseUInt(parts[3], 1, 32, limitValue)) {
            Error(lines, Status::BadArg);
            return false;
        }
        int limit = static_cast<int>(limitValue);
        vector<ScoreRow> rows;
        Status status = RankedRows(engine.registry, parts[1], metric, 0, kScale, limit, rows);
        if (status != Status::Ok) {
            Error(lines, status);
            return false;
        }
        lines.push_back("LEADERBOARD " + parts[1] + " " + metric + " k=" + to_string(limit));
        if (rows.empty()) {
            lines.push_back("EMPTY");
        }
        for (size_t index = 0; index < rows.size(); ++index) {
            lines.push_back(to_string(index + 1) + " " + rows[index].name +
                            " " + to_string(rows[index].score));
        }
        return false;
    }
    if (command == "FILTER") {
        if (parts.size() != 5) {
            Error(lines, Status::BadArg);
            return false;
        }
        string metric = NormalizeMetric(parts[2]);
        i64 low = 0;
        i64 high = 0;
        if (metric.empty() || !ParseUInt(parts[3], 0, kScale, low) ||
            !ParseUInt(parts[4], 0, kScale, high) || low > high) {
            Error(lines, Status::BadArg);
            return false;
        }
        vector<ScoreRow> rows;
        Status status = RankedRows(engine.registry, parts[1], metric, low, high, -1, rows);
        if (status != Status::Ok) {
            Error(lines, status);
            return false;
        }
        vector<i64> scores;
        for (const ScoreRow& row : rows) {
            scores.push_back(row.score);
        }
        Summary stats = Summarize(scores);
        lines.push_back("FILTER " + parts[1] + " " + metric + " min=" + to_string(low) +
                        " max=" + to_string(high) + " count=" + to_string(stats.count) +
                        " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
                        " p90=" + to_string(stats.p90) + " outliers=" + to_string(stats.outliers));
        if (rows.empty()) {
            lines.push_back("EMPTY");
        }
        for (const ScoreRow& row : rows) {
            lines.push_back(row.name + " " + to_string(row.score));
        }
        return false;
    }
    if (command == "ROLLBACK") {
        if (parts.size() != 2) {
            Error(lines, Status::BadArg);
            return false;
        }
        i64 stepsValue = 0;
        if (!ParseUInt(parts[1], 0, 1000, stepsValue)) {
            Error(lines, Status::BadArg);
            return false;
        }
        Result result = engine.Rollback(static_cast<int>(stepsValue));
        if (result.status != Status::Ok) {
            Error(lines, result.status);
        } else {
            lines.push_back(result.line);
        }
        return false;
    }
    Error(lines, Status::Unknown);
    return false;
}

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        vector<string> lines;
        bool stop = Handle(engine, raw, lines);
        for (const string& line : lines) {
            cout << line << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
