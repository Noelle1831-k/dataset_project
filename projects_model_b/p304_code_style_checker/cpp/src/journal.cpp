#include "common.hpp"

using namespace std;
using namespace engine;

string JournalLog::capture(RegistryState state) {
    string label = "S" + to_string(next_);
    next_ += 1;
    frames_.push_back({label, state});
    return label;
}

const RegistryState *JournalLog::restore(const string &label) const {
    for (const JournalFrame &frame : frames_) {
        if (frame.label == label) {
            return &frame.state;
        }
    }
    return nullptr;
}

i64 JournalLog::size() const {
    return static_cast<i64>(frames_.size());
}

vector<string> JournalLog::labels() const {
    vector<string> output;
    for (const JournalFrame &frame : frames_) {
        output.push_back(frame.label);
    }
    return output;
}
