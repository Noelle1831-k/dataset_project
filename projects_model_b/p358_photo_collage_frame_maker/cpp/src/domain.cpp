#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::lex_frame(const string &token, Frame &frame) {
    string upper = token;
    transform(upper.begin(), upper.end(), upper.begin(), [](unsigned char c) { return static_cast<char>(toupper(c)); });
    if (upper == "NONE") frame = Frame::None;
    else if (upper == "OAK") frame = Frame::Oak;
    else if (upper == "GOLD") frame = Frame::Gold;
    else if (upper == "FILM") frame = Frame::Film;
    else if (upper == "LINEN") frame = Frame::Linen;
    else return false;
    return true;
}

const char *engine::frame_name(Frame frame) {
    switch (frame) {
    case Frame::Oak: return "OAK";
    case Frame::Gold: return "GOLD";
    case Frame::Film: return "FILM";
    case Frame::Linen: return "LINEN";
    default: return "NONE";
    }
}

i64 engine::frame_border(Frame frame) {
    switch (frame) {
    case Frame::Oak: return 8;
    case Frame::Gold: return 12;
    case Frame::Film: return 16;
    case Frame::Linen: return 20;
    default: return 0;
    }
}

Dims engine::outer_dims(const Photo &photo) {
    i64 width = (photo.native_w * photo.scale_bp + 9999) / 10000;
    i64 height = (photo.native_h * photo.scale_bp + 9999) / 10000;
    i64 border = frame_border(photo.frame);
    width += 2 * border;
    height += 2 * border;
    if (photo.rotation == 90 || photo.rotation == 270) swap(width, height);
    return Dims{width, height, width * height};
}

i64 engine::visible_area(const Photo &photo) {
    if (!photo.placed) return 0;
    Dims dims = outer_dims(photo);
    i64 left = max<i64>(0, photo.x);
    i64 top = max<i64>(0, photo.y);
    i64 right = min(CANVAS, photo.x + dims.width);
    i64 bottom = min(CANVAS, photo.y + dims.height);
    if (right <= left || bottom <= top) return 0;
    return (right - left) * (bottom - top);
}
