#include "common.hpp"
using namespace std;
using namespace engine;

bool OperationEngine::fail(vector<string> &out, const string &code) {
    mutated_ = false;
    out.clear();
    out.push_back("ERR " + code);
    return false;
}

bool OperationEngine::done(vector<string> &out, const vector<string> &lines) {
    mutated_ = true;
    out = lines;
    return true;
}

bool OperationEngine::register_photo(const vector<string> &args, vector<string> &out) {
    mutated_ = false;
    if (args.size() != 4 || !lex_valid_id(args[0])) return fail(out, "BAD_ARGS");
    i64 width = 0, height = 0;
    Frame frame = Frame::None;
    if (!lex_parse_int(args[1], 1, 4000, width) || !lex_parse_int(args[2], 1, 4000, height)
        || !lex_frame(args[3], frame)) return fail(out, "BAD_ARGS");
    if (registry_.find(args[0]) != nullptr) return fail(out, "DUP_ID");
    if (static_cast<int>(registry_.count()) >= MAX_ITEMS) return fail(out, "CAPACITY");
    Photo photo;
    photo.id = args[0];
    photo.native_w = width;
    photo.native_h = height;
    photo.frame = frame;
    registry_.add(photo);
    string line = "OK REGISTER id=" + photo.id + " native=" + to_string(width) + "x"
        + to_string(height) + " frame=" + frame_name(frame);
    return done(out, {line});
}

bool OperationEngine::place(const vector<string> &args, vector<string> &out) {
    mutated_ = false;
    if (args.size() != 5 || !lex_valid_id(args[0])) return fail(out, "BAD_ARGS");
    Photo *photo = registry_.find(args[0]);
    if (photo == nullptr) return fail(out, "NOT_FOUND");
    if (photo->placed) return fail(out, "ALREADY_PLACED");
    i64 x = 0, y = 0, scale = 0, layer = 0;
    if (!lex_parse_int(args[1], -12000, 12000, x) || !lex_parse_int(args[2], -12000, 12000, y)
        || !lex_parse_int(args[3], 1000, 20000, scale) || !lex_parse_int(args[4], 0, 9, layer)) {
        return fail(out, "BAD_ARGS");
    }
    photo->x = x;
    photo->y = y;
    photo->scale_bp = scale;
    photo->layer = layer;
    photo->placed = true;
    Dims dims = outer_dims(*photo);
    string line = "OK PLACE id=" + photo->id + " outer=" + to_string(dims.width) + "x"
        + to_string(dims.height) + " area=" + to_string(visible_area(*photo))
        + " layer=" + to_string(layer);
    return done(out, {line});
}

bool OperationEngine::update(const vector<string> &args, vector<string> &out) {
    mutated_ = false;
    if (args.size() < 2 || args.size() > 7 || !lex_valid_id(args[0])) return fail(out, "BAD_ARGS");
    struct Change { string key; i64 number; Frame frame; bool is_frame; };
    vector<Change> changes;
    for (size_t i = 1; i < args.size(); ++i) {
        string key, raw;
        if (!lex_field(args[i], key, raw)) return fail(out, "BAD_ARGS");
        if (key != "frame" && key != "scale" && key != "layer"
            && key != "x" && key != "y" && key != "rotation") return fail(out, "BAD_ARGS");
        for (const Change &old : changes) if (old.key == key) return fail(out, "BAD_ARGS");
        Change change{key, 0, Frame::None, false};
        if (key == "frame") {
            if (!lex_frame(raw, change.frame)) return fail(out, "BAD_ARGS");
            change.is_frame = true;
        } else if (key == "scale") {
            if (!lex_parse_int(raw, 1000, 20000, change.number)) return fail(out, "BAD_ARGS");
        } else if (key == "layer") {
            if (!lex_parse_int(raw, 0, 9, change.number)) return fail(out, "BAD_ARGS");
        } else if (key == "rotation") {
            if (!lex_parse_int(raw, 0, 270, change.number)) return fail(out, "BAD_ARGS");
            if (change.number != 0 && change.number != 90 && change.number != 180
                && change.number != 270) return fail(out, "BAD_ARGS");
        } else if (!lex_parse_int(raw, -12000, 12000, change.number)) return fail(out, "BAD_ARGS");
        changes.push_back(change);
    }
    Photo *photo = registry_.find(args[0]);
    if (photo == nullptr) return fail(out, "NOT_FOUND");
    if (!photo->placed) {
        for (const Change &change : changes) if (change.key != "frame") return fail(out, "NOT_PLACED");
    }
    Photo staged = *photo;
    for (const Change &change : changes) {
        if (change.key == "frame") staged.frame = change.frame;
        else if (change.key == "scale") staged.scale_bp = change.number;
        else if (change.key == "layer") staged.layer = change.number;
        else if (change.key == "rotation") staged.rotation = change.number;
        else if (change.key == "x") staged.x = change.number;
        else staged.y = change.number;
    }
    *photo = staged;
    Dims dims = outer_dims(*photo);
    string line = "OK UPDATE id=" + photo->id + " frame=" + frame_name(photo->frame)
        + " scale=" + to_string(photo->scale_bp) + " layer=" + to_string(photo->layer)
        + " x=" + to_string(photo->x) + " y=" + to_string(photo->y)
        + " rot=" + to_string(photo->rotation) + " outer=" + to_string(dims.width) + "x"
        + to_string(dims.height) + " area=" + to_string(visible_area(*photo));
    return done(out, {line});
}

bool OperationEngine::remove_photo(const vector<string> &args, vector<string> &out) {
    mutated_ = false;
    if (args.size() != 1 || !lex_valid_id(args[0])) return fail(out, "BAD_ARGS");
    if (!registry_.remove(args[0])) return fail(out, "NOT_FOUND");
    return done(out, {"OK REMOVE id=" + args[0]});
}
