#include "common.hpp"

using namespace std;
using namespace engine;

void engine::require_keys(const map<string, string> &fields,
                          const vector<string> &required,
                          const vector<string> &optional) {
    for (const string &key : required) {
        if (fields.count(key) == 0) {
            throw EngineError("ARG");
        }
    }
    vector<string> allowed = required;
    allowed.insert(allowed.end(), optional.begin(), optional.end());
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw EngineError("ARG");
        }
    }
}

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::load(const map<string, string> &fields) {
    require_keys(fields, {"id", "pixels"});
    string photo_id = decode_id(fields.at("id"));
    i64 pixels = decode_int(fields.at("pixels"), kMinPixels, kMaxPixels, "ARG");
    Photo photo(photo_id, pixels);
    if (!registry_.add(photo)) {
        throw EngineError("DUPLICATE");
    }
    ostringstream out;
    out << "OK LOAD id=" << photo_id << " pixels=" << pixels << " filter=none intensity=0";
    return out.str();
}

string OperationEngine::apply(const map<string, string> &fields) {
    require_keys(fields, {"id", "filter", "intensity"});
    Photo &photo = registry_.require(decode_id(fields.at("id")));
    string filter_name = decode_filter(fields.at("filter"));
    i64 intensity = decode_int(fields.at("intensity"), 0, 100, "ARG");
    validate_apply(photo, filter_name, intensity);
    journal_.push(photo.photo_id, photo.snapshot());
    bool alert = apply_edit(photo, filter_name, intensity);
    registry_.mark_edit();
    ostringstream out;
    out << "OK APPLY id=" << photo.photo_id << " filter=" << filter_name
        << " intensity=" << intensity << " revision=" << photo.revisions;
    if (alert) {
        out << " alert=high";
    }
    return out.str();
}

string OperationEngine::update(const map<string, string> &fields) {
    require_keys(fields, {"id", "intensity"});
    Photo &photo = registry_.require(decode_id(fields.at("id")));
    i64 intensity = decode_int(fields.at("intensity"), 0, 100, "ARG");
    validate_update(photo, intensity);
    journal_.push(photo.photo_id, photo.snapshot());
    bool alert = apply_edit(photo, photo.filter_name, intensity);
    registry_.mark_edit();
    ostringstream out;
    out << "OK UPDATE id=" << photo.photo_id << " filter=" << photo.filter_name
        << " intensity=" << intensity << " revision=" << photo.revisions;
    if (alert) {
        out << " alert=high";
    }
    return out.str();
}

string OperationEngine::rollback(const map<string, string> &fields) {
    require_keys(fields, {"id"});
    Photo &photo = registry_.require(decode_id(fields.at("id")));
    SnapshotView snapshot;
    if (!journal_.pop(photo.photo_id, snapshot)) {
        throw EngineError("NO_HISTORY");
    }
    restore_photo(photo, snapshot);
    registry_.mark_rollback();
    ostringstream out;
    out << "OK ROLLBACK id=" << photo.photo_id << " filter=" << photo.filter_name
        << " intensity=" << photo.intensity << " revision=" << photo.revisions;
    return out.str();
}

string OperationEngine::inspect(const map<string, string> &fields) {
    require_keys(fields, {"id"});
    Photo &photo = registry_.require(decode_id(fields.at("id")));
    ostringstream out;
    out << "INSPECT id=" << photo.photo_id << " pixels=" << photo.pixels
        << " filter=" << photo.filter_name << " intensity=" << photo.intensity
        << " revisions=" << photo.revisions << " score=" << photo.score();
    return out.str();
}
