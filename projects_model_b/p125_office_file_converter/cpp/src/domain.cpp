#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
namespace dom {
bool kindExists(const string& kind) {
    static const map<string, vector<string>> kinds = {
        {"doc", {"docx", "pdf"}}, {"sheet", {"xlsx", "csv"}},
        {"slide", {"pptx", "pdf"}}, {"image", {"png", "jpg"}}
    };
    return kinds.find(kind) != kinds.end();
}

const vector<string>& allKinds() {
    static const vector<string> kinds = {"doc", "sheet", "slide", "image"};
    return kinds;
}

const vector<string>& formatsFor(const string& kind) {
    static const map<string, vector<string>> kinds = {
        {"doc", {"docx", "pdf"}}, {"sheet", {"xlsx", "csv"}},
        {"slide", {"pptx", "pdf"}}, {"image", {"png", "jpg"}}
    };
    return kinds.at(kind);
}

const vector<string>& allFormats() {
    static const vector<string> formats = {"docx", "pdf", "xlsx", "csv", "pptx", "png", "jpg"};
    return formats;
}

bool statusValid(const string& status) {
    static const vector<string> statuses = {"queued", "converted", "failed"};
    return find(statuses.begin(), statuses.end(), status) != statuses.end();
}

bool profileValid(const string& profile) {
    static const vector<string> profiles = {"fast", "balanced", "quality"};
    return find(profiles.begin(), profiles.end(), profile) != profiles.end();
}

i64 computeScore(const string& kind, i64 size, const string& profile) {
    static const map<string, i64> base = {
        {"doc", 800}, {"sheet", 850}, {"slide", 780}, {"image", 900}
    };
    i64 bonus = profile == "fast" ? -80 : (profile == "quality" ? 120 : 0);
    i64 efficiency = max<i64>(0, 100 - size / 1000);
    i64 total = base.at(kind) + bonus + efficiency;
    if (total < 0) return 0;
    return min<i64>(1000, total);
}

Record buildRecord(const string& id, const string& kind, const string& src,
                   const string& dst, i64 size, i64 priority) {
    Record record;
    record.id = id; record.kind = kind; record.src = src; record.dst = dst;
    record.size = size; record.priority = priority;
    record.status = "queued"; record.score = 0; record.attempts = 0;
    return record;
}
}
}
