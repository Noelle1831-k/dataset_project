#include "app.hpp"
using namespace std;

Stats computeStats(State &state, const string &notebook) {
    Stats result;
    result.total = 0;
    result.archived = 0;
    result.active = 0;
    result.average = 0;
    result.maximum = 0;
    result.tags = 0;
    int scoreSum = 0;
    vector<string> uniqueTags;
    for (Note *note : notesInNotebook(state, notebook)) {
        result.total += 1;
        scoreSum += note->score;
        if (note->score > result.maximum) {
            result.maximum = note->score;
        }
        for (const string &tag : note->tags) {
            bool seen = false;
            for (const string &existing : uniqueTags) {
                if (existing == tag) {
                    seen = true;
                    break;
                }
            }
            if (!seen) {
                uniqueTags.push_back(tag);
            }
        }
    }
    result.archived = countArchived(state, notebook);
    result.active = countActive(state, notebook);
    if (result.total > 0) {
        result.average = scoreSum / result.total;
    }
    result.tags = static_cast<int>(uniqueTags.size());
    return result;
}

string formatStats(const Stats &stats) {
    return "OK total=" + to_string(stats.total) +
           " arch=" + to_string(stats.archived) +
           " active=" + to_string(stats.active) +
           " avg=" + to_string(stats.average) +
           " max=" + to_string(stats.maximum) +
           " tags=" + to_string(stats.tags);
}
