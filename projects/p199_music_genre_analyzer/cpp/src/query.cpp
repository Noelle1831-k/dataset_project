#include "app.hpp"

std::vector<QueryItem> allPredictions(Store &store,
                                      Prediction (*classifier)(const Track &)) {
    std::vector<QueryItem> results;
    std::vector<Track> tracks = store.ordered();
    for (size_t i = 0; i < tracks.size(); i += 1) {
        QueryItem item;
        item.track = tracks[i];
        item.prediction = classifier(tracks[i]);
        results.push_back(item);
    }
    return results;
}

std::vector<QueryItem> matching(Store &store, const std::string &genreFilter,
                                Prediction (*classifier)(const Track &)) {
    std::vector<QueryItem> results;
    std::vector<Track> tracks = store.ordered();
    for (size_t i = 0; i < tracks.size(); i += 1) {
        Prediction prediction = classifier(tracks[i]);
        if (genreFilter == "ALL" || prediction.genre == genreFilter) {
            QueryItem item;
            item.track = tracks[i];
            item.prediction = prediction;
            results.push_back(item);
        }
    }
    return results;
}

std::map<std::string, int> countsByGenre(Store &store,
                                         Prediction (*classifier)(const Track &)) {
    std::map<std::string, int> counts;
    std::vector<Track> tracks = store.ordered();
    for (size_t i = 0; i < tracks.size(); i += 1) {
        std::string genre = classifier(tracks[i]).genre;
        counts[genre] += 1;
    }
    return counts;
}

void topGenre(const std::map<std::string, int> &counts, std::string &genre, int &count) {
    genre = "NONE";
    count = 0;
    for (std::map<std::string, int>::const_iterator it = counts.begin();
         it != counts.end(); it++) {
        if (it->second > count) {
            genre = it->first;
            count = it->second;
        }
    }
}
