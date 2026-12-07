#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kColors = {"WHITE", "YELLOW", "CYAN", "GREEN", "MAGENTA"};
const vector<string> kSorts = {"conf", "start", "end", "track"};
const vector<string> kOrders = {"asc", "desc"};

void shape(const KeyMap &pairs, const vector<string> &required,
           const vector<string> &optional) {
    for (const auto &entry : pairs) {
        bool allowed = false;
        for (const string &key : required) {
            if (entry.first == key) {
                allowed = true;
            }
        }
        for (const string &key : optional) {
            if (entry.first == key) {
                allowed = true;
            }
        }
        if (!allowed) {
            throw AppError(Status::BadArg);
        }
    }
    for (const string &key : required) {
        if (pairs.count(key) == 0) {
            throw AppError(Status::BadArg);
        }
    }
}

i64 bounded(const KeyMap &pairs, const string &key, i64 low, i64 high) {
    return decode_int(pairs.at(key), low, high);
}

}  // namespace

vector<string> Engine::register_track(const KeyMap &pairs) {
    shape(pairs, {"id", "lang", "duration_ms"}, {});
    string track_id = decode_id(pairs.at("id"));
    string lang = decode_lang(pairs.at("lang"));
    i64 duration = bounded(pairs, "duration_ms", 1, kMaxDurationMs);
    Track &track = registry_.add_track(track_id, lang, duration);
    journal_.record(JournalEntry::Kind::Register, track_id);
    ostringstream out;
    out << "OK REGISTER track=" << track.track_id << " lang=" << track.lang
        << " duration_ms=" << track.duration_ms << " order=" << track.order;
    return {out.str()};
}

vector<string> Engine::caption(const KeyMap &pairs) {
    shape(pairs, {"track", "start", "end", "text", "size", "color", "confidence"}, {});
    string track_id = decode_id(pairs.at("track"));
    i64 start = bounded(pairs, "start", 0, kMaxDurationMs - 1);
    i64 end = bounded(pairs, "end", 1, kMaxDurationMs);
    string text = decode_text(pairs.at("text"));
    int size = static_cast<int>(bounded(pairs, "size", kMinSize, kMaxSize));
    string color = decode_choice(pairs.at("color"), kColors);
    int confidence = static_cast<int>(bounded(pairs, "confidence", kMinConf, kMaxConf));
    Track &track = registry_.find(track_id);
    if (end <= start || end > track.duration_ms) {
        throw AppError(Status::BadArg);
    }
    Cue cue = make_cue(start, end, text, size, color, confidence);
    registry_.add_cue(track_id, cue);
    journal_.record(JournalEntry::Kind::Caption, track_id, cue);
    ostringstream out;
    out << "OK CAPTION track=" << track_id << " start=" << start << " end=" << end
        << " conf=" << confidence << " cues=" << track.cue_count();
    return {out.str()};
}

vector<string> Engine::update(const KeyMap &pairs) {
    const vector<string> optional = {"end", "text", "size", "color", "confidence"};
    shape(pairs, {"track", "start"}, optional);
    bool changed = false;
    for (const string &key : optional) {
        if (has_key(pairs, key)) {
            changed = true;
        }
    }
    if (!changed) {
        throw AppError(Status::BadArg);
    }
    string track_id = decode_id(pairs.at("track"));
    i64 start = bounded(pairs, "start", 0, kMaxDurationMs - 1);
    Track &track = registry_.find(track_id);
    auto found = track.cues.find(start);
    if (found == track.cues.end()) {
        throw AppError(Status::NotFound);
    }
    Cue previous = found->second;
    i64 end = previous.end_ms;
    string text = previous.text;
    int size = previous.size;
    string color = previous.color;
    int confidence = previous.confidence;
    if (has_key(pairs, "end")) {
        end = bounded(pairs, "end", 1, kMaxDurationMs);
        if (end <= start || end > track.duration_ms) {
            throw AppError(Status::BadArg);
        }
    }
    if (has_key(pairs, "text")) {
        text = decode_text(pairs.at("text"));
    }
    if (has_key(pairs, "size")) {
        size = static_cast<int>(bounded(pairs, "size", kMinSize, kMaxSize));
    }
    if (has_key(pairs, "color")) {
        color = decode_choice(pairs.at("color"), kColors);
    }
    if (has_key(pairs, "confidence")) {
        confidence = static_cast<int>(bounded(pairs, "confidence", kMinConf, kMaxConf));
    }
    Cue replacement = make_cue(start, end, text, size, color, confidence);
    registry_.put_cue(track, replacement);
    journal_.record(JournalEntry::Kind::Update, track_id, Cue(), previous);
    ostringstream out;
    out << "OK UPDATE track=" << track_id << " start=" << start << " end=" << end
        << " conf=" << confidence << " cues=" << track.cue_count();
    return {out.str()};
}

