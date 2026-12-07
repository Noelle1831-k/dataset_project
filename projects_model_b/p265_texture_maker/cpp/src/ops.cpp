#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry* reg, JournalLog* log) : registry(reg), journal(log) {}

vector<string> OperationEngine::create(const vector<string>& args) {
    string ident = decodeId(args[0]);
    int width = static_cast<int>(toInt(args[1], 1, 64));
    int height = static_cast<int>(toInt(args[2], 1, 64));
    i64 seed = toInt(args[3], 0, 2147483647);
    Texture texture = createTexture(ident, width, height, seed);
    if (!registry->add(std::move(texture))) throw ProtocolError{Status::Exists};
    return {"OK CREATE " + ident + " " + to_string(width) + " " + to_string(height)};
}

vector<string> OperationEngine::brush(const vector<string>& args) {
    Texture* texture = registry->get(decodeId(args[0]));
    int x = static_cast<int>(toInt(args[1], 0, texture->width - 1));
    int y = static_cast<int>(toInt(args[2], 0, texture->height - 1));
    int radius = static_cast<int>(toInt(args[3], 0, 16));
    int value = static_cast<int>(toInt(args[4], 0, 255));
    string mode = args[5];
    transform(mode.begin(), mode.end(), mode.begin(), [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (mode != "SET" && mode != "ADD" && mode != "SUB" && mode != "MAX") throw ProtocolError{Status::Mode};
    journal->record(*texture, "BRUSH");
    int changed = 0;
    for (int py = max(0, y - radius); py < min(texture->height, y + radius + 1); ++py) {
        for (int px = max(0, x - radius); px < min(texture->width, x + radius + 1); ++px) {
            if ((px - x) * (px - x) + (py - y) * (py - y) > radius * radius) continue;
            int old = texture->pixel(px, py);
            int next = value;
            if (mode == "ADD") next = clamp8(old + value);
            else if (mode == "SUB") next = clamp8(old - value);
            else if (mode == "MAX") next = max(old, value);
            if (next != old) {
                texture->store(px, py, next);
                ++changed;
            }
        }
    }
    ++texture->revision;
    vector<string> out;
    out.push_back("OK BRUSH " + texture->ident + " " + to_string(changed) + " " + to_string(checksum(*texture)));
    return out;
}

vector<string> OperationEngine::noise(const vector<string>& args) {
    Texture* texture = registry->get(decodeId(args[0]));
    int scale = static_cast<int>(toInt(args[1], 1, 32));
    int intensity = static_cast<int>(toInt(args[2], 0, 128));
    int bias = static_cast<int>(toInt(args[3], -64, 64));
    journal->record(*texture, "NOISE");
    int span = 2 * intensity + 1;
    int changed = 0;
    for (int y = 0; y < texture->height; ++y) {
        for (int x = 0; x < texture->width; ++x) {
            i64 cell = hash32(x / scale, y / scale, texture->seed, 11);
            i64 delta = cell % span - intensity + bias;
            int old = texture->pixel(x, y);
            int next = clamp8(old + delta);
            if (next != old) {
                texture->store(x, y, next);
                ++changed;
            }
        }
    }
    ++texture->revision;
    int minimum = 255;
    int maximum = 0;
    for (int value : texture->grid) {
        minimum = min(minimum, value);
        maximum = max(maximum, value);
    }
    return {"OK NOISE " + texture->ident + " " + to_string(changed) + " " + to_string(minimum) + " " + to_string(maximum)};
}

vector<string> OperationEngine::blend(const vector<string>& args) {
    Texture* target = registry->get(decodeId(args[0]));
    Texture* source = registry->get(decodeId(args[1]));
    string mode = args[2];
    transform(mode.begin(), mode.end(), mode.begin(), [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    int weight = static_cast<int>(toInt(args[3], 0, 100));
    if (mode != "MIX" && mode != "ADD" && mode != "MUL" && mode != "DIFF") throw ProtocolError{Status::Mode};
    if (target->width != source->width || target->height != source->height) throw ProtocolError{Status::State};
    journal->record(*target, "BLEND");
    for (int y = 0; y < target->height; ++y) {
        for (int x = 0; x < target->width; ++x) {
            int a = target->pixel(x, y);
            int b = source->pixel(x, y);
            int next = std::abs(a - b);
            if (mode == "MIX") next = static_cast<int>((a * weight + b * (100 - weight)) / 100);
            else if (mode == "ADD") next = min(255, a + b);
            else if (mode == "MUL") next = (a * b) / 255;
            target->store(x, y, next);
        }
    }
    ++target->revision;
    return {"OK BLEND " + target->ident + " " + mode + " " + to_string(checksum(*target))};
}

vector<string> OperationEngine::rollback(const vector<string>& args) {
    Texture* texture = registry->get(decodeId(args[0]));
    int steps = static_cast<int>(toInt(args[1], 1, 100));
    journal->restore(*texture, steps);
    return {"OK ROLLBACK " + texture->ident + " " + to_string(steps) + " " + to_string(checksum(*texture))};
}
