#include "app.hpp"

int scoreMedian(std::vector<Note> notes) {
    if (notes.empty()) {
        return 0;
    }
    std::sort(notes.begin(), notes.end(), [](const Note &left,
                                             const Note &right) {
        return left.score < right.score;
    });
    std::size_t middle = notes.size() / 2;
    if (notes.size() % 2 == 1) {
        return notes[middle].score;
    }
    return (notes[middle - 1].score + notes[middle].score) / 2;
}

std::string summarize(const Store &store) {
    std::vector<Note> notes = store.ordered();
    int total = static_cast<int>(notes.size());
    long long totalLines = 0;
    long long totalScore = 0;
    int maximum = 0;
    int minimum = 0;
    if (total > 0) {
        maximum = notes[0].score;
        minimum = notes[0].score;
    }
    for (std::size_t i = 0; i < notes.size(); ++i) {
        totalLines += notes[i].lines;
        totalScore += notes[i].score;
        if (notes[i].score > maximum) {
            maximum = notes[i].score;
        }
        if (notes[i].score < minimum) {
            minimum = notes[i].score;
        }
    }
    int average = total > 0 ? static_cast<int>(totalScore / total) : 0;
    int median = scoreMedian(notes);
    std::ostringstream first;
    first << "OK STATS " << total << " " << totalLines << " " << average
          << " " << median << " " << maximum << " " << minimum;
    std::map<std::string, int> counts = store.languageCounts();
    std::ostringstream second;
    second << "LANGS";
    for (std::size_t i = 0; i < LANGS.size(); ++i) {
        second << " " << counts[LANGS[i]];
    }
    return first.str() + "\n" + second.str();
}
