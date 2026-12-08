#include "common.hpp"
using namespace std;
namespace engine {

i64 Provider::fare(i64 distanceM, i64 durationS) const {
    i64 subtotal = base;
    subtotal += (perKm * distanceM) / 1000;
    subtotal += (perMin * durationS) / 60;
    return subtotal - (subtotal * discountBp) / 10000;
}

Provider registration(const Args &args) {
    requireKeys(args, {"provider", "mode", "base", "km", "min"});
    Provider provider;
    provider.ident = textField(args, "provider", 16);
    provider.mode = args.at("mode");
    if (provider.mode != "bus" && provider.mode != "rail" &&
        provider.mode != "taxi" && provider.mode != "rideshare") {
        throw Error{"BAD_VALUE"};
    }
    provider.base = intField(args, "base", 0, 100000000);
    provider.perKm = intField(args, "km", 0, 10000);
    provider.perMin = intField(args, "min", 0, 10000);
    return provider;
}

pair<string, i64> updateRequest(const Args &args) {
    requireKeys(args, {"provider", "discount"});
    string ident = textField(args, "provider", 16);
    i64 discount = intField(args, "discount", 0, 9000);
    return make_pair(ident, discount);
}

pair<string, size_t> filterRequest(const Args &args) {
    requireKeys(args, {"mode", "max_fare"});
    string mode = args.at("mode");
    if (mode != "bus" && mode != "rail" && mode != "taxi" && mode != "rideshare") {
        throw Error{"BAD_VALUE"};
    }
    i64 maximum = intField(args, "max_fare", 0, 100000000);
    return make_pair(mode, static_cast<size_t>(maximum));
}

i64 kRequest(const Args &args) {
    requireKeys(args, {"k"});
    return intField(args, "k", 1, 20);
}

i64 stepsRequest(const Args &args) {
    requireKeys(args, {"steps"});
    return intField(args, "steps", 1, 1000);
}
}  // namespace engine
