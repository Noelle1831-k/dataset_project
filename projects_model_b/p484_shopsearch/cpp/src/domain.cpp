#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

namespace {
constexpr i64 kPriceMin = 1;
constexpr i64 kPriceMax = 100000000;
constexpr i64 kStockMin = 0;
constexpr i64 kStockMax = 10000000;
constexpr i64 kRatingMin = 0;
constexpr i64 kRatingMax = 50000;
constexpr size_t kIdLimit = 16;
}  // namespace

Product build_product(const vector<string> &args) {
    if (args.size() != 6) {
        throw ProtocolError("SYNTAX", "REGISTER expects 6 fields");
    }
    Product product;
    product.pid = parse_word(args[0], kIdLimit);
    product.name = parse_word(args[1], 24);
    product.category = parse_word(args[2], 24);
    product.price = parse_int(args[3], kPriceMin, kPriceMax);
    product.stock = parse_int(args[4], kStockMin, kStockMax);
    product.rating = parse_int(args[5], kRatingMin, kRatingMax);
    return product;
}

NumericFields numeric_fields(const vector<string> &args) {
    if (args.size() != 3) {
        throw ProtocolError("SYNTAX", "UPDATE expects id and 3 values");
    }
    NumericFields fields;
    fields.price = parse_int(args[0], kPriceMin, kPriceMax);
    fields.stock = parse_int(args[1], kStockMin, kStockMax);
    fields.rating = parse_int(args[2], kRatingMin, kRatingMax);
    return fields;
}
}  // namespace engine
