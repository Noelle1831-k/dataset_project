#include "common.hpp"
using namespace std;
namespace engine {

vector<string> Engine::registerProvider(const Args &args) {
    Provider provider = registration(args);
    if (registry.findProvider(provider.ident) != nullptr) {
        throw Error{"DUPLICATE"};
    }
    journal.recordProvider(registry.providers.size());
    registry.addProvider(provider);
    return {"OK provider=" + provider.ident + " mode=" + provider.mode};
}

vector<string> Engine::update(const Args &args) {
    pair<string, i64> request = updateRequest(args);
    size_t index = registry.findIndex(request.first);
    if (index == registry.providers.size()) throw Error{"NOT_FOUND"};
    Provider &provider = registry.providers[index];
    journal.recordDiscount(index, provider.discountBp);
    provider.discountBp = request.second;
    return {"OK provider=" + request.first + " discount_bp=" + to_string(request.second)};
}

vector<string> Engine::quote(const Args &args) {
    requireKeys(args, {"route", "distance_m", "duration_s"});
    string route = textField(args, "route", 24);
    i64 distance = intField(args, "distance_m", 1, 1000000);
    i64 duration = intField(args, "duration_s", 1, 86400);
    if (registry.providers.empty()) throw Error{"EMPTY"};
    vector<pair<i64, const Provider *>> ranked;
    for (const Provider &provider : registry.providers) {
        ranked.push_back(make_pair(provider.fare(distance, duration), &provider));
    }
    sort(ranked.begin(), ranked.end(), [](const auto &left, const auto &right) {
        if (left.first != right.first) return left.first < right.first;
        return left.second->ident < right.second->ident;
    });
    journal.recordQuotes(registry.quotes.size());
    vector<Quote> batch;
    for (size_t i = 0; i < ranked.size(); ++i) {
        Quote quote;
        quote.route = route;
        quote.provider = ranked[i].second->ident;
        quote.mode = ranked[i].second->mode;
        quote.fare = ranked[i].first;
        quote.best = i == 0;
        batch.push_back(quote);
    }
    registry.addQuotes(batch);
    return renderQuoteLines(batch);
}

vector<string> Engine::rollback(const Args &args) {
    i64 steps = stepsRequest(args);
    if (journal.count() == 0) throw Error{"EMPTY"};
    size_t undone = 0;
    JournalEntry entry;
    while (undone < static_cast<size_t>(steps) && journal.pop(entry)) {
        if (entry.kind == 1) {
            registry.removeProviderAt(entry.index);
        } else if (entry.kind == 2) {
            registry.providers[entry.index].discountBp = entry.oldDiscount;
        } else {
            registry.truncateQuotes(entry.oldCount);
        }
        undone += 1;
    }
    return {renderRollback(undone, journal.count())};
}
}  // namespace engine
