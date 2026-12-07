#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool validIdent(const string &value) {
    if (value.empty() || value.size() > 16) {
        return false;
    }
    for (char letter : value) {
        if (!isalnum(static_cast<unsigned char>(letter)) && letter != '_') {
            return false;
        }
    }
    return true;
}

bool hasKey(const Args &args, const string &key) {
    return args.find(key) != args.end();
}

}  // namespace

const char *engine::kindName(Kind kind) {
    if (kind == Kind::Circle) {
        return "circle";
    }
    if (kind == Kind::Polygon) {
        return "polygon";
    }
    return "rect";
}

i64 engine::Shape::nominalArea() const {
    if (kind == Kind::Rect) {
        return w * h;
    }
    if (kind == Kind::Circle) {
        return (314 * r * r) / 100;
    }
    return (w * h * sides) / 4;
}

i64 engine::Shape::area() const {
    i64 numerator = nominalArea() * scale;
    numerator *= 100 + labs(static_cast<long>(skew));
    numerator *= 100 - distort;
    return numerator / 1000000;
}

string engine::Shape::status() const {
    const i64 value = area();
    if (value < 100) {
        return "tiny";
    }
    if (value > 2000000) {
        return "large";
    }
    return "normal";
}

Shape engine::Shape::clone() const {
    return *this;
}

Status engine::buildShape(const Args &args, Shape &out, string &error) {
    if (!hasKey(args, "id") || !hasKey(args, "type")) {
        error = "ARG";
        return Status::BadArg;
    }
    const string ident = args.at("id");
    const string type = args.at("type");
    if (!validIdent(ident)) {
        error = "ARG";
        return Status::BadArg;
    }
    Kind kind;
    if (type == "rect") {
        kind = Kind::Rect;
    } else if (type == "circle") {
        kind = Kind::Circle;
    } else if (type == "polygon") {
        kind = Kind::Polygon;
    } else {
        error = "TYPE";
        return Status::BadArg;
    }
    vector<string> allowed = {"id", "type", "x", "y"};
    if (kind == Kind::Circle) {
        allowed.push_back("r");
    } else {
        allowed.push_back("w");
        allowed.push_back("h");
        if (kind == Kind::Polygon) {
            allowed.push_back("sides");
        }
    }
    if (requireKeys(args, allowed, {}, error) != Status::Ok) {
        return Status::BadArg;
    }
    i64 x = 0;
    i64 y = 0;
    if (hasKey(args, "x") && parseInteger(args.at("x"), -10000, 10000, x) != Status::Ok) {
        error = "ARG";
        return Status::BadArg;
    }
    if (hasKey(args, "y") && parseInteger(args.at("y"), -10000, 10000, y) != Status::Ok) {
        error = "ARG";
        return Status::BadArg;
    }
    Shape shape;
    shape.ident = ident;
    shape.kind = kind;
    shape.x = x;
    shape.y = y;
    if (kind == Kind::Circle) {
        i64 radius = 0;
        if (!hasKey(args, "r") ||
            parseInteger(args.at("r"), 1, 10000, radius) != Status::Ok) {
            error = "ARG";
            return Status::BadArg;
        }
        shape.r = radius;
        shape.sides = 0;
        out = shape;
        return Status::Ok;
    }
    i64 width = 0;
    i64 height = 0;
    if (!hasKey(args, "w") ||
        parseInteger(args.at("w"), 1, 10000, width) != Status::Ok ||
        !hasKey(args, "h") ||
        parseInteger(args.at("h"), 1, 10000, height) != Status::Ok) {
        error = "ARG";
        return Status::BadArg;
    }
    shape.w = width;
    shape.h = height;
    if (kind == Kind::Polygon) {
        i64 sides = 1;
        if (parseInteger(hasKey(args, "sides") ? args.at("sides") : "5",
                         3, 12, sides) != Status::Ok) {
            error = "ARG";
            return Status::BadArg;
        }
        shape.sides = static_cast<int>(sides);
    } else {
        shape.sides = 4;
    }
    out = shape;
    return Status::Ok;
}
