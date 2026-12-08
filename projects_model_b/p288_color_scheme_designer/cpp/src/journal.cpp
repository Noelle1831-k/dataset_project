#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t limit) : limit_(limit) {}

void JournalLog::record(const string &label, const vector<Color> &snapshot) {
    frames_.push_back(Frame{label, snapshot});
    if (frames_.size() > limit_) {
        frames_.erase(frames_.begin());
    }
}

size_t JournalLog::available() const {
    return frames_.size();
}

int JournalLog::rewind(int steps, Repository &repo) {
    int actual = 0;
    while (actual < steps && !frames_.empty()) {
        const Frame &frame = frames_.back();
        repo.restore(frame.snapshot);
        frames_.pop_back();
        ++actual;
    }
    return actual;
}

vector<string> JournalLog::labels() const {
    vector<string> result;
    for (const Frame &frame : frames_) {
        result.push_back(frame.label);
    }
    return result;
}
