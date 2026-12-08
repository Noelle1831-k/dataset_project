#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const vector<string> &field_order() {
    static const vector<string> order = {"seed", "scale", "octaves", "contrast", "blend", "tiling"};
    return order;
}

bool is_int_field(const string &name) {
    return name == "seed" || name == "scale" || name == "octaves" || name == "contrast";
}

}  // namespace

string Texture::render_key() const {
    return "id=" + tid + " blend=" + blend + " tiling=" + tiling + " scale=" + to_string(scale)
        + " octaves=" + to_string(octaves) + " contrast=" + to_string(contrast)
        + " seed=" + to_string(seed);
}

i64 Texture::value_of(const string &name) const {
    if (name == "contrast") {
        return contrast;
    }
    if (name == "scale") {
        return scale;
    }
    if (name == "octaves") {
        return octaves;
    }
    if (name == "seed") {
        return seed;
    }
    return 0;
}

Status check_invariants(const Texture &tex) {
    if (tex.tid.size() < 1 || tex.tid.size() > 24) {
        return Status::BadArg;
    }
    if (!in_bounds("seed", tex.seed) || !in_bounds("scale", tex.scale)
        || !in_bounds("octaves", tex.octaves) || !in_bounds("contrast", tex.contrast)) {
        return Status::Bounds;
    }
    if (tex.blend != "NORMAL" && tex.blend != "ADD" && tex.blend != "MULTIPLY"
        && tex.blend != "OVERLAY") {
        return Status::BadArg;
    }
    if (tex.tiling != "CLAMP" && tex.tiling != "SEAMLESS") {
        return Status::BadArg;
    }
    return Status::Ok;
}

Status build_texture(const string &tid, const map<string, string> &fields, Texture &out) {
    Texture tex;
    tex.tid = tid;
    for (const string &key : field_order()) {
        auto entry = fields.find(key);
        if (entry == fields.end()) {
            continue;
        }
        if (is_int_field(key)) {
            i64 value = 0;
            Status status = decode_int(key, entry->second, value);
            if (status != Status::Ok) {
                return status;
            }
            if (key == "seed") {
                tex.seed = value;
            } else if (key == "scale") {
                tex.scale = value;
            } else if (key == "octaves") {
                tex.octaves = value;
            } else {
                tex.contrast = value;
            }
        } else {
            string value;
            Status status = decode_mode(key, entry->second, value);
            if (status != Status::Ok) {
                return status;
            }
            if (key == "blend") {
                tex.blend = value;
            } else {
                tex.tiling = value;
            }
        }
    }
    Status status = check_invariants(tex);
    if (status == Status::Ok) {
        out = tex;
    }
    return status;
}

Status apply_fields(const Texture &base, const map<string, string> &fields, Texture &out) {
    Texture tex = base;
    for (const string &key : field_order()) {
        auto entry = fields.find(key);
        if (entry == fields.end()) {
            continue;
        }
        if (is_int_field(key)) {
            i64 value = 0;
            Status status = decode_int(key, entry->second, value);
            if (status != Status::Ok) {
                return status;
            }
            if (key == "seed") {
                tex.seed = value;
            } else if (key == "scale") {
                tex.scale = value;
            } else if (key == "octaves") {
                tex.octaves = value;
            } else {
                tex.contrast = value;
            }
        } else {
            string value;
            Status status = decode_mode(key, entry->second, value);
            if (status != Status::Ok) {
                return status;
            }
            if (key == "blend") {
                tex.blend = value;
            } else {
                tex.tiling = value;
            }
        }
    }
    Status status = check_invariants(tex);
    if (status == Status::Ok) {
        out = tex;
    }
    return status;
}

}  // namespace engine
