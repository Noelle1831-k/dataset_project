#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct FilterOptions {
    bool hasRetailer = false;
    string retailer;
    bool hasMaxLanded = false;
    i64 maxLanded = 0;
    bool hasMinRating = false;
    i64 minRating = 0;
    int inStock = -1;
    string sortMode = "landed";
    bool desc = false;
};

CommandResult failure(Status status) {
    CommandResult result;
    result.status = status;
    return result;
}

i64 primaryValue(const Offer &offer, const string &mode) {
    if (mode == "landed") {
        return offer.landed();
    }
    if (mode == "score") {
        return offer.score();
    }
    if (mode == "rating") {
        return offer.rating;
    }
    return offer.stock;
}

int compareOffers(const Offer &left, const Offer &right,
                  const string &mode, bool desc) {
    const i64 a = primaryValue(left, mode);
    const i64 b = primaryValue(right, mode);
    if (a != b) {
        const int order = a > b ? 1 : -1;
        return desc ? -order : order;
    }
    if (left.score() != right.score()) {
        return left.score() > right.score() ? -1 : 1;
    }
    if (left.landed() != right.landed()) {
        return left.landed() < right.landed() ? -1 : 1;
    }
    if (left.rating != right.rating) {
        return left.rating > right.rating ? -1 : 1;
    }
    if (left.stock != right.stock) {
        return left.stock > right.stock ? -1 : 1;
    }
    if (left.offerId == right.offerId) {
        return 0;
    }
    return left.offerId < right.offerId ? -1 : 1;
}

Status parseFilterOptions(const vector<string> &tokens, FilterOptions &options) {
    unordered_set<string> seen;
    for (const string &token : tokens) {
        string key;
        string raw;
        if (!lex::splitPair(token, key, raw)) {
            return Status::Syntax;
        }
        if (seen.count(key) > 0) {
            return Status::BadArg;
        }
        seen.insert(key);
        if (key == "retailer") {
            if (!lex::validIdent(raw, domain::kRetailerMax)) {
                return Status::BadArg;
            }
            options.hasRetailer = true;
            options.retailer = raw;
        } else if (key == "max_landed") {
            if (domain::parseBounded(raw, 0, 110000000, options.maxLanded) != Status::Ok) {
                return Status::BadArg;
            }
            options.hasMaxLanded = true;
        } else if (key == "min_rating") {
            if (domain::parseBounded(raw, 0, domain::kRatingMax, options.minRating) != Status::Ok) {
                return Status::BadArg;
            }
            options.hasMinRating = true;
        } else if (key == "in_stock") {
            i64 value = 0;
            if (domain::parseBounded(raw, 0, 1, value) != Status::Ok) {
                return Status::BadArg;
            }
            options.inStock = static_cast<int>(value);
        } else if (key == "sort") {
            if (raw != "landed" && raw != "score" && raw != "rating" && raw != "stock") {
                return Status::BadArg;
            }
            options.sortMode = raw;
        } else if (key == "desc") {
            i64 value = 0;
            if (domain::parseBounded(raw, 0, 1, value) != Status::Ok) {
                return Status::BadArg;
            }
            options.desc = value == 1;
        } else {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

}  // namespace

namespace engine {

SearchEngine::SearchEngine(const Registry &registry) : registry_(registry) {}

CommandResult SearchEngine::filter(const vector<string> &tokens) const {
    if (tokens.empty()) {
        return failure(Status::Syntax);
    }
    const string &productId = tokens[0];
    if (!lex::validIdent(productId, domain::kProductIdMax)) {
        return failure(Status::BadArg);
    }
    FilterOptions options;
    const Status parsed = parseFilterOptions(
        vector<string>(tokens.begin() + 1, tokens.end()), options);
    if (parsed != Status::Ok) {
        return failure(parsed);
    }
    vector<Offer> matches;
    for (const Offer &offer : registry_.forProduct(productId)) {
        if (options.hasRetailer && offer.retailer != options.retailer) {
            continue;
        }
        if (options.hasMaxLanded && offer.landed() > options.maxLanded) {
            continue;
        }
        if (options.hasMinRating && offer.rating < options.minRating) {
            continue;
        }
        if (options.inStock >= 0 && (offer.stock > 0) != (options.inStock == 1)) {
            continue;
        }
        matches.push_back(offer);
    }
    if (matches.empty()) {
        return failure(Status::Empty);
    }
    sort(matches.begin(), matches.end(), [&options](const Offer &left, const Offer &right) {
        return compareOffers(left, right, options.sortMode, options.desc) < 0;
    });
    ostringstream header;
    header << "FILTER product=" << productId << " matched=" << matches.size();
    CommandResult result;
    result.lines.push_back(header.str());
    for (const Offer &offer : matches) {
        result.lines.push_back(domain::formatOffer(offer));
    }
    return result;
}

CommandResult SearchEngine::compare(const vector<string> &tokens) const {
    if (tokens.empty()) {
        return failure(Status::Syntax);
    }
    const string &productId = tokens[0];
    if (!lex::validIdent(productId, domain::kProductIdMax)) {
        return failure(Status::BadArg);
    }
    i64 limit = 5;
    bool seen = false;
    for (size_t index = 1; index < tokens.size(); ++index) {
        string key;
        string raw;
        if (!lex::splitPair(tokens[index], key, raw)) {
            return failure(Status::Syntax);
        }
        if (key != "limit" || seen) {
            return failure(Status::BadArg);
        }
        seen = true;
        if (domain::parseBounded(raw, 1, 50, limit) != Status::Ok) {
            return failure(Status::BadArg);
        }
    }
    vector<Offer> offers = registry_.forProduct(productId);
    if (offers.empty()) {
        return failure(Status::Empty);
    }
    vector<Offer> ranked = offers;
    sort(ranked.begin(), ranked.end(), [](const Offer &left, const Offer &right) {
        return compareOffers(left, right, "score", true) < 0;
    });
    if (static_cast<i64>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    const Offer &best = ranked.front();
    i64 worst = 0;
    for (const Offer &offer : offers) {
        if (offer.landed() > worst) {
            worst = offer.landed();
        }
    }
    ostringstream header;
    header << "COMPARE product=" << productId << " matched=" << offers.size()
           << " ranked=" << ranked.size() << " best=" << best.offerId
           << " best_landed=" << best.landed() << " best_score=" << best.score()
           << " savings=" << worst - best.landed();
    CommandResult result;
    result.lines.push_back(header.str());
    for (size_t index = 0; index < ranked.size(); ++index) {
        ostringstream row;
        row << "RANK pos=" << index + 1 << " offer=" << ranked[index].offerId
            << " landed=" << ranked[index].landed()
            << " score=" << ranked[index].score();
        result.lines.push_back(row.str());
    }
    return result;
}

}  // namespace engine
