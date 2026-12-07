#include "common.hpp"

namespace engine {

i64 nearestRank(const std::vector<i64> &sortedValues, i64 rank) {
    i64 count = static_cast<i64>(sortedValues.size());
    i64 index = (rank * count + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return sortedValues[static_cast<std::size_t>(index)];
}

i64 medianOf(const std::vector<i64> &sortedValues) {
    i64 count = static_cast<i64>(sortedValues.size());
    i64 mid = count / 2;
    if (count % 2 == 1) {
        return sortedValues[static_cast<std::size_t>(mid)];
    }
    return (sortedValues[static_cast<std::size_t>(mid - 1)] + sortedValues[static_cast<std::size_t>(mid)]) / 2;
}

Metrics evaluateMetrics(const std::vector<Book> &books) {
    if (books.empty()) {
        throw EngineError(Status::Empty);
    }
    std::vector<i64> ratings;
    for (const Book &book : books) {
        ratings.push_back(book.rating);
    }
    std::sort(ratings.begin(), ratings.end());
    Metrics metrics;
    metrics.count = static_cast<i64>(ratings.size());
    i64 total = 0;
    for (i64 value : ratings) {
        total += value;
    }
    metrics.mean = total / metrics.count;
    metrics.median = medianOf(ratings);
    metrics.p90 = nearestRank(ratings, 90);
    for (i64 value : ratings) {
        if (value < metrics.mean - 200 || value > metrics.mean + 200) {
            metrics.outliers += 1;
        }
    }
    for (const Book &book : books) {
        metrics.pagesTotal += book.pages;
    }
    std::map<std::string, i64> counts;
    for (const Book &book : books) {
        counts[book.genre] += 1;
    }
    for (const auto &pair : counts) {
        if (pair.second > metrics.topGenreHits) {
            metrics.topGenre = pair.first;
            metrics.topGenreHits = pair.second;
        }
    }
    return metrics;
}

std::vector<std::string> renderMetrics(const Metrics &metrics) {
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(metrics.count));
    lines.push_back("RATING_MEAN " + std::to_string(metrics.mean));
    lines.push_back("RATING_MEDIAN " + std::to_string(metrics.median));
    lines.push_back("RATING_P90 " + std::to_string(metrics.p90));
    lines.push_back("OUTLIERS " + std::to_string(metrics.outliers));
    lines.push_back("PAGES_TOTAL " + std::to_string(metrics.pagesTotal));
    lines.push_back("TOP_GENRE " + metrics.topGenre + "|" + std::to_string(metrics.topGenreHits));
    return lines;
}

std::vector<Book> selectPopulation(const std::vector<Book> &books, const std::vector<std::string> &tokens) {
    std::vector<std::pair<std::string, std::string>> pairs = parsePairs(tokens, {"genre", "status"});
    std::string genre;
    std::string status;
    for (const auto &pair : pairs) {
        if (pair.first == "genre") {
            genre = toLower(trim(pair.second));
            if (genre.empty()) {
                throw EngineError(Status::BadArg);
            }
        } else {
            status = toLower(trim(pair.second));
            if (status != "available" && status != "borrowed" && status != "wishlist" && status != "lost") {
                throw EngineError(Status::BadArg);
            }
        }
    }
    std::vector<Book> chosen;
    for (const Book &book : books) {
        if (!genre.empty() && book.genre != genre) {
            continue;
        }
        if (!status.empty() && book.status != status) {
            continue;
        }
        chosen.push_back(book);
    }
    if (chosen.empty()) {
        throw EngineError(Status::Empty);
    }
    return chosen;
}

}  // namespace engine
