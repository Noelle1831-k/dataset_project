#include "common.hpp"

using namespace std;
using namespace engine;
using namespace engine::journal;

void journal::record(Image &image, const Entry &entry) {
    image.journal.push_back(entry);
}

pair<int, int> journal::rewind(
    Image &image, int steps,
    const function<void(Image &, const Entry &)> &repaint) {
    int old_revision = static_cast<int>(image.journal.size());
    int target = old_revision - steps;
    vector<Entry> kept(image.journal.begin(), image.journal.begin() + target);
    fill(image.mask.begin(), image.mask.end(), 0);
    image.bg = image.base_bg;
    for (const Entry &entry : kept) {
        repaint(image, entry);
    }
    image.journal = kept;
    return {old_revision, target};
}

int journal::geometric_count(const Image &image) {
    int count = 0;
    for (const Entry &entry : image.journal) {
        if (entry.kind == "ERASE" || entry.kind == "RESTORE") {
            count += 1;
        }
    }
    return count;
}

string journal::last_kind(const Image &image) {
    if (image.journal.empty()) {
        return "none";
    }
    string kind = image.journal.back().kind;
    for (char &ch : kind) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return kind;
}
