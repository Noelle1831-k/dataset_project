#include "app.hpp"

namespace app {

namespace {

Reply makeReply(bool ok, const std::string &text) {
    Reply reply;
    reply.ok = ok;
    reply.text = text;
    return reply;
}

bool isKind(const std::string &kind) {
    const char *kinds[4] = {"STATS", "BBOX", "HIST", "RANK"};
    for (int i = 0; i < 4; ++i) {
        if (kind == kinds[i]) {
            return true;
        }
    }
    return false;
}

std::string upperCopy(const std::string &text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 'a' + 'A');
        }
    }
    return out;
}

}  // namespace

bool queryBBox(const Canvas &canvas, int *minx, int *miny, int *maxx, int *maxy) {
    int left = -1;
    int top = -1;
    int right = -1;
    int bottom = -1;
    for (int y = 0; y < canvas.h; ++y) {
        for (int x = 0; x < canvas.w; ++x) {
            if (canvasGet(canvas, x, y) != 1) {
                continue;
            }
            if (left < 0 || x < left) {
                left = x;
            }
            if (top < 0) {
                top = y;
            }
            if (x > right) {
                right = x;
            }
            if (y > bottom) {
                bottom = y;
            }
        }
    }
    if (left < 0) {
        return false;
    }
    *minx = left;
    *miny = top;
    *maxx = right;
    *maxy = bottom;
    return true;
}

std::string bboxLine(const Canvas &canvas) {
    int minx = 0;
    int miny = 0;
    int maxx = 0;
    int maxy = 0;
    if (!queryBBox(canvas, &minx, &miny, &maxx, &maxy)) {
        return "BBOX NONE";
    }
    std::string text = "BBOX ";
    text += std::to_string(minx);
    text += " ";
    text += std::to_string(miny);
    text += " ";
    text += std::to_string(maxx);
    text += " ";
    text += std::to_string(maxy);
    return text;
}

std::string histLine(const Canvas &canvas) {
    std::vector<int> rows = rowCounts(canvas);
    std::string text = "HIST " + std::to_string(rows.size());
    for (std::size_t i = 0; i < rows.size(); ++i) {
        text += " ";
        text += std::to_string(rows[i]);
    }
    return text;
}

Reply opQuery(Engine &engine, const std::vector<std::string> &args) {
    if (!engine.live) {
        return makeReply(false, "ERR NO_CANVAS");
    }
    std::string kind = upperCopy(args[0]);
    if (!isKind(kind)) {
        return makeReply(false, "ERR BAD_QUERY");
    }
    if (kind == "RANK") {
        if (args.size() != 2) {
            return makeReply(false, "ERR BAD_ARGS");
        }
        long long depth = 0;
        if (!parseInt(args[1], &depth)) {
            return makeReply(false, "ERR BAD_ARGS");
        }
        if (!inRange(depth, 1, MAX_TOP)) {
            return makeReply(false, "ERR RANGE");
        }
        return makeReply(true, rankLine(engine.canvas, static_cast<int>(depth)));
    }
    if (args.size() != 1) {
        return makeReply(false, "ERR BAD_ARGS");
    }
    if (kind == "STATS") {
        return makeReply(true, statsLine(engine.canvas));
    }
    if (kind == "BBOX") {
        return makeReply(true, bboxLine(engine.canvas));
    }
    return makeReply(true, histLine(engine.canvas));
}

}  // namespace app
