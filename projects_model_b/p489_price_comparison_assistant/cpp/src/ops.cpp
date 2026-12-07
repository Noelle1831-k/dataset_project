#include "common.hpp"

using namespace std;
using namespace engine;

static CommandResult failure(Status status) {
    CommandResult result;
    result.status = status;
    return result;
}

static bool rangeFor(const string &key, i64 &low, i64 &high) {
    if (key == "price") {
        low = domain::kPriceMin;
        high = domain::kPriceMax;
    } else if (key == "shipping") {
        low = domain::kShipMin;
        high = domain::kShipMax;
    } else if (key == "stock") {
        low = domain::kStockMin;
        high = domain::kStockMax;
    } else if (key == "rating") {
        low = domain::kRatingMin;
        high = domain::kRatingMax;
    } else {
        return false;
    }
    return true;
}

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

namespace engine {

CommandResult OperationEngine::registerOffer(const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return failure(Status::Syntax);
    }
    Offer offer;
    Status status = domain::buildOffer(tokens, offer);
    if (status != Status::Ok) {
        return failure(status);
    }
    if (registry_.has(offer.offerId)) {
        return failure(Status::Dup);
    }
    journal_.capture(registry_);
    registry_.add(offer);
    ostringstream out;
    out << "OK REGISTER offer=" << offer.offerId << " landed=" << offer.landed()
        << " score=" << offer.score() << " rev=" << offer.rev;
    return {Status::Ok, {out.str()}, false};
}

CommandResult OperationEngine::updateOffer(const vector<string> &tokens) {
    if (tokens.size() < 2) {
        return failure(Status::Syntax);
    }
    const string &offerId = tokens[0];
    if (!lex::validIdent(offerId, domain::kOfferIdMax)) {
        return failure(Status::BadArg);
    }
    const Offer *current = registry_.find(offerId);
    if (current == nullptr) {
        return failure(Status::NotFound);
    }
    Offer pending = *current;
    unordered_set<string> seen;
    for (size_t index = 1; index < tokens.size(); ++index) {
        string key;
        string raw;
        if (!lex::splitPair(tokens[index], key, raw)) {
            return failure(Status::Syntax);
        }
        i64 low = 0;
        i64 high = 0;
        if (!rangeFor(key, low, high) || seen.count(key) > 0) {
            return failure(Status::BadArg);
        }
        seen.insert(key);
        i64 value = 0;
        if (domain::parseBounded(raw, low, high, value) != Status::Ok) {
            return failure(Status::BadArg);
        }
        if (key == "price") {
            pending.price = value;
        } else if (key == "shipping") {
            pending.shipping = value;
        } else if (key == "stock") {
            pending.stock = value;
        } else {
            pending.rating = value;
        }
    }
    pending.rev += 1;
    journal_.capture(registry_);
    registry_.save(pending);
    ostringstream out;
    out << "OK UPDATE offer=" << pending.offerId << " landed=" << pending.landed()
        << " score=" << pending.score() << " rev=" << pending.rev;
    return {Status::Ok, {out.str()}, false};
}

CommandResult OperationEngine::removeOffer(const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return failure(Status::Syntax);
    }
    const string &offerId = tokens[0];
    if (!lex::validIdent(offerId, domain::kOfferIdMax)) {
        return failure(Status::BadArg);
    }
    if (!registry_.has(offerId)) {
        return failure(Status::NotFound);
    }
    journal_.capture(registry_);
    registry_.remove(offerId);
    ostringstream out;
    out << "OK REMOVE offer=" << offerId << " remaining=" << registry_.size();
    return {Status::Ok, {out.str()}, false};
}

CommandResult OperationEngine::rollback(const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return failure(Status::Syntax);
    }
    i64 steps = 0;
    if (!lex::parseInt(tokens[0], steps)) {
        return failure(Status::BadArg);
    }
    if (steps < 1 || steps > static_cast<i64>(journal_.count())) {
        return failure(Status::History);
    }
    size_t remaining = 0;
    Status status = journal_.rollback(registry_, steps, remaining);
    if (status != Status::Ok) {
        return failure(status);
    }
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps << " offers=" << remaining;
    return {Status::Ok, {out.str()}, false};
}

}  // namespace engine
