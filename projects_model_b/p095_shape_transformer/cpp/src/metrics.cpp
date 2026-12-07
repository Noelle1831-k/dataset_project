#include "common.hpp"

using namespace std;
using namespace engine;

Summary engine::summarize(const vector<Shape> &shapes) {
    Summary summary;
    vector<i64> values;
    values.reserve(shapes.size());
    for (const Shape &shape : shapes) {
        const i64 value = shape.area();
        values.push_back(value);
        summary.sum += value;
        if (shape.kind == Kind::Rect) {
            ++summary.rect;
        } else if (shape.kind == Kind::Circle) {
            ++summary.circle;
        } else {
            ++summary.polygon;
        }
        if (shape.status() != "normal") {
            ++summary.alerts;
        }
    }
    summary.count = static_cast<i64>(values.size());
    if (values.empty()) {
        return summary;
    }
    sort(values.begin(), values.end());
    summary.mean = summary.sum / summary.count;
    if (values.size() % 2 == 1) {
        summary.median = values[values.size() / 2];
    } else {
        summary.median = (values[values.size() / 2 - 1] + values[values.size() / 2]) / 2;
    }
    summary.minimum = values.front();
    summary.maximum = values.back();
    return summary;
}

string engine::formatReport(const Summary &summary, size_t version) {
    ostringstream line;
    line << "REPORT count=" << summary.count << " sum=" << summary.sum
         << " mean=" << summary.mean << " median=" << summary.median
         << " min=" << summary.minimum << " max=" << summary.maximum
         << " rect=" << summary.rect << " circle=" << summary.circle
         << " polygon=" << summary.polygon << " alerts=" << summary.alerts
         << " version=" << version;
    return line.str();
}

string engine::formatShape(const Shape &shape) {
    ostringstream line;
    line << "SHAPE id=" << shape.ident << " type=" << kindName(shape.kind)
         << " x=" << shape.x << " y=" << shape.y << " w=" << shape.w
         << " h=" << shape.h << " r=" << shape.r << " sides=" << shape.sides
         << " scale=" << shape.scale << " rot=" << shape.rot
         << " skew=" << shape.skew << " distort=" << shape.distort
         << " area=" << shape.area() << " status=" << shape.status();
    return line.str();
}

string engine::formatMatch(const Shape &shape) {
    ostringstream line;
    line << "MATCH id=" << shape.ident << " type=" << kindName(shape.kind)
         << " area=" << shape.area();
    return line.str();
}

string engine::formatTop(size_t rank, const Shape &shape) {
    ostringstream line;
    line << "TOP rank=" << rank << " id=" << shape.ident
         << " area=" << shape.area();
    return line.str();
}