vector<string> Engine::remove(const KeyMap &pairs) {
    shape(pairs, {"track", "start"}, {});
    string track_id = decode_id(pairs.at("track"));
    i64 start = bounded(pairs, "start", 0, kMaxDurationMs - 1);
    Track &track = registry_.find(track_id);
    Cue removed = registry_.remove_cue(track_id, start);
    journal_.record(JournalEntry::Kind::Remove, track_id, removed);
    ostringstream out;
    out << "OK REMOVE track=" << track_id << " start=" << start
        << " cues=" << track.cue_count();
    return {out.str()};
}

vector<string> Engine::rollback(const KeyMap &pairs) {
    shape(pairs, {"steps"}, {});
    int steps = static_cast<int>(bounded(pairs, "steps", 1, 1000000000));
    vector<JournalEntry> entries = journal_.rewind(steps);
    for (const JournalEntry &entry : entries) {
        if (entry.kind == JournalEntry::Kind::Register) {
            registry_.remove_track(entry.track_id);
        } else if (entry.kind == JournalEntry::Kind::Caption) {
            registry_.remove_cue(entry.track_id, entry.cue.start_ms);
        } else if (entry.kind == JournalEntry::Kind::Update) {
            registry_.restore_cue(entry.track_id, entry.previous);
        } else if (entry.kind == JournalEntry::Kind::Remove) {
            registry_.restore_cue(entry.track_id, entry.cue);
        }
    }
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps << " journal=" << journal_.size()
        << " tracks=" << registry_.track_count() << " cues=" << registry_.total_cues();
    return {out.str()};
}

vector<string> Engine::filter(const KeyMap &pairs) {
    const vector<string> optional = {
        "track", "lang", "color", "min_conf", "max_conf",
        "min_duration", "sort", "order", "limit"
    };
    shape(pairs, {}, optional);
    FilterSpec spec;
    if (has_key(pairs, "track")) {
        spec.track_id = decode_id(pairs.at("track"));
        registry_.find(*spec.track_id);
    }
    if (has_key(pairs, "lang")) {
        spec.lang = decode_lang(pairs.at("lang"));
    }
    if (has_key(pairs, "color")) {
        spec.color = decode_choice(pairs.at("color"), kColors);
    }
    if (has_key(pairs, "min_conf")) {
        spec.min_conf = static_cast<int>(bounded(pairs, "min_conf", kMinConf, kMaxConf));
    }
    if (has_key(pairs, "max_conf")) {
        spec.max_conf = static_cast<int>(bounded(pairs, "max_conf", kMinConf, kMaxConf));
    }
    if (has_key(pairs, "min_duration")) {
        spec.min_duration = bounded(pairs, "min_duration", 0, kMaxDurationMs);
    }
    if (has_key(pairs, "sort")) {
        spec.sort_key = decode_choice(pairs.at("sort"), kSorts);
    }
    if (has_key(pairs, "order")) {
        spec.order = decode_choice(pairs.at("order"), kOrders);
    }
    if (has_key(pairs, "limit")) {
        spec.limit = static_cast<int>(bounded(pairs, "limit", 1, 1000));
    }
    if (spec.min_conf > spec.max_conf) {
        throw AppError(Status::BadArg);
    }
    pair<int, vector<CueRef>> result = select_cues(registry_, spec);
    vector<string> lines;
    ostringstream head;
    head << "OK FILTER matched=" << result.first << " shown=" << result.second.size();
    lines.push_back(head.str());
    for (const CueRef &row : result.second) {
        lines.push_back(cue_line(*row.track, *row.cue));
    }
    return lines;
}

vector<string> Engine::report(const KeyMap &pairs) {
    shape(pairs, {}, {"track", "top"});
    if (has_key(pairs, "track") && has_key(pairs, "top")) {
        throw AppError(Status::BadArg);
    }
    if (has_key(pairs, "track")) {
        string track_id = decode_id(pairs.at("track"));
        Track &track = registry_.find(track_id);
        vector<int> values;
        for (const auto &entry : track.cues) {
            values.push_back(entry.second.confidence);
        }
        Aggregate agg = aggregate(values);
        vector<string> lines = {track_line(track, agg)};
        for (const auto &entry : track.cues) {
            lines.push_back(cue_line(track, entry.second));
        }
        return lines;
    }
    int top = 5;
    if (has_key(pairs, "top")) {
        top = static_cast<int>(bounded(pairs, "top", 1, 10));
    }
    vector<CueRef> all_pairs = registry_.all_cues();
    vector<int> values;
    for (const CueRef &row : all_pairs) {
        values.push_back(row.cue->confidence);
    }
    Aggregate agg = aggregate(values);
    vector<string> lines = {
        summary_line(registry_.track_count(), all_pairs.size(),
                     duration_total(all_pairs), agg)
    };
    int position = 1;
    for (Track *track : rank_tracks(registry_, top)) {
        lines.push_back(rank_line(position, *track));
        position += 1;
    }
    return lines;
}
