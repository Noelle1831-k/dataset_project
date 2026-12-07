#include "common.hpp"
using namespace std;
using namespace engine;

Status engine::shape(const Fields &fields, const vector<string> &required,
                     const vector<string> &optional) {
    for (const string &key : required) {
        if (!fields.has(key)) {
            return Status::Arg;
        }
    }
    for (const auto &entry : fields.data) {
        if (find(required.begin(), required.end(), entry.first) == required.end() &&
            find(optional.begin(), optional.end(), entry.first) == optional.end()) {
            return Status::Arg;
        }
    }
    return Status::Ok;
}

bool engine::validComponent(const string &text, size_t limit) {
    return !text.empty() && text.size() <= limit &&
           charsOk(text, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-");
}

bool engine::validTemplate(const string &text) {
    if (text.empty() || text.size() > 40) {
        return false;
    }
    size_t index = 0;
    while (index < text.size()) {
        if (text[index] == '{') {
            size_t close = text.find('}', index + 1);
            if (close == string::npos) {
                return false;
            }
            string key = text.substr(index + 1, close - index - 1);
            if (key != "id" && key != "kind" && key != "idx") {
                return false;
            }
            index = close + 1;
        } else if (text[index] == '}' ||
                   !charsOk(string(1, text[index]),
                            "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")) {
            return false;
        } else {
            index += 1;
        }
    }
    return true;
}

string engine::renderTemplate(const string &text, const MediaFile &record,
                              int index) {
    string output;
    size_t pos = 0;
    while (pos < text.size()) {
        if (text[pos] != '{') {
            output.push_back(text[pos]);
            pos += 1;
            continue;
        }
        size_t close = text.find('}', pos + 1);
        string key = text.substr(pos + 1, close - pos - 1);
        if (key == "id") {
            output += record.fid;
        } else if (key == "kind") {
            output += record.kind;
        } else {
            output += to_string(index);
        }
        pos = close + 1;
    }
    return output;
}

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Reply OperationEngine::addFile(const Fields &fields) {
    Reply reply;
    Status code = shape(fields, {"id", "name", "kind", "size", "folder"}, {});
    if (code != Status::Ok) {
        reply.error = code;
        return reply;
    }
    string fid;
    i64 size = 0;
    code = parseId(fields.get("id"), fid);
    if (code == Status::Ok) {
        code = parseSize(fields.get("size"), size);
    }
    if (code != Status::Ok) {
        reply.error = code;
        return reply;
    }
    BuildResult built = buildRecord(fid, fields.get("name"), fields.get("kind"),
                                    size, fields.get("folder"));
    if (built.error != Status::Ok) {
        reply.error = built.error;
        return reply;
    }
    if (!registry_.add(built.record)) {
        reply.error = Status::Exists;
        return reply;
    }
    journal_.record({Snapshot{fid, false, MediaFile{}}});
    reply.lines.push_back("OK REGISTER id=" + fid + " total=" + to_string(registry_.count()));
    return reply;
}

Reply OperationEngine::update(const Fields &fields) {
    Reply reply;
    Status code = shape(fields, {"id", "field", "value"}, {});
    if (code != Status::Ok) {
        reply.error = code;
        return reply;
    }
    string fid;
    code = parseId(fields.get("id"), fid);
    if (code != Status::Ok) {
        reply.error = code;
        return reply;
    }
    MediaFile *record = registry_.get(fid);
    if (record == nullptr) {
        reply.error = Status::NotFound;
        return reply;
    }
    string field = fields.get("field");
    if (field != "name" && field != "kind" && field != "size" && field != "folder") {
        reply.error = Status::Arg;
        return reply;
    }
    FieldValue value = decodeField(field, fields.get("value"));
    if (value.error != Status::Ok) {
        reply.error = value.error;
        return reply;
    }
    if (field == "name" && registry_.nameUsed(value.text, fid)) {
        reply.error = Status::Exists;
        return reply;
    }
    MediaFile before = cloneFile(*record);
    assignField(*record, field, value);
    journal_.record({Snapshot{fid, true, before}});
    reply.lines.push_back("OK UPDATE id=" + fid + " field=" + field + " value=" + value.text);
    return reply;
}

Reply OperationEngine::remove(const Fields &fields) {
    Reply reply;
    Status code = shape(fields, {"id"}, {});
    if (code != Status::Ok) {
        reply.error = code;
        return reply;
    }
    string fid;
    code = parseId(fields.get("id"), fid);
    if (code != Status::Ok) {
        reply.error = code;
        return reply;
    }
    MediaFile removed;
    if (!registry_.remove(fid, removed)) {
        reply.error = Status::NotFound;
        return reply;
    }
    journal_.record({Snapshot{fid, true, removed}});
    reply.lines.push_back("OK REMOVE id=" + fid + " total=" + to_string(registry_.count()));
    return reply;
}

Reply OperationEngine::rename(const Fields &fields) {
    Reply reply;
    Status code = shape(fields, {"mode", "value"}, {"kind", "folder", "dest", "dry"});
    if (code != Status::Ok) {
        reply.error = code;
        return reply;
    }
    string mode = fields.get("mode");
    string value = fields.get("value");
    if (mode != "prefix" && mode != "suffix" && mode != "template") {
        reply.error = Status::Value;
        return reply;
    }
    if (mode == "template") {
        if (!validTemplate(value)) {
            reply.error = Status::Value;
            return reply;
        }
    } else if (!validComponent(value, 20)) {
        reply.error = Status::Value;
        return reply;
    }
    string kind = fields.has("kind") ? fields.get("kind") : "all";
    if (kind != "all") {
        string parsed;
        code = parseEnum(kind, {"audio", "image", "video"}, parsed);
        if (code != Status::Ok) {
            reply.error = code;
            return reply;
        }
        kind = parsed;
    }
    string folder = fields.has("folder") ? fields.get("folder") : "all";
    if (folder != "all") {
        string parsed;
        code = parseFolder(folder, parsed);
        if (code != Status::Ok) {
            reply.error = code;
            return reply;
        }
        folder = parsed;
    }
    string dest;
    bool hasDest = fields.has("dest");
    if (hasDest) {
        code = parseFolder(fields.get("dest"), dest);
        if (code != Status::Ok) {
            reply.error = code;
            return reply;
        }
    }
    i64 dry = 0;
    if (fields.has("dry")) {
        code = parseNumber(fields.get("dry"), 0, 1, dry);
        if (code != Status::Ok) {
            reply.error = code;
            return reply;
        }
    }
    vector<MediaFile> matches;
    for (const MediaFile &record : registry_.records()) {
        if ((kind == "all" || record.kind == kind) &&
            (folder == "all" || record.folder == folder)) {
            matches.push_back(record);
        }
    }
    set<string> selected;
    for (const MediaFile &record : matches) {
        selected.insert(record.fid);
    }
    set<string> used;
    for (const MediaFile &record : registry_.allRecords()) {
        if (selected.find(record.fid) == selected.end()) {
            used.insert(record.name);
        }
    }
    struct Plan { string fid; string oldName; string newName; };
    vector<Plan> plan;
    for (size_t index = 0; index < matches.size(); index += 1) {
        const MediaFile &record = matches[index];
        NameParts parts = splitName(record.name);
        if (!parts.ok) {
            reply.error = Status::Value;
            return reply;
        }
        string base;
        if (mode == "prefix") {
            base = value + parts.stem;
        } else if (mode == "suffix") {
            base = parts.stem + value;
        } else {
            base = renderTemplate(value, record, static_cast<int>(index) + 1);
        }
        if (base.empty() || base.size() > 55) {
            reply.error = Status::Value;
            return reply;
        }
        string candidate = base;
        int serial = 1;
        string newName = candidate + "." + parts.ext;
        while (used.find(newName) != used.end()) {
            serial += 1;
            candidate = base + "_" + to_string(serial);
            newName = candidate + "." + parts.ext;
        }
        if (newName.size() > 60 || !validName(newName)) {
            reply.error = Status::Value;
            return reply;
        }
        used.insert(newName);
        plan.push_back(Plan{record.fid, record.name, newName});
    }
    for (const Plan &entry : plan) {
        reply.lines.push_back("RENAME id=" + entry.fid + " old=" + entry.oldName +
                              " new=" + entry.newName);
    }
    if (dry == 0 && !plan.empty()) {
        vector<Snapshot> snapshots;
        for (const Plan &entry : plan) {
            MediaFile *record = registry_.get(entry.fid);
            if (record == nullptr) {
                continue;
            }
            snapshots.push_back(Snapshot{entry.fid, true, cloneFile(*record)});
            record->name = entry.newName;
            if (hasDest) {
                record->folder = dest;
            }
        }
        journal_.record(snapshots);
    }
    reply.lines.push_back("OK RENAME dry=" + to_string(dry) +
                          " changed=" + to_string(plan.size()));
    return reply;
}

Reply OperationEngine::rollback(const Fields &fields) {
    Reply reply;
    Status code = shape(fields, {}, {"steps"});
    if (code != Status::Ok) {
        reply.error = code;
        return reply;
    }
    i64 steps = 1;
    if (fields.has("steps")) {
        code = parseNumber(fields.get("steps"), 1, 1000, steps);
        if (code != Status::Ok) {
            reply.error = code;
            return reply;
        }
    }
    if (journal_.count() == 0) {
        reply.error = Status::Empty;
        return reply;
    }
    size_t actual = journal_.rollback(static_cast<size_t>(steps), registry_);
    reply.lines.push_back("OK ROLLBACK steps=" + to_string(actual) +
                          " remaining=" + to_string(journal_.count()));
    return reply;
}
