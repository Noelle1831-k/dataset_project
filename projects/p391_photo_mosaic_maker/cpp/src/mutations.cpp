#include "app.hpp"

int applyStyle(int color, int style) {
    if (style == 1) {
        return 255 - color;
    }
    if (style == 2) {
        return color / 2;
    }
    return color;
}

std::vector<std::string> commandCanvas(Engine &state, const std::vector<std::string> &args) {
    if (args.size() != 2 && args.size() != 3) {
        return {"ERR SYNTAX"};
    }
    IntResult width = parseInteger(args[0], 1, MAX_SIDE);
    if (!width.ok) {
        return {"ERR " + width.error};
    }
    IntResult height = parseInteger(args[1], 1, MAX_SIDE);
    if (!height.ok) {
        return {"ERR " + height.error};
    }
    int style = 0;
    if (args.size() == 3) {
        IntResult parsed = parseStyle(args[2]);
        if (!parsed.ok) {
            return {"ERR " + parsed.error};
        }
        style = parsed.value;
    }
    state.reset(width.value, height.value, style);
    return {"OK CANVAS " + std::to_string(width.value) + " " + std::to_string(height.value) + " " + std::to_string(style)};
}

std::vector<std::string> commandTile(Engine &state, const std::vector<std::string> &args) {
    if (!state.hasCanvas()) {
        return {"ERR NO_CANVAS"};
    }
    if (args.size() != 5) {
        return {"ERR SYNTAX"};
    }
    if (!parseIdentifier(args[0])) {
        return {"ERR BAD_ID"};
    }
    IntResult color = parseInteger(args[1], 0, 255);
    if (!color.ok) {
        return {"ERR " + color.error};
    }
    IntResult width = parseInteger(args[2], 1, 32);
    if (!width.ok) {
        return {"ERR " + width.error};
    }
    IntResult height = parseInteger(args[3], 1, 32);
    if (!height.ok) {
        return {"ERR " + height.error};
    }
    IntResult focus = parseInteger(args[4], 0, 100);
    if (!focus.ok) {
        return {"ERR " + focus.error};
    }
    Canvas &canvas = state.getCanvas();
    std::string tid = args[0];
    std::map<std::string, int>::iterator found = canvas.tileIndex.find(tid);
    std::string status = "UPDATED";
    if (found == canvas.tileIndex.end()) {
        canvas.tiles.push_back(Tile{tid, color.value, width.value, height.value, focus.value});
        canvas.tileIndex[tid] = static_cast<int>(canvas.tiles.size());
        status = "CREATED";
    } else {
        Tile &tile = canvas.tiles[static_cast<std::size_t>(found->second - 1)];
        tile.color = color.value;
        tile.width = width.value;
        tile.height = height.value;
        tile.focus = focus.value;
    }
    return {"OK TILE " + tid + " " + status};
}

std::vector<std::string> commandPlace(Engine &state, const std::vector<std::string> &args) {
    if (!state.hasCanvas()) {
        return {"ERR NO_CANVAS"};
    }
    if (args.size() != 4) {
        return {"ERR SYNTAX"};
    }
    if (!parseIdentifier(args[0])) {
        return {"ERR BAD_ID"};
    }
    Canvas &canvas = state.getCanvas();
    std::map<std::string, int>::iterator found = canvas.tileIndex.find(args[0]);
    if (found == canvas.tileIndex.end()) {
        return {"ERR UNKNOWN_TILE"};
    }
    IntResult x = parseInteger(args[1], -500, 500);
    if (!x.ok) {
        return {"ERR " + x.error};
    }
    IntResult y = parseInteger(args[2], -500, 500);
    if (!y.ok) {
        return {"ERR " + y.error};
    }
    IntResult scale = parseInteger(args[3], 25, 400);
    if (!scale.ok) {
        return {"ERR " + scale.error};
    }
    Tile &tile = canvas.tiles[static_cast<std::size_t>(found->second - 1)];
    int spanX = parseScaledSpan(tile.width, scale.value);
    int spanY = parseScaledSpan(tile.height, scale.value);
    int x1 = 0;
    int x2 = 0;
    int y1 = 0;
    int y2 = 0;
    if (!clipInterval(x.value, spanX, canvas.width, x1, x2) ||
        !clipInterval(y.value, spanY, canvas.height, y1, y2)) {
        return {"ERR OUT_OF_CANVAS"};
    }
    pushSnapshot(canvas);
    int owner = found->second;
    int color = applyStyle(tile.color, canvas.style);
    for (int row = y1; row <= y2; row += 1) {
        for (int col = x1; col <= x2; col += 1) {
            canvas.colors[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = color;
            canvas.owners[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = owner;
        }
    }
    int area = (x2 - x1 + 1) * (y2 - y1 + 1);
    return {"OK PLACE " + args[0] + " " + std::to_string(area) + " " + std::to_string(x1) +
        " " + std::to_string(y1) + " " + std::to_string(x2) + " " + std::to_string(y2)};
}

std::vector<std::string> commandErase(Engine &state, const std::vector<std::string> &args) {
    if (!state.hasCanvas()) {
        return {"ERR NO_CANVAS"};
    }
    if (args.size() != 4) {
        return {"ERR SYNTAX"};
    }
    std::vector<int> values;
    for (std::size_t index = 0; index < args.size(); index += 1) {
        IntResult parsed = parseInteger(args[index], 0, MAX_SIDE - 1);
        if (!parsed.ok) {
            return {"ERR " + parsed.error};
        }
        values.push_back(parsed.value);
    }
    int x1 = values[0];
    int y1 = values[1];
    int x2 = values[2];
    int y2 = values[3];
    if (x1 > x2 || y1 > y2) {
        return {"ERR BAD_RECT"};
    }
    Canvas &canvas = state.getCanvas();
    if (!canvas.inBounds(x2, y2)) {
        return {"ERR OUT_OF_CANVAS"};
    }
    int changed = 0;
    for (int row = y1; row <= y2; row += 1) {
        for (int col = x1; col <= x2; col += 1) {
            if (canvas.owners[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] != 0 ||
                canvas.colors[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] != 0) {
                changed += 1;
            }
        }
    }
    if (changed > 0) {
        pushSnapshot(canvas);
        for (int row = y1; row <= y2; row += 1) {
            for (int col = x1; col <= x2; col += 1) {
                canvas.colors[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = 0;
                canvas.owners[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = 0;
            }
        }
    }
    return {"OK ERASE " + std::to_string(changed)};
}
