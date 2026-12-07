#include "common.hpp"
#include <sstream>

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::finish(Image& image, const string& operation, i64 first,
                               i64 second) {
    stamp(image, operation, first, second);
    ostringstream output;
    output << "OK EDIT id=" << image.id << " rev=" << image.revision
           << " op=" << operation << " w=" << image.width
           << " h=" << image.height;
    return output.str();
}

string OperationEngine::create(const vector<string>& tokens) {
    if (tokens.size() != 5) return "ERR SYNTAX";
    const string& id = tokens[1];
    if (!validId(id)) return "ERR ID";
    i64 width = 0;
    i64 height = 0;
    i64 background = 0;
    if (!parseInteger(tokens[2], width) || !parseInteger(tokens[3], height) ||
        !parseInteger(tokens[4], background)) {
        return "ERR TYPE";
    }
    if (!inRange(width, 1, MAX_DIM) || !inRange(height, 1, MAX_DIM)) {
        return "ERR RANGE";
    }
    if (!inRange(background, 0, 255)) return "ERR RANGE";
    if (registry_.contains(id)) return "ERR EXISTS";
    registry_.create(newImage(id, width, height, background));
    ostringstream output;
    output << "OK NEW id=" << id << " rev=0 w=" << width << " h=" << height
           << " bg=" << background;
    return output.str();
}

string OperationEngine::crop(Image& image, const vector<string>& tokens) {
    if (tokens.size() != 5) return "ERR SYNTAX";
    i64 width = 0;
    i64 height = 0;
    if (!parseInteger(tokens[3], width) || !parseInteger(tokens[4], height)) {
        return "ERR TYPE";
    }
    if (!inRange(width, 1, image.width) || !inRange(height, 1, image.height)) {
        return "ERR STATE";
    }
    journal_.record(image);
    image.width = width;
    image.height = height;
    return finish(image, "CROP", width, height);
}

string OperationEngine::resize(Image& image, const vector<string>& tokens) {
    if (tokens.size() != 5) return "ERR SYNTAX";
    i64 width = 0;
    i64 height = 0;
    if (!parseInteger(tokens[3], width) || !parseInteger(tokens[4], height)) {
        return "ERR TYPE";
    }
    if (!inRange(width, 1, MAX_DIM) || !inRange(height, 1, MAX_DIM)) {
        return "ERR RANGE";
    }
    journal_.record(image);
    image.width = width;
    image.height = height;
    return finish(image, "RESIZE", width, height);
}

string OperationEngine::rotate(Image& image, const vector<string>& tokens) {
    if (tokens.size() != 4) return "ERR SYNTAX";
    i64 degrees = 0;
    if (!parseInteger(tokens[3], degrees)) return "ERR TYPE";
    if (degrees != 0 && degrees != 90 && degrees != 180 && degrees != 270) {
        return "ERR STATE";
    }
    journal_.record(image);
    if (degrees == 90 || degrees == 270) {
        i64 oldWidth = image.width;
        image.width = image.height;
        image.height = oldWidth;
    }
    image.rotation = (image.rotation + degrees) % 360;
    return finish(image, "ROTATE", degrees, 0);
}

string OperationEngine::tone(Image& image, const vector<string>& tokens,
                             const string& operation) {
    if (tokens.size() != 4) return "ERR SYNTAX";
    i64 delta = 0;
    if (!parseInteger(tokens[3], delta)) return "ERR TYPE";
    if (!inRange(delta, -100, 100)) return "ERR RANGE";
    journal_.record(image);
    if (operation == "BRIGHT") {
        image.bright = max(-100LL, min(100LL, image.bright + delta));
    } else {
        image.contrast = max(-100LL, min(100LL, image.contrast + delta));
    }
    return finish(image, operation, delta, 0);
}

string OperationEngine::filter(Image& image, const vector<string>& tokens) {
    if (tokens.size() != 4) return "ERR SYNTAX";
    string name = upperText(tokens[3]);
    if (!validFilter(name)) return "ERR ARG";
    journal_.record(image);
    image.filterName = name;
    return finish(image, "FILTER", filterCode(name), 0);
}

