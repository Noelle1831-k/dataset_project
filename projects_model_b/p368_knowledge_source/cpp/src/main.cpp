#include "common.hpp"

using namespace std;
using namespace engine;

static HandleResult fail(const string& code) {
    HandleResult result;
    result.lines.push_back("ERR " + code);
    return result;
}

HandleResult engine::handleLine(const string& line, Engine& engine) {
    Parsed parsed = parseLine(line);
    if (parsed.failed()) {
        return fail(parsed.error);
    }
    if (parsed.verb.empty()) {
        return HandleResult{};
    }
    if (parsed.verb == "EXIT" || parsed.verb == "QUIT") {
        if (!parsed.fields.empty()) {
            return fail("ARG");
        }
        HandleResult result;
        result.stop = true;
        return result;
    }
    try {
        const auto& fields = parsed.fields;
        if (parsed.verb == "REGISTER") {
            vector<string> values = requireKeys(parsed, {"id", "title", "category", "pages", "quality"});
            string id = decodeId(values[0]);
            i64 pages = decodeInt(values[3], 1, 100000);
            i64 quality = decodeInt(values[4], 0, 1000);
            i64 version = engine.registerSource(id, values[1], values[2], pages, quality);
            return HandleResult{{"OK id=" + id + " version=" + to_string(version)}, false};
        }
        if (parsed.verb == "UPDATE") {
            vector<string> values = requireKeys(parsed, {"id", "field", "value"});
            string id = decodeId(values[0]);
            i64 version = engine.updateSource(id, lowerAscii(values[1]), values[2]);
            return HandleResult{{"OK id=" + id + " version=" + to_string(version)}, false};
        }
        if (parsed.verb == "REMOVE") {
            vector<string> values = requireKeys(parsed, {"id"});
            string id = decodeId(values[0]);
            i64 version = engine.removeSource(id);
            return HandleResult{{"OK id=" + id + " version=" + to_string(version)}, false};
        }
        if (parsed.verb == "HIGHLIGHT") {
            vector<string> values = requireKeys(parsed, {"id", "start", "end"});
            string id = decodeId(values[0]);
            i64 start = decodeInt(values[1], 0, 100000);
            i64 end = decodeInt(values[2], 0, 100000);
            Source source = engine.highlightSource(id, start, end);
            string lineOut = "OK id=" + source.id + " highlights=" + to_string(source.spans.size()) +
                             " coverage_bp=" + to_string(coverageBp(source.spans, source.pages));
            return HandleResult{{lineOut}, false};
        }
        if (parsed.verb == "SEARCH") {
            optionalKeys(parsed, {"category", "min_quality", "max_pages", "sort", "order", "limit"});
            SearchFilter filter;
            if (fields.count("category") != 0) {
                if (!isTextToken(fields.at("category")) || fields.at("category").size() > 16) {
                    throw Error{"ARG"};
                }
                filter.hasCategory = true;
                filter.category = fields.at("category");
            }
            if (fields.count("min_quality") != 0) {
                filter.hasMinQuality = true;
                filter.minQuality = decodeInt(fields.at("min_quality"), 0, 1000);
            }
            if (fields.count("max_pages") != 0) {
                filter.hasMaxPages = true;
                filter.maxPages = decodeInt(fields.at("max_pages"), 1, 100000);
            }
            string sortField = fields.count("sort") != 0 ? lowerAscii(fields.at("sort")) : "id";
            string order = fields.count("order") != 0 ? lowerAscii(fields.at("order")) : "asc";
            bool validSort = sortField == "id" || sortField == "title" || sortField == "category" ||
                             sortField == "pages" || sortField == "quality";
            if (!validSort || (order != "asc" && order != "desc")) {
                throw Error{"ARG"};
            }
            i64 limit = fields.count("limit") != 0 ? decodeInt(fields.at("limit"), 1, 1000) : -1;
            vector<Source> found = searchSources(engine.registry.all(), filter, sortField, order, limit);
            HandleResult result;
            result.lines.push_back("OK search=" + to_string(found.size()));
            for (const Source& source : found) {
                result.lines.push_back(formatSource(source));
            }
            return result;
        }
        if (parsed.verb == "REPORT") {
            requireKeys(parsed, {});
            return HandleResult{reportLines(engine.registry.all(), engine.registry.version()), false};
        }
        if (parsed.verb == "ROLLBACK") {
            vector<string> values = requireKeys(parsed, {"steps"});
            i64 steps = decodeInt(values[0], 1, 100000);
            RollbackResult result = engine.rollback(steps);
            string lineOut = "OK rollback=" + to_string(steps) + " version=" + to_string(result.version) +
                             " records=" + to_string(result.count);
            return HandleResult{{lineOut}, false};
        }
        return fail("SYNTAX");
    } catch (const Error& problem) {
        return fail(problem.code);
    } catch (...) {
        return fail("SYNTAX");
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Engine engine;
    string line;
    while (getline(cin, line)) {
        HandleResult result = handleLine(line, engine);
        for (const string& output : result.lines) {
            cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
