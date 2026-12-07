#include "common.hpp"

namespace engine {

namespace {

std::optional<std::string> lookup(const std::vector<std::pair<std::string, std::string>> &pairs,
                                  const std::string &key) {
    for (const auto &pair : pairs) {
        if (pair.first == key) {
            return pair.second;
        }
    }
    return std::nullopt;
}

void applyBand(Query &query, const std::vector<std::pair<std::string, std::string>> &pairs,
               const std::string &base, i64 low, i64 high) {
    std::optional<std::string> rawLow = lookup(pairs, base + "_min");
    std::optional<std::string> rawHigh = lookup(pairs, base + "_max");
    if (base == "year") {
        if (rawLow.has_value()) query.yearMin = parseInteger(*rawLow, low, high, base);
        if (rawHigh.has_value()) query.yearMax = parseInteger(*rawHigh, low, high, base);
        if (query.yearMin.has_value() && query.yearMax.has_value() && *query.yearMin > *query.yearMax) {
            throw EngineError(Status::Range);
        }
    } else if (base == "rating") {
        if (rawLow.has_value()) query.ratingMin = parseInteger(*rawLow, low, high, base);
        if (rawHigh.has_value()) query.ratingMax = parseInteger(*rawHigh, low, high, base);
        if (query.ratingMin.has_value() && query.ratingMax.has_value() && *query.ratingMin > *query.ratingMax) {
            throw EngineError(Status::Range);
        }
    } else {
        if (rawLow.has_value()) query.pagesMin = parseInteger(*rawLow, low, high, base);
        if (rawHigh.has_value()) query.pagesMax = parseInteger(*rawHigh, low, high, base);
        if (query.pagesMin.has_value() && query.pagesMax.has_value() && *query.pagesMin > *query.pagesMax) {
            throw EngineError(Status::Range);
        }
    }
}

}  // namespace

Query parseQuery(const std::vector<std::string> &tokens) {
    static const std::vector<std::string> keys = {
        "q", "genre", "year_min", "year_max", "rating_min", "rating_max",
        "pages_min", "pages_max", "status", "sort", "limit"};
    std::vector<std::pair<std::string, std::string>> pairs = parsePairs(tokens, keys);
    Query query;
    std::optional<std::string> rawQ = lookup(pairs, "q");
    if (rawQ.has_value()) {
        std::string text = toLower(trim(*rawQ));
        if (text.empty() || text.size() > 120) {
            throw EngineError(Status::BadArg);
        }
        query.q = text;
    }
    std::optional<std::string> rawGenre = lookup(pairs, "genre");
    if (rawGenre.has_value()) {
        std::string genre = toLower(trim(*rawGenre));
        if (genre.empty()) {
            throw EngineError(Status::BadArg);
        }
        query.genre = genre;
    }
    std::optional<std::string> rawStatus = lookup(pairs, "status");
    if (rawStatus.has_value()) {
        std::string status = toLower(trim(*rawStatus));
        if (status != "available" && status != "borrowed" && status != "wishlist" && status != "lost") {
            throw EngineError(Status::BadArg);
        }
        query.status = status;
    }
    std::optional<std::string> rawSort = lookup(pairs, "sort");
    if (rawSort.has_value()) {
        std::string mode = toLower(trim(*rawSort));
        bool known = false;
        for (const std::string &candidate : sortKeys()) {
            if (candidate == mode) {
                known = true;
            }
        }
        if (!known) {
            throw EngineError(Status::BadArg);
        }
        query.sort = mode;
    }
    std::optional<std::string> rawLimit = lookup(pairs, "limit");
    if (rawLimit.has_value()) {
        query.limit = parseInteger(*rawLimit, 1, 1000, "limit");
    }
    applyBand(query, pairs, "year", 0, 9999);
    applyBand(query, pairs, "rating", 0, 1000);
    applyBand(query, pairs, "pages", 0, 100000);
    return query;
}

bool matches(const Book &book, const Query &query) {
    if (query.q.has_value()) {
        std::string haystack = toLower(book.title + " " + book.author + " ");
        for (std::size_t i = 0; i < book.keywords.size(); i += 1) {
            if (i > 0) {
                haystack += " ";
            }
            haystack += book.keywords[i];
        }
        if (haystack.find(*query.q) == std::string::npos) {
            return false;
        }
    }
    if (query.genre.has_value() && book.genre != *query.genre) return false;
    if (query.status.has_value() && book.status != *query.status) return false;
    if (query.yearMin.has_value() && book.year < *query.yearMin) return false;
    if (query.yearMax.has_value() && book.year > *query.yearMax) return false;
    if (query.ratingMin.has_value() && book.rating < *query.ratingMin) return false;
    if (query.ratingMax.has_value() && book.rating > *query.ratingMax) return false;
    if (query.pagesMin.has_value() && book.pages < *query.pagesMin) return false;
    if (query.pagesMax.has_value() && book.pages > *query.pagesMax) return false;
    return true;
}

bool bookLess(const Book &left, const Book &right, const std::string &mode) {
    if (mode == "rating_asc" && left.rating != right.rating) return left.rating < right.rating;
    if (mode == "year_desc" && left.year != right.year) return left.year > right.year;
    if (mode == "year_asc" && left.year != right.year) return left.year < right.year;
    if (mode == "pages_asc" && left.pages != right.pages) return left.pages < right.pages;
    if (mode == "rating_desc" && left.rating != right.rating) return left.rating > right.rating;
    std::string leftTitle = toLower(left.title);
    std::string rightTitle = toLower(right.title);
    if (leftTitle != rightTitle) return leftTitle < rightTitle;
    return left.bid < right.bid;
}

std::vector<std::string> runSearch(const Registry &registry, const std::vector<std::string> &tokens) {
    Query query = parseQuery(tokens);
    std::vector<Book> hits;
    for (const Book &book : registry.allBooks()) {
        if (matches(book, query)) {
            hits.push_back(book);
        }
    }
    std::sort(hits.begin(), hits.end(), [&query](const Book &a, const Book &b) {
        return bookLess(a, b, query.sort);
    });
    i64 limit = query.limit;
    std::vector<std::string> lines;
    i64 returned = static_cast<i64>(hits.size()) < limit ? static_cast<i64>(hits.size()) : limit;
    lines.push_back("OK " + std::to_string(returned));
    for (i64 i = 0; i < returned; i += 1) {
        lines.push_back(renderBook(hits[static_cast<std::size_t>(i)]));
    }
    return lines;
}

std::vector<std::string> runLeaderboard(const Registry &registry, const std::vector<std::string> &tokens) {
    std::vector<std::pair<std::string, std::string>> pairs = parsePairs(tokens, {"k", "genre"});
    std::optional<std::string> rawK = lookup(pairs, "k");
    if (!rawK.has_value()) {
        throw EngineError(Status::BadArg);
    }
    i64 size = parseInteger(*rawK, 1, 100, "k");
    std::string genre;
    std::optional<std::string> rawGenre = lookup(pairs, "genre");
    if (rawGenre.has_value()) {
        genre = toLower(trim(*rawGenre));
        if (genre.empty()) {
            throw EngineError(Status::BadArg);
        }
    }
    std::vector<Book> pool;
    for (const Book &book : registry.allBooks()) {
        if (genre.empty() || book.genre == genre) {
            pool.push_back(book);
        }
    }
    if (pool.empty()) {
        throw EngineError(Status::Empty);
    }
    std::sort(pool.begin(), pool.end(), [](const Book &a, const Book &b) {
        return bookLess(a, b, "rating_desc");
    });
    i64 returned = static_cast<i64>(pool.size()) < size ? static_cast<i64>(pool.size()) : size;
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(returned));
    for (i64 i = 0; i < returned; i += 1) {
        const Book &book = pool[static_cast<std::size_t>(i)];
        lines.push_back(std::to_string(i + 1) + "|" + book.bid + "|" +
                        std::to_string(book.rating) + "|" + book.title);
    }
    return lines;
}

}  // namespace engine
