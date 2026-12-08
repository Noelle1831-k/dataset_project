#include "common.hpp"

using namespace std;

namespace engine {

i64 Frame::area() const {
    return width * height;
}

string Frame::record() const {
    string joined;
    for (size_t index = 0; index < tags.size(); ++index) {
        if (index != 0) joined += ",";
        joined += tags[index];
    }
    return "FRAME id=" + id + " name=" + name + " theme=" + theme +
        " width=" + to_string(width) + " height=" + to_string(height) +
        " rating=" + to_string(rating) + " status=" + status + " tags=" + joined;
}

vector<string> make_tags(const string &raw) {
    if (raw.empty()) return {};
    vector<string> tags;
    size_t start = 0;
    while (true) {
        size_t comma = raw.find(',', start);
        string part = raw.substr(start, comma == string::npos ? string::npos : comma - start);
        string tag = decode_token(part, 12);
        if (find(tags.begin(), tags.end(), tag) == tags.end()) tags.push_back(tag);
        if (comma == string::npos) break;
        start = comma + 1;
        if (tags.size() > 8) throw ParseError(Status::BadArg);
    }
    if (tags.size() > 8) throw ParseError(Status::BadArg);
    sort(tags.begin(), tags.end());
    return tags;
}

Frame build_frame(const Pairs &pairs) {
    for (const string &field : {"id", "name", "theme", "width", "height", "rating"}) {
        if (pairs.count(field) == 0) throw ParseError(Status::BadArg);
    }
    for (const auto &entry : pairs) {
        const string &key = entry.first;
        if (key != "status" && key != "tags" &&
            key != "id" && key != "name" && key != "theme" &&
            key != "width" && key != "height" && key != "rating") {
            throw ParseError(Status::BadArg);
        }
    }
    string frame_status = pairs.count("status") == 0 ? "active" : pairs.at("status");
    if (frame_status != "active" && frame_status != "retired") {
        throw ParseError(Status::BadArg);
    }
    string raw_tags = pairs.count("tags") == 0 ? "" : pairs.at("tags");
    Frame frame;
    frame.id = decode_token(pairs.at("id"), 16);
    if (!isalnum(static_cast<unsigned char>(frame.id[0]))) throw ParseError(Status::BadArg);
    frame.name = decode_token(pairs.at("name"), 24);
    frame.theme = decode_token(pairs.at("theme"), 16);
    frame.width = decode_int(pairs.at("width"), 1, 2000);
    frame.height = decode_int(pairs.at("height"), 1, 2000);
    frame.rating = decode_int(pairs.at("rating"), 0, 100);
    frame.status = frame_status;
    frame.tags = make_tags(raw_tags);
    return frame;
}

Frame apply_update(const Frame &frame, const Pairs &pairs) {
    if (pairs.count("id") == 0) throw ParseError(Status::BadArg);
    for (const auto &entry : pairs) {
        const string &key = entry.first;
        if (key != "id" && key != "name" && key != "theme" && key != "width" &&
            key != "height" && key != "rating" && key != "status" && key != "tags") {
            throw ParseError(Status::BadArg);
        }
    }
    if (pairs.size() == 1) throw ParseError(Status::BadArg);
    Frame changed = frame;
    if (pairs.count("name") != 0) changed.name = decode_token(pairs.at("name"), 24);
    if (pairs.count("theme") != 0) changed.theme = decode_token(pairs.at("theme"), 16);
    if (pairs.count("width") != 0) changed.width = decode_int(pairs.at("width"), 1, 2000);
    if (pairs.count("height") != 0) changed.height = decode_int(pairs.at("height"), 1, 2000);
    if (pairs.count("rating") != 0) changed.rating = decode_int(pairs.at("rating"), 0, 100);
    if (pairs.count("status") != 0) {
        changed.status = pairs.at("status");
        if (changed.status != "active" && changed.status != "retired") {
            throw ParseError(Status::BadArg);
        }
    }
    if (pairs.count("tags") != 0) changed.tags = make_tags(pairs.at("tags"));
    return changed;
}

} // namespace engine
