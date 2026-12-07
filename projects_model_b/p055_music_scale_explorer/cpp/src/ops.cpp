#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static vector<string> errorLines(Status status) {
    return {string("ERR ") + statusCode(status)};
}

OperationEngine::OperationEngine() : registry_(), journal_(registry_) {}

void OperationEngine::commit() {
    registry_.revision += 1;
    journal_.capture(registry_);
}

vector<string> OperationEngine::applyDefine(const vector<string> &tokens) {
    auto fields = parseFields(tokens, {"id", "name", "root", "pattern", "rating"});
    requireFields(fields, {"id", "name", "root", "pattern"});
    string rating_text = fields.count("rating") != 0 ? fields.at("rating") : "500";
    Scale scale = buildScale(
        parseId(fields.at("id")), parseName(fields.at("name")),
        static_cast<int>(parseInt(fields.at("root"), 0, 11)),
        static_cast<int>(parseInt(rating_text, 0, 1000)),
        parsePattern(fields.at("pattern")));
    Status status = Status::Ok;
    if (!registry_.add(scale, status)) {
        fail(status);
    }
    commit();
    ostringstream out;
    out << "OK DEFINE id=" << scale.id << " rev=" << registry_.revision
        << " count=" << registry_.count();
    return {out.str()};
}

vector<string> OperationEngine::applyUpdate(const vector<string> &tokens) {
    auto fields = parseFields(tokens, {"id", "name", "root", "pattern", "rating"});
    requireFields(fields, {"id"});
    string scale_id = parseId(fields.at("id"));
    const Scale *current = registry_.get(scale_id);
    if (current == nullptr) {
        fail(Status::NotFound);
    }
    ScalePatch patch;
    if (fields.count("name") != 0) {
        patch.hasName = true;
        patch.name = parseName(fields.at("name"));
    }
    if (fields.count("root") != 0) {
        patch.hasRoot = true;
        patch.root = static_cast<int>(parseInt(fields.at("root"), 0, 11));
    }
    if (fields.count("pattern") != 0) {
        patch.hasPattern = true;
        patch.steps = parsePattern(fields.at("pattern"));
    }
    if (fields.count("rating") != 0) {
        patch.hasRating = true;
        patch.rating = static_cast<int>(parseInt(fields.at("rating"), 0, 1000));
    }
    if (!patch.hasName && !patch.hasRoot && !patch.hasPattern && !patch.hasRating) {
        fail(Status::BadArg);
    }
    Status status = Status::Ok;
    if (!registry_.replace(changedScale(*current, patch), status)) {
        fail(status);
    }
    commit();
    ostringstream out;
    out << "OK UPDATE id=" << scale_id << " rev=" << registry_.revision;
    return {out.str()};
}

vector<string> OperationEngine::applyRemove(const vector<string> &tokens) {
    auto fields = parseFields(tokens, {"id"});
    requireFields(fields, {"id"});
    string scale_id = parseId(fields.at("id"));
    Status status = Status::Ok;
    if (!registry_.remove(scale_id, status)) {
        fail(status);
    }
    commit();
    ostringstream out;
    out << "OK REMOVE id=" << scale_id << " rev=" << registry_.revision
        << " count=" << registry_.count();
    return {out.str()};
}

vector<string> OperationEngine::applyInspect(const vector<string> &tokens) {
    auto fields = parseFields(tokens, {"id"});
    requireFields(fields, {"id"});
    const Scale *scale = registry_.get(parseId(fields.at("id")));
    if (scale == nullptr) {
        fail(Status::NotFound);
    }
    return {renderScale(*scale)};
}

vector<string> OperationEngine::applyFilter(const vector<string> &tokens) {
    auto fields = parseFields(tokens, {"root", "min_deg", "max_deg",
                                       "min_rating", "max_rating", "sort",
                                       "desc", "limit"});
    SearchCriteria criteria;
    if (fields.count("root") != 0) {
        criteria.has_root = true;
        criteria.root = static_cast<int>(parseInt(fields.at("root"), 0, 11));
    }
    if (fields.count("min_deg") != 0) {
        criteria.min_deg = static_cast<int>(parseInt(fields.at("min_deg"), 0, 12));
    }
    if (fields.count("max_deg") != 0) {
        criteria.max_deg = static_cast<int>(parseInt(fields.at("max_deg"), 0, 12));
    }
    if (fields.count("min_rating") != 0) {
        criteria.min_rating = static_cast<int>(parseInt(fields.at("min_rating"), 0, 1000));
    }
    if (fields.count("max_rating") != 0) {
        criteria.max_rating = static_cast<int>(parseInt(fields.at("max_rating"), 0, 1000));
    }
    if (criteria.min_deg > criteria.max_deg ||
        criteria.min_rating > criteria.max_rating) {
        fail(Status::BadRange);
    }
    string sort_field = parseEnum(
        fields.count("sort") != 0 ? fields.at("sort") : "id", sortFields());
    bool descending = parseFlag(fields.count("desc") != 0 ? fields.at("desc") : "0") == 1;
    int limit = static_cast<int>(parseInt(
        fields.count("limit") != 0 ? fields.at("limit") : "0", 0, 64));
    FilterResult result = filterScales(registry_, criteria, sort_field, descending, limit);
    vector<string> lines;
    ostringstream summary;
    summary << "OK FILTER matched=" << result.matched
            << " returned=" << result.rows.size();
    lines.push_back(summary.str());
    for (const Scale &scale : result.rows) {
        lines.push_back(renderFilterRow(scale));
    }
    return lines;
}

vector<string> OperationEngine::applyReport(const vector<string> &tokens) {
    if (!tokens.empty()) {
        fail(Status::BadArg);
    }
    ReportValues values = evaluateMetrics(registry_.allScales());
    return {renderReport(values)};
}

vector<string> OperationEngine::applyRollback(const vector<string> &tokens) {
    auto fields = parseFields(tokens, {"steps"});
    int steps = static_cast<int>(parseInt(
        fields.count("steps") != 0 ? fields.at("steps") : "1", 1, 128));
    Status status = Status::Ok;
    if (!journal_.rollback(registry_, steps, status)) {
        fail(status);
    }
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps << " rev=" << registry_.revision
        << " count=" << registry_.count() << " history=" << journal_.history();
    return {out.str()};
}

CommandOutput OperationEngine::execute(const string &command,
                                       const vector<string> &tokens) {
    try {
        if (command == "DEFINE") {
            return {Status::Ok, applyDefine(tokens)};
        }
        if (command == "UPDATE") {
            return {Status::Ok, applyUpdate(tokens)};
        }
        if (command == "REMOVE") {
            return {Status::Ok, applyRemove(tokens)};
        }
        if (command == "INSPECT") {
            return {Status::Ok, applyInspect(tokens)};
        }
        if (command == "FILTER") {
            return {Status::Ok, applyFilter(tokens)};
        }
        if (command == "REPORT") {
            return {Status::Ok, applyReport(tokens)};
        }
        if (command == "ROLLBACK") {
            return {Status::Ok, applyRollback(tokens)};
        }
        return {Status::BadCommand, {"ERR CMD"}};
    } catch (const ParseFailure &failure) {
        return {failure.status, errorLines(failure.status)};
    } catch (const exception &) {
        return {Status::Internal, {"ERR INTERNAL"}};
    }
}

} // namespace engine
