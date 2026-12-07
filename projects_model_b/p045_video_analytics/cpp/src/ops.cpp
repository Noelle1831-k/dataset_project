#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

LexError bad_arg(const string &key) {
    return LexError{Status::BadArg, "field=" + key};
}

LexError no_id(const string &cam) {
    return LexError{Status::NotFound, "cam=" + cam};
}

}  // namespace

void engine::ops_apply(Registry &registry, const Entry &entry) {
    if (entry.op == Entry::Register) {
        if (registry.find(entry.cam) == nullptr) {
            Feed feed;
            feed.cam = entry.cam;
            feed.zone = entry.zone;
            feed.fps = entry.fps;
            feed.conf = entry.conf;
            registry.insert(feed);
        }
        return;
    }
    Feed *feed = registry.find(entry.cam);
    if (feed == nullptr) {
        return;
    }
    if (entry.op == Entry::Update) {
        feed->zone = entry.zone;
        feed->fps = entry.fps;
        feed->conf = entry.conf;
    } else if (entry.op == Entry::Remove) {
        registry.drop(entry.cam);
    } else if (entry.op == Entry::Ingest) {
        if (!dom_accepts(*feed, entry.obs)) {
            feed->rejected += 1;
            return;
        }
        Aggregate *aggregate = dom_aggregate(*feed, entry.cls);
        aggregate->count += entry.count;
        aggregate->dwell += entry.dwell;
        aggregate->motion += entry.motion;
        feed->count += entry.count;
        feed->dwell += entry.dwell;
        feed->motion += entry.motion;
        feed->windows += 1;
        if (entry.count >= 8) {
            feed->alerts += 1;
        }
        if (entry.dwell >= 120000) {
            feed->alerts += 1;
        }
    }
}

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::register_feed(const Lexed &lexed) {
    lex_check_keys(lexed, {"cam", "zone", "fps", "conf"});
    Feed feed = dom_build_feed(lex_take(lexed, "cam"), lex_take(lexed, "zone"),
                               lex_take(lexed, "fps"), lex_take(lexed, "conf"));
    if (!registry_.insert(feed)) {
        throw LexError{Status::Duplicate, "cam=" + feed.cam};
    }
    Entry entry;
    entry.op = Entry::Register;
    entry.cam = feed.cam;
    entry.zone = feed.zone;
    entry.fps = feed.fps;
    entry.conf = feed.conf;
    journal_.record(entry);
    return {"OK REGISTER cam=" + feed.cam + " zone=" + feed.zone +
            " fps=" + to_string(feed.fps) + " conf=" + to_string(feed.conf)};
}

vector<string> OperationEngine::update_feed(const Lexed &lexed) {
    lex_check_keys(lexed, {"cam", "key", "value"});
    string cam = lex_label(lex_take(lexed, "cam"), "cam");
    Feed *feed = registry_.find(cam);
    if (feed == nullptr) {
        throw no_id(cam);
    }
    string key = lex_take(lexed, "key");
    string raw = lex_take(lexed, "value");
    if (key == "zone") {
        feed->zone = lex_label(raw, "zone");
    } else if (key == "fps") {
        feed->fps = lex_int(raw, 1, 120, "fps");
    } else if (key == "conf") {
        feed->conf = lex_int(raw, 0, 10000, "conf");
    } else {
        throw bad_arg("key");
    }
    Entry entry;
    entry.op = Entry::Update;
    entry.cam = cam;
    entry.zone = feed->zone;
    entry.fps = feed->fps;
    entry.conf = feed->conf;
    journal_.record(entry);
    return {"OK UPDATE cam=" + cam + " key=" + key + " value=" + raw};
}

vector<string> OperationEngine::ingest(const Lexed &lexed) {
    lex_check_keys(lexed, {"cam", "cls", "conf", "count", "dwell", "motion"});
    string cam = lex_label(lex_take(lexed, "cam"), "cam");
    Feed *feed = registry_.find(cam);
    if (feed == nullptr) {
        throw no_id(cam);
    }
    Window window = dom_window(lex_take(lexed, "cls"), lex_take(lexed, "conf"),
                               lex_take(lexed, "count"), lex_take(lexed, "dwell"),
                               lex_take(lexed, "motion"));
    Entry entry;
    entry.op = Entry::Ingest;
    entry.cam = cam;
    entry.cls = window.cls;
    entry.obs = window.conf;
    entry.count = window.count;
    entry.dwell = window.dwell;
    entry.motion = window.motion;
    journal_.record(entry);
    if (!dom_accepts(*feed, window.conf)) {
        feed->rejected += 1;
        return {"OK INGEST cam=" + cam + " cls=" + window.cls +
                " status=rejected rejected=" + to_string(feed->rejected)};
    }
    Aggregate *aggregate = dom_aggregate(*feed, window.cls);
    aggregate->count += window.count;
    aggregate->dwell += window.dwell;
    aggregate->motion += window.motion;
    feed->count += window.count;
    feed->dwell += window.dwell;
    feed->motion += window.motion;
    feed->windows += 1;
    vector<string> lines = {"OK INGEST cam=" + cam + " cls=" + window.cls +
                            " status=accepted windows=" + to_string(feed->windows) +
                            " count=" + to_string(aggregate->count)};
    if (window.count >= 8) {
        feed->alerts += 1;
        lines.push_back("ALERT cam=" + cam + " code=COUNT_SPIKE value=" + to_string(window.count));
    }
    if (window.dwell >= 120000) {
        feed->alerts += 1;
        lines.push_back("ALERT cam=" + cam + " code=DWELL_LONG value=" + to_string(window.dwell));
    }
    return lines;
}

vector<string> OperationEngine::remove_feed(const Lexed &lexed) {
    lex_check_keys(lexed, {"cam"});
    string cam = lex_label(lex_take(lexed, "cam"), "cam");
    Feed *feed = registry_.find(cam);
    if (feed == nullptr) {
        throw no_id(cam);
    }
    vector<string> lines = {"OK REMOVE cam=" + cam + " windows=" +
                            to_string(feed->windows) + " count=" + to_string(feed->count)};
    registry_.drop(cam);
    Entry entry;
    entry.op = Entry::Remove;
    entry.cam = cam;
    journal_.record(entry);
    return lines;
}

vector<string> OperationEngine::rollback(const Lexed &lexed) {
    lex_check_keys(lexed, {"n"});
    i64 n = lex_int(lex_take(lexed, "n"), 1, 1000, "n");
    i64 available = journal_.available();
    if (n > available) {
        throw LexError{Status::Range, "n=" + to_string(n) + " available=" + to_string(available)};
    }
    journal_.drop_last(n);
    i64 applied = journal_.replay(registry_, ops_apply);
    return {"OK ROLLBACK n=" + to_string(n) + " feeds=" +
            to_string(static_cast<i64>(registry_.size())) + " records=" + to_string(applied)};
}
