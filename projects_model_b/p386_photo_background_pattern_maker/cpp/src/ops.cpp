#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string codeFor(StatusCode code) {
    return code == StatusCode::BadInt ? "BAD_INT" : "RANGE";
}

Response refuse(const string &code) {
    Response response;
    response.lines.push_back("ERR " + code);
    return response;
}
} // namespace

Response engine::fail(const string &code) {
    return refuse(code);
}

Response engine::pass(const vector<string> &lines) {
    Response response;
    response.lines = lines;
    return response;
}

Response OperationEngine::create(const vector<string> &parts) {
    if (parts.size() != 5) {
        return fail("SYNTAX");
    }
    string ident;
    if (!decodeId(parts[1], ident)) {
        return fail("BAD_ID");
    }
    int width = 0;
    int height = 0;
    int tone = 0;
    StatusCode code = parseNumber(parts[2], 1, 4096, width);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    code = parseNumber(parts[3], 1, 4096, height);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    code = parseNumber(parts[4], 0, 255, tone);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    if (registry_.get(ident) != nullptr) {
        return fail("DUP_ID");
    }
    journal_.record(registry_);
    registry_.add(createCanvas(ident, width, height, tone));
    return pass({"OK CREATED " + ident});
}

Response OperationEngine::attachPattern(const vector<string> &parts) {
    if (parts.size() != 6) {
        return fail("SYNTAX");
    }
    string ident;
    if (!decodeId(parts[1], ident)) {
        return fail("BAD_ID");
    }
    Canvas *canvas = registry_.get(ident);
    if (canvas == nullptr) {
        return fail("NOT_FOUND");
    }
    string style;
    if (!decodeStyle(parts[2], style)) {
        return fail("BAD_STYLE");
    }
    int scale = 0;
    int opacity = 0;
    StatusCode code = parseNumber(parts[3], 1, 16, scale);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    code = parseNumber(parts[4], 0, 100, opacity);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    string color;
    if (!decodeColor(parts[5], color)) {
        return fail("BAD_COLOR");
    }
    journal_.record(registry_);
    canvas->pattern = Pattern{style, scale, opacity, color};
    return pass({"OK PATTERN " + ident});
}

Response OperationEngine::addShape(const vector<string> &parts) {
    if (parts.size() != 6) {
        return fail("SYNTAX");
    }
    string ident;
    if (!decodeId(parts[1], ident)) {
        return fail("BAD_ID");
    }
    Canvas *canvas = registry_.get(ident);
    if (canvas == nullptr) {
        return fail("NOT_FOUND");
    }
    string kind;
    if (!decodeShape(parts[2], kind)) {
        return fail("BAD_SHAPE");
    }
    int x = 0;
    int y = 0;
    int size = 0;
    StatusCode code = parseNumber(parts[3], 0, canvas->width - 1, x);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    code = parseNumber(parts[4], 0, canvas->height - 1, y);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    code = parseNumber(parts[5], 1, 64, size);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    if (static_cast<int>(canvas->shapes.size()) >= 50) {
        return fail("LIMIT");
    }
    journal_.record(registry_);
    canvas->shapes.push_back(Shape{kind, x, y, size});
    return pass({"OK SHAPE " + ident + " " + to_string(canvas->shapes.size())});
}

Response OperationEngine::scan(const vector<string> &parts) {
    if (parts.size() != 3) {
        return fail("SYNTAX");
    }
    int low = 0;
    int high = 0;
    StatusCode code = parseNumber(parts[1], 0, 255, low);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    code = parseNumber(parts[2], 0, 255, high);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    if (low > high) {
        return fail("RANGE");
    }
    return pass(formatFilter(filterByTone(registry_.all(), low, high)));
}

Response OperationEngine::inspect(const vector<string> &parts) {
    if (parts.size() != 2) {
        return fail("SYNTAX");
    }
    string ident;
    if (!decodeId(parts[1], ident)) {
        return fail("BAD_ID");
    }
    Canvas *canvas = registry_.get(ident);
    if (canvas == nullptr) {
        return fail("NOT_FOUND");
    }
    vector<string> lines;
    lines.push_back("CANVAS " + ident + " " + to_string(canvas->width) + " " +
                    to_string(canvas->height) + " " + to_string(canvas->tone));
    if (canvas->pattern.has_value()) {
        const Pattern &p = canvas->pattern.value();
        lines.push_back("PATTERN " + p.style + " " + to_string(p.scale) + " " +
                        to_string(p.opacity) + " " + p.color);
    } else {
        lines.push_back("PATTERN none");
    }
    lines.push_back("SHAPES " + to_string(canvas->shapes.size()));
    lines.push_back("SCORE " + to_string(canvasScore(*canvas)));
    return pass(lines);
}

Response OperationEngine::rollback(const vector<string> &parts) {
    if (parts.size() != 2) {
        return fail("SYNTAX");
    }
    int steps = 0;
    StatusCode code = parseNumber(parts[1], 1, 100000, steps);
    if (code != StatusCode::Ok) {
        return fail(codeFor(code));
    }
    if (journal_.depth() == 0) {
        return fail("NO_HISTORY");
    }
    int applied = journal_.rollback(registry_, steps);
    return pass({"OK ROLLBACK " + to_string(applied)});
}

Response OperationEngine::report(const vector<string> &parts) {
    if (parts.size() != 1) {
        return fail("SYNTAX");
    }
    return pass(formatReport(registry_));
}

Response OperationEngine::handle(const vector<string> &parts) {
    const string &name = parts[0];
    if (name == "CREATE") {
        return create(parts);
    }
    if (name == "PATTERN") {
        return attachPattern(parts);
    }
    if (name == "SHAPE") {
        return addShape(parts);
    }
    if (name == "FILTER") {
        return scan(parts);
    }
    if (name == "INSPECT") {
        return inspect(parts);
    }
    if (name == "ROLLBACK") {
        return rollback(parts);
    }
    if (name == "REPORT") {
        return report(parts);
    }
    if (name == "EXIT" || name == "QUIT") {
        if (parts.size() != 1) {
            return fail("SYNTAX");
        }
        Response response;
        response.stop = true;
        return response;
    }
    return fail("SYNTAX");
}
