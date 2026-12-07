#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
CommandResult failure(Status status) {
    CommandResult result;
    result.status = status;
    return result;
}
}  // namespace

namespace engine {

ReportEngine::ReportEngine(const Registry &registry) : registry_(registry) {}

i64 ReportEngine::meanLanded(const vector<i64> &landed) {
    i64 total = 0;
    for (i64 value : landed) {
        total += value;
    }
    return total / static_cast<i64>(landed.size());
}

i64 ReportEngine::medianLanded(const vector<i64> &landed) {
    return landed[(landed.size() - 1) / 2];
}

i64 ReportEngine::p90Landed(const vector<i64> &landed) {
    const size_t index = (9 * landed.size() + 9) / 10 - 1;
    return landed[index];
}

i64 ReportEngine::averageRating(const vector<Offer> &offers) {
    i64 total = 0;
    for (const Offer &offer : offers) {
        total += offer.rating;
    }
    return total / static_cast<i64>(offers.size());
}

i64 ReportEngine::outlierCount(const vector<i64> &landed) {
    const i64 threshold = 2 * medianLanded(landed);
    i64 count = 0;
    for (i64 value : landed) {
        if (value > threshold) {
            count += 1;
        }
    }
    return count;
}

CommandResult ReportEngine::report(const vector<string> &tokens) const {
    if (tokens.size() > 1) {
        return failure(Status::Syntax);
    }
    bool hasProduct = false;
    string productId;
    if (tokens.size() == 1) {
        string key;
        string raw;
        if (!lex::splitPair(tokens[0], key, raw)) {
            return failure(Status::Syntax);
        }
        if (key != "product" || !lex::validIdent(raw, domain::kProductIdMax)) {
            return failure(Status::BadArg);
        }
        hasProduct = true;
        productId = raw;
    }
    vector<Offer> offers = hasProduct ? registry_.forProduct(productId) : registry_.all();
    if (offers.empty()) {
        return failure(Status::Empty);
    }
    vector<i64> landed;
    i64 instock = 0;
    for (const Offer &offer : offers) {
        landed.push_back(offer.landed());
        if (offer.stock > 0) {
            instock += 1;
        }
    }
    sort(landed.begin(), landed.end());
    const pair<size_t, size_t> totals = registry_.counts(offers);
    ostringstream out;
    out << "REPORT scope=" << (hasProduct ? productId : "all")
        << " offers=" << offers.size() << " products=" << totals.first
        << " retailers=" << totals.second << " instock=" << instock
        << " mean_landed=" << meanLanded(landed)
        << " median_landed=" << medianLanded(landed)
        << " p90_landed=" << p90Landed(landed) << " min_landed=" << landed.front()
        << " max_landed=" << landed.back()
        << " avg_rating=" << averageRating(offers)
        << " outliers=" << outlierCount(landed);
    return {Status::Ok, {out.str()}, false};
}

}  // namespace engine
