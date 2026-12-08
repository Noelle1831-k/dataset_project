#include "common.hpp"
using namespace std;
using namespace engine;

static const string ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
static const string NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-";
static const string PATH_CHARS = NAME_CHARS + "/";
static const string HEX = "0123456789abcdef";

void engine::validateId(const string &text) { checked(text, ID_CHARS, 1, 16); }
void engine::validateName(const string &text) { checked(text, NAME_CHARS, 1, 32); }
void engine::validatePath(const string &text) {
    if (text.empty() || text[0] != '/' || text.find("//") != string::npos) throw ProtocolError(Status::BadArg);
    checked(text, PATH_CHARS, 1, 80);
}
void engine::validateHash(const string &text) {
    if (text.size() != 8) throw ProtocolError(Status::BadArg);
    checked(text, HEX, 8, 8);
}

FileRecord engine::createRecord(const Fields &fields) {
    for (const string &key : {"id", "name", "size", "hash"}) if (!fields.count(key)) throw ProtocolError(Status::BadArg);
    FileRecord record;
    validateId(fields.at("id"));
    validateName(fields.at("name"));
    record.id = fields.at("id");
    record.name = fields.at("name");
    record.size = parseUint(fields.at("size"), 0, MAX_SIZE);
    validateHash(fields.at("hash"));
    record.hash = fields.at("hash");
    if (fields.count("path")) { validatePath(fields.at("path")); record.path = fields.at("path"); }
    else record.path = "/" + record.name;
    return record;
}

FileRecord engine::updateRecord(const FileRecord &record, const Fields &fields) {
    FileRecord next = record;
    if (fields.count("name")) { validateName(fields.at("name")); next.name = fields.at("name"); }
    if (fields.count("size")) next.size = parseUint(fields.at("size"), 0, MAX_SIZE);
    if (fields.count("hash")) { validateHash(fields.at("hash")); next.hash = fields.at("hash"); }
    if (fields.count("path")) { validatePath(fields.at("path")); next.path = fields.at("path"); }
    return next;
}

string engine::fileLine(const FileRecord &record, bool withSize) {
    if (withSize) return "FILE id=" + record.id + " name=" + record.name + " size=" + to_string(record.size) + " hash=" + record.hash + " path=" + record.path;
    return "FILE id=" + record.id + " name=" + record.name + " path=" + record.path;
}

vector<FileRecord> engine::sortFiles(const vector<FileRecord> &records) {
    vector<FileRecord> ordered = records;
    sort(ordered.begin(), ordered.end(), [](const FileRecord &a, const FileRecord &b) {
        if (a.name != b.name) return a.name < b.name;
        if (a.path != b.path) return a.path < b.path;
        return a.id < b.id;
    });
    return ordered;
}
