#include "common.hpp"
using namespace std;
namespace engine {

Provider *Registry::findProvider(const string &ident) {
    for (Provider &provider : providers) {
        if (provider.ident == ident) return &provider;
    }
    return nullptr;
}

size_t Registry::findIndex(const string &ident) const {
    for (size_t i = 0; i < providers.size(); ++i) {
        if (providers[i].ident == ident) return i;
    }
    return providers.size();
}

void Registry::addProvider(const Provider &provider) {
    providers.push_back(provider);
}

void Registry::removeProviderAt(size_t index) {
    if (index < providers.size()) {
        providers.erase(providers.begin() + static_cast<ptrdiff_t>(index));
    }
}

void Registry::addQuotes(const vector<Quote> &batch) {
    for (const Quote &quote : batch) quotes.push_back(quote);
}

void Registry::truncateQuotes(size_t count) {
    if (count < quotes.size()) quotes.resize(count);
}

size_t Registry::providerCount() const {
    return providers.size();
}

size_t Registry::quoteCount() const {
    return quotes.size();
}
}  // namespace engine
