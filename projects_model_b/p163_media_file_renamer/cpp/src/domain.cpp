#include "common.hpp"
using namespace std;
using namespace engine;

MediaFile engine::cloneFile(const MediaFile &source) {
    return MediaFile{source.fid, source.name, source.kind, source.size, source.folder};
}

NameParts engine::splitName(const string &name) {
    NameParts parts;
    size_t dot = name.rfind('.');
    if (dot == string::npos || dot == 0) {
        return parts;
    }
    string stem = name.substr(0, dot);
    string ext = name.substr(dot + 1);
    if (stem.empty() || ext.empty() || ext.size() > 5 ||
        !charsOk(ext, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789")) {
        return parts;
    }
    parts.stem = stem;
    parts.ext = ext;
    parts.ok = true;
    return parts;
}

bool engine::validName(const string &name) {
    if (name.empty() || name.size() > 60 ||
        !charsOk(name, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")) {
        return false;
    }
    NameParts parts = splitName(name);
    return parts.ok && parts.stem.size() <= 55;
}

BuildResult engine::buildRecord(const string &fid, const string &name,
                                const string &kind, i64 size,
                                const string &folder) {
    BuildResult result;
    if (fid.empty() || fid.size() > 16 ||
        !charsOk(fid, "abcdefghijklmnopqrstuvwxyz0123456789_") || !validName(name)) {
        result.error = Status::Value;
        return result;
    }
    if (kind != "audio" && kind != "image" && kind != "video") {
        result.error = Status::Value;
        return result;
    }
    if (size < 0 || size > 1000000000LL) {
        result.error = Status::Value;
        return result;
    }
    if (folder.empty() || folder.size() > 30 || folder == "all" ||
        !charsOk(folder, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")) {
        result.error = Status::Value;
        return result;
    }
    result.record = MediaFile{fid, name, kind, size, folder};
    return result;
}

FieldValue engine::decodeField(const string &field, const string &raw) {
    FieldValue value;
    if (field == "name") {
        if (!validName(raw)) {
            value.error = Status::Value;
        } else {
            value.text = raw;
        }
    } else if (field == "kind") {
        value.error = parseEnum(raw, vector<string>{"audio", "image", "video"}, value.text);
    } else if (field == "size") {
        value.error = parseSize(raw, value.number);
        value.text = to_string(value.number);
    } else if (field == "folder") {
        value.error = parseFolder(raw, value.text);
    } else {
        value.error = Status::Arg;
    }
    return value;
}

void engine::assignField(MediaFile &record, const string &field,
                         const FieldValue &value) {
    if (field == "name") {
        record.name = value.text;
    } else if (field == "kind") {
        record.kind = value.text;
    } else if (field == "size") {
        record.size = value.number;
    } else {
        record.folder = value.text;
    }
}