string OperationEngine::text(Image& image, const vector<string>& tokens) {
    if (tokens.size() != 6) return "ERR SYNTAX";
    i64 x = 0;
    i64 y = 0;
    i64 length = 0;
    if (!parseInteger(tokens[3], x) || !parseInteger(tokens[4], y) ||
        !parseInteger(tokens[5], length)) {
        return "ERR TYPE";
    }
    if (!inRange(length, 1, 64)) return "ERR RANGE";
    if (!inRange(x, 0, image.width - 1) || !inRange(y, 0, image.height - 1)) {
        return "ERR STATE";
    }
    if (image.texts >= MAX_TEXT) return "ERR LIMIT";
    journal_.record(image);
    image.texts += 1;
    image.textlen += length;
    return finish(image, "TEXT", x, length);
}

string OperationEngine::shape(Image& image, const vector<string>& tokens) {
    if (tokens.size() != 5) return "ERR SYNTAX";
    string kind = upperText(tokens[3]);
    i64 size = 0;
    if (!parseInteger(tokens[4], size)) return "ERR TYPE";
    if (!validShape(kind)) return "ERR ARG";
    if (!inRange(size, 1, 512)) return "ERR RANGE";
    if (image.shapes >= MAX_SHAPES) return "ERR LIMIT";
    journal_.record(image);
    image.shapes += 1;
    image.area += size * size;
    return finish(image, "SHAPE", size, size);
}

string OperationEngine::edit(const vector<string>& tokens) {
    if (tokens.size() < 4) return "ERR SYNTAX";
    const string& id = tokens[1];
    string operation = upperText(tokens[2]);
    if (!validId(id)) return "ERR ID";
    Image* image = registry_.getMutable(id);
    if (image == nullptr) return "ERR NOT_FOUND";
    if (!image->active) return "ERR STATE";
    if (operation == "CROP") return crop(*image, tokens);
    if (operation == "RESIZE") return resize(*image, tokens);
    if (operation == "ROTATE") return rotate(*image, tokens);
    if (operation == "BRIGHT") return tone(*image, tokens, "BRIGHT");
    if (operation == "CONTRAST") return tone(*image, tokens, "CONTRAST");
    if (operation == "FILTER") return filter(*image, tokens);
    if (operation == "TEXT") return text(*image, tokens);
    if (operation == "SHAPE") return shape(*image, tokens);
    return "ERR ARG";
}

string OperationEngine::remove(const vector<string>& tokens) {
    if (tokens.size() != 2) return "ERR SYNTAX";
    const string& id = tokens[1];
    if (!validId(id)) return "ERR ID";
    Image* image = registry_.getMutable(id);
    if (image == nullptr) return "ERR NOT_FOUND";
    if (!image->active) return "ERR STATE";
    journal_.record(*image);
    image->active = false;
    ostringstream output;
    output << "OK REMOVE id=" << id << " rev=" << image->revision;
    return output.str();
}

string OperationEngine::undo(const vector<string>& tokens) {
    if (tokens.size() != 2 && tokens.size() != 3) return "ERR SYNTAX";
    const string& id = tokens[1];
    if (!validId(id)) return "ERR ID";
    if (!registry_.contains(id)) return "ERR NOT_FOUND";
    i64 steps = 1;
    if (tokens.size() == 3 && !parseInteger(tokens[2], steps)) return "ERR TYPE";
    if (!inRange(steps, 1, 100)) return "ERR RANGE";
    string error = journal_.rewind(registry_, id, steps);
    if (!error.empty()) return "ERR " + error;
    const Image* image = registry_.get(id);
    ostringstream output;
    output << "OK UNDO id=" << id << " rev=" << image->revision
           << " steps=" << steps << " state=" << stateName(*image);
    return output.str();
}

}  // namespace engine
