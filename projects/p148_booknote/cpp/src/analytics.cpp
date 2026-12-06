#include "app.hpp"

namespace bn {

std::vector<std::string> statsLine(const Store &store, const std::string &bid) {
    if (!hasBook(store, bid)) {
        return {"ERR NO_BOOK"};
    }
    std::vector<Note> notes = notesOf(store, bid);
    int count = static_cast<int>(notes.size());
    int total = 0;
    for (int i = 0; i < count; i += 1) {
        total += notes[i].words;
    }
    int avg = 0;
    if (count > 0) {
        avg = total / count;
    }
    std::vector<int> words;
    for (int i = 0; i < count; i += 1) {
        words.push_back(notes[i].words);
    }
    std::sort(words.begin(), words.end());
    int median = 0;
    if (count > 0) {
        median = words[static_cast<std::size_t>((count - 1) / 2)];
    }
    int span = chapterSpan(notes);
    int tags = distinctTags(notes);
    std::string line = "STATS " + std::to_string(count) + " " + std::to_string(total) + " " +
                       std::to_string(avg) + " " + std::to_string(median) + " " +
                       std::to_string(span) + " " + std::to_string(tags);
    return {line};
}

}  // namespace bn
