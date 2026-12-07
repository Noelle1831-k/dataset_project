#include "common.hpp"

using namespace std;

namespace engine {
namespace domain {

Status parseBounded(const string &raw, i64 low, i64 high, i64 &value) {
    i64 decoded = 0;
    if (!lex::parseInt(raw, decoded) || decoded < low || decoded > high) {
        return Status::BadArg;
    }
    value = decoded;
    return Status::Ok;
}

Status buildOffer(const vector<string> &tokens, Offer &offer) {
    if (tokens.size() != 7) {
        return Status::Syntax;
    }
    if (!lex::validIdent(tokens[0], kOfferIdMax) ||
        !lex::validIdent(tokens[1], kProductIdMax) ||
        !lex::validIdent(tokens[2], kRetailerMax)) {
        return Status::BadArg;
    }
    Offer candidate;
    candidate.offerId = tokens[0];
    candidate.productId = tokens[1];
    candidate.retailer = tokens[2];
    Status status = parseBounded(tokens[3], kPriceMin, kPriceMax, candidate.price);
    if (status != Status::Ok) {
        return status;
    }
    status = parseBounded(tokens[4], kShipMin, kShipMax, candidate.shipping);
    if (status != Status::Ok) {
        return status;
    }
    status = parseBounded(tokens[5], kStockMin, kStockMax, candidate.stock);
    if (status != Status::Ok) {
        return status;
    }
    status = parseBounded(tokens[6], kRatingMin, kRatingMax, candidate.rating);
    if (status != Status::Ok) {
        return status;
    }
    candidate.rev = 1;
    offer = candidate;
    return Status::Ok;
}

string formatOffer(const Offer &offer) {
    ostringstream out;
    out << "OFFER id=" << offer.offerId << " product=" << offer.productId
        << " retailer=" << offer.retailer << " landed=" << offer.landed()
        << " score=" << offer.score() << " rating=" << offer.rating
        << " stock=" << offer.stock << " rev=" << offer.rev;
    return out.str();
}

const char *code(Status status) {
    switch (status) {
        case Status::Ok:
            return "OK";
        case Status::BadArg:
            return "ERR ARG";
        case Status::NotFound:
            return "ERR NOT_FOUND";
        case Status::Empty:
            return "ERR EMPTY";
        case Status::Dup:
            return "ERR DUP";
        case Status::Syntax:
            return "ERR SYNTAX";
        case Status::History:
            return "ERR HISTORY";
        case Status::Unknown:
            return "ERR UNKNOWN";
        default:
            return "ERR ARG";
    }
}

}  // namespace domain
}  // namespace engine
