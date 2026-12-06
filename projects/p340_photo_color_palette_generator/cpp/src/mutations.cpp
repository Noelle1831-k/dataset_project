#include "app.hpp"

static bool resolveTarget(Store &state, const std::vector<std::string> &args, Image *&image,
                          int &x0, int &y0, int &x1, int &y1, std::string &error) {
    if (args.size() != 6) {
        error = "ERR SYNTAX";
        return false;
    }
    std::string ident;
    if (!parseId(args[0], ident)) {
        error = "ERR ARG";
        return false;
    }
    image = findImage(state, ident);
    if (image == NULL) {
        error = "ERR ID";
        return false;
    }
    long long coords[4];
    for (int pos = 1; pos <= 4; pos += 1) {
        if (!parseIntStrict(args[static_cast<size_t>(pos)], coords[pos - 1])) {
            error = "ERR ARG";
            return false;
        }
    }
    if (coords[0] > 1000000000LL || coords[2] > 1000000000LL ||
        coords[1] > 1000000000LL || coords[3] > 1000000000LL) {
        error = "ERR RANGE";
        return false;
    }
    x0 = static_cast<int>(coords[0]);
    y0 = static_cast<int>(coords[1]);
    x1 = static_cast<int>(coords[2]);
    y1 = static_cast<int>(coords[3]);
    if (!validRect(*image, x0, y0, x1, y1)) {
        error = "ERR RANGE";
        return false;
    }
    return true;
}

std::vector<std::string> cmdImg(Store &state, const std::vector<std::string> &args) {
    std::vector<std::string> result;
    if (args.size() != 3) {
        result.push_back("ERR SYNTAX");
        return result;
    }
    std::string ident;
    if (!parseId(args[0], ident)) {
        result.push_back("ERR ARG");
        return result;
    }
    long long width = 0;
    long long height = 0;
    if (!parseIntStrict(args[1], width) || !parseIntStrict(args[2], height)) {
        result.push_back("ERR ARG");
        return result;
    }
    if (width < 1 || height < 1 || width > MAX_DIM || height > MAX_DIM) {
        result.push_back("ERR RANGE");
        return result;
    }
    if (width * height > MAX_PIXELS) {
        result.push_back("ERR RANGE");
        return result;
    }
    if (hasImage(state, ident)) {
        result.push_back("ERR DUP");
        return result;
    }
    createImage(state, ident, static_cast<int>(width), static_cast<int>(height));
    recordEntry(state, "IMG", ident, std::vector<int>(), std::vector<int>());
    result.push_back("OK IMG " + ident + " " + std::to_string(width) + " " + std::to_string(height));
    return result;
}

std::vector<std::string> cmdSet(Store &state, const std::vector<std::string> &args) {
    std::vector<std::string> result;
    Image *image = NULL;
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    std::string error;
    if (!resolveTarget(state, args, image, x0, y0, x1, y1, error)) {
        result.push_back(error);
        return result;
    }
    int color = 0;
    if (!parseHexColor(args[5], color)) {
        result.push_back("ERR ARG");
        return result;
    }
    std::vector<int> indices = rectCells(*image, x0, y0, x1, y1);
    std::vector<int> oldValues;
    oldValues.reserve(indices.size());
    for (size_t i = 0; i < indices.size(); i += 1) {
        int pos = indices[i];
        oldValues.push_back(image->cells[pos]);
        image->cells[pos] = color;
    }
    recordEntry(state, "SET", image->ident, indices, oldValues);
    result.push_back("OK SET " + image->ident + " " + std::to_string(indices.size()));
    return result;
}

std::vector<std::string> cmdShade(Store &state, const std::vector<std::string> &args) {
    std::vector<std::string> result;
    Image *image = NULL;
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    std::string error;
    if (!resolveTarget(state, args, image, x0, y0, x1, y1, error)) {
        result.push_back(error);
        return result;
    }
    long long percent = 0;
    if (!parseScalar(args[5], 0, 200, percent)) {
        result.push_back("ERR ARG");
        return result;
    }
    std::vector<int> indices = rectCells(*image, x0, y0, x1, y1);
    std::vector<int> oldValues;
    oldValues.reserve(indices.size());
    int touched = 0;
    for (size_t i = 0; i < indices.size(); i += 1) {
        int pos = indices[i];
        int value = image->cells[pos];
        oldValues.push_back(value);
        if (value == UNSET) {
            continue;
        }
        int red = static_cast<int>(channelOf(value, 16) * percent / 100);
        int green = static_cast<int>(channelOf(value, 8) * percent / 100);
        int blue = static_cast<int>(channelOf(value, 0) * percent / 100);
        if (red > 255) {
            red = 255;
        }
        if (green > 255) {
            green = 255;
        }
        if (blue > 255) {
            blue = 255;
        }
        image->cells[pos] = packColor(red, green, blue);
        touched += 1;
    }
    if (touched > 0) {
        recordEntry(state, "SHADE", image->ident, indices, oldValues);
    }
    result.push_back("OK SHADE " + image->ident + " " + std::to_string(touched));
    return result;
}

std::vector<std::string> cmdUndo(Store &state, const std::vector<std::string> &args) {
    std::vector<std::string> result;
    if (!args.empty()) {
        result.push_back("ERR SYNTAX");
        return result;
    }
    std::string kind;
    std::string ident;
    int restored = 0;
    if (!applyUndo(state, kind, ident, restored)) {
        result.push_back("ERR EMPTY");
        return result;
    }
    if (kind == "IMG") {
        result.push_back("OK UNDO IMG " + ident);
    } else {
        result.push_back("OK UNDO " + kind + " " + std::to_string(restored));
    }
    return result;
}
