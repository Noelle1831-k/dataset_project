#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {
const i64 kLowOpacity = 2500;
const i64 kHighOpacity = 7500;
const i64 kOversizeLimit = 256;
const i64 kMaxSize = 512;
const i64 kMaxOpacity = 10000;
const vector<string> kBrushes = {"AIRBRUSH", "CHALK", "INK", "MARKER", "PENCIL"};
const vector<string> kBlends = {"MULTIPLY", "NORMAL", "OVERLAY", "SCREEN"};
const vector<string> kSorts = {"id_asc", "opacity_desc", "recent", "size_asc"};
}  // namespace

const vector<string>& engine::brushes() { return kBrushes; }
const vector<string>& engine::blends() { return kBlends; }
const vector<string>& engine::sorts() { return kSorts; }

const char* engine::status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "ERR BAD_SYNTAX";
        case Status::BadValue: return "ERR BAD_VALUE";
        case Status::BadKey: return "ERR BAD_KEY";
        case Status::Duplicate: return "ERR DUPLICATE";
        case Status::NotFound: return "ERR NOT_FOUND";
        case Status::Unknown: return "ERR UNKNOWN_CMD";
        case Status::Empty: return "";
        case Status::Ok: return "";
    }
    return "ERR BAD_VALUE";
}

bool engine::valid_identifier(const string& text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        unsigned char raw = static_cast<unsigned char>(ch);
        if (!(isalnum(raw) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

Status engine::build_stroke(const string& ident, const string& brush,
                            i64 size, i64 opacity, const string& blend,
                            i64 sequence, Stroke& out) {
    if (!valid_identifier(ident)) {
        return Status::BadValue;
    }
    bool knownBrush = false;
    bool knownBlend = false;
    for (const string& item : kBrushes) {
        knownBrush = knownBrush || item == brush;
    }
    for (const string& item : kBlends) {
        knownBlend = knownBlend || item == blend;
    }
    if (!knownBrush || !knownBlend) {
        return Status::BadValue;
    }
    if (size < 1 || size > kMaxSize || opacity < 0 || opacity > kMaxOpacity) {
        return Status::BadValue;
    }
    out.ident = ident;
    out.brush = brush;
    out.size = size;
    out.opacity = opacity;
    out.blend = blend;
    out.sequence = sequence;
    return Status::Ok;
}

Stroke engine::clone_stroke(const Stroke& row) {
    return row;
}

bool engine::is_low(i64 opacity) { return opacity < kLowOpacity; }
bool engine::is_high(i64 opacity) { return opacity >= kHighOpacity; }
bool engine::is_oversize(i64 size) { return size > kOversizeLimit; }
