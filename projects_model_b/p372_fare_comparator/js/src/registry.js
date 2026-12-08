"use strict";
// Indexed repositories exposed through a module closure.
function createRegistry() {
  const providers = [];
  const quotes = [];

  function findProvider(ident) {
    for (const provider of providers) {
      if (provider.ident === ident) return provider;
    }
    return undefined;
  }

  function addProvider(provider) {
    providers.push(provider);
    return providers.length;
  }

  function updateDiscount(ident, discount) {
    const provider = findProvider(ident);
    if (provider !== undefined) provider.discountBp = discount;
    return provider;
  }

  function addQuotes(batch) {
    for (const quote of batch) quotes.push(quote);
    return quotes.length;
  }

  function truncateQuotes(count) {
    if (count < quotes.length) quotes.splice(count, quotes.length - count);
  }

  function removeProviderAt(index) {
    if (index >= 0 && index < providers.length) providers.splice(index, 1);
  }

  return {
    providers,
    quotes,
    findProvider,
    addProvider,
    updateDiscount,
    addQuotes,
    truncateQuotes,
    removeProviderAt,
    providerCount: () => providers.length,
    quoteCount: () => quotes.length,
  };
}

module.exports = { createRegistry };
