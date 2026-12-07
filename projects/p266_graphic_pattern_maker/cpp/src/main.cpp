#include "app.hpp"

struct Engine {
    Canvas *canvas;
    PatternLibrary library;
    History history;

    Engine() : canvas(nullptr) {}

    ~Engine() {
        if (canvas != nullptr) {
            delete canvas;
            canvas = nullptr;
        }
    }

    std::vector<std::string> cmdInit(const std::vector<std::string> &tokens) {
        std::vector<std::string> out;
        if (tokens.size() != 3) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long width = 0;
        long long height = 0;
        if (!parseUnsigned(tokens[1], width) || !parseUnsigned(tokens[2], height)) {
            out.push_back("ERR ARGS");
            return out;
        }
        Canvas *next = makeCanvas(width, height);
        if (next == nullptr) {
            out.push_back("ERR INIT");
            return out;
        }
        if (canvas != nullptr) {
            delete canvas;
        }
        canvas = next;
        history.clear();
        out.push_back("OK");
        return out;
    }

    std::vector<std::string> cmdDef(const std::vector<std::string> &tokens) {
        std::vector<std::string> out;
        if (tokens.size() != 5) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long width = 0;
        long long height = 0;
        if (!parseUnsigned(tokens[2], width) || !parseUnsigned(tokens[3], height)) {
            out.push_back("ERR ARGS");
            return out;
        }
        int count = 0;
        if (width * height <= 1000000000LL) {
            count = static_cast<int>(width * height);
        } else {
            count = -1;
        }
        std::vector<int> cells;
        if (!parseCells(tokens[4], count, cells)) {
            out.push_back("ERR DEF");
            return out;
        }
        Pattern pattern;
        if (!makePattern(tokens[1], width, height, cells, pattern)) {
            out.push_back("ERR DEF");
            return out;
        }
        if (!library.add(pattern)) {
            out.push_back("ERR DEF");
            return out;
        }
        out.push_back("OK");
        return out;
    }

    std::vector<std::string> cmdApply(const std::vector<std::string> &tokens) {
        std::vector<std::string> out;
        if (tokens.size() != 7) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long nums[5];
        for (int i = 0; i < 5; i += 1) {
            if (!parseInteger(tokens[static_cast<size_t>(i + 2)], nums[i])) {
                out.push_back("ERR ARGS");
                return out;
            }
        }
        std::string err = applyPattern(canvas, library, history, tokens[1],
                                       nums[0], nums[1], nums[2], nums[3], nums[4]);
        if (!err.empty()) {
            out.push_back("ERR " + err);
            return out;
        }
        out.push_back("OK");
        return out;
    }

    std::vector<std::string> cmdFill(const std::vector<std::string> &tokens) {
        std::vector<std::string> out;
        if (tokens.size() != 6) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long nums[5];
        for (int i = 0; i < 5; i += 1) {
            if (!parseInteger(tokens[static_cast<size_t>(i + 1)], nums[i])) {
                out.push_back("ERR ARGS");
                return out;
            }
        }
        std::string err = fillRect(canvas, history, nums[0], nums[1], nums[2], nums[3], nums[4]);
        if (!err.empty()) {
            out.push_back("ERR " + err);
            return out;
        }
        out.push_back("OK");
        return out;
    }

    std::vector<std::string> cmdUndo(const std::vector<std::string> &tokens) {
        std::vector<std::string> out;
        if (tokens.size() != 2) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long steps = 0;
        if (!parseInteger(tokens[1], steps)) {
            out.push_back("ERR ARGS");
            return out;
        }
        std::string err = history.undo(canvas, steps);
        if (!err.empty()) {
            out.push_back("ERR " + err);
            return out;
        }
        out.push_back("OK");
        return out;
    }

    std::vector<std::string> cmdPix(const std::vector<std::string> &tokens) {
        std::vector<std::string> out;
        if (tokens.size() != 3) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long x = 0;
        long long y = 0;
        if (!parseInteger(tokens[1], x) || !parseInteger(tokens[2], y)) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (canvas == nullptr) {
            out.push_back("ERR NOINIT");
            return out;
        }
        int value = 0;
        if (!pixelValue(canvas, x, y, value)) {
            out.push_back("ERR BOUNDS");
            return out;
        }
        out.push_back(std::to_string(value));
        return out;
    }

    std::vector<std::string> cmdStats(const std::vector<std::string> &tokens) {
        if (tokens.size() != 1) {
            return std::vector<std::string>(1, "ERR ARGS");
        }
        return statsLines(canvas);
    }

    std::vector<std::string> dispatch(const std::vector<std::string> &tokens) {
        std::string name = tokens[0];
        if (name == "INIT") {
            return cmdInit(tokens);
        }
        if (name == "DEF") {
            return cmdDef(tokens);
        }
        if (name == "APPLY") {
            return cmdApply(tokens);
        }
        if (name == "FILL") {
            return cmdFill(tokens);
        }
        if (name == "UNDO") {
            return cmdUndo(tokens);
        }
        if (name == "PIX") {
            return cmdPix(tokens);
        }
        if (name == "STATS") {
            return cmdStats(tokens);
        }
        return std::vector<std::string>(1, "ERR CMD");
    }
};

int main() {
    Engine engine;
    std::string line;
    std::vector<std::string> output;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" || tokens[0] == "EOF") {
            break;
        }
        std::vector<std::string> produced = engine.dispatch(tokens);
        for (size_t i = 0; i < produced.size(); i += 1) {
            output.push_back(produced[i]);
        }
    }
    for (size_t i = 0; i < output.size(); i += 1) {
        std::cout << output[i] << "\n";
    }
    return 0;
}
