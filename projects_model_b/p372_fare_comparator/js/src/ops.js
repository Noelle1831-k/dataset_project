"use strict";
// Stateful fare operations and reversible policy application.
const { InputError } = require("./lexer");
const { Quote, registration, updateRequest, quoteRequest, stepsRequest } = require("./domain");
const { renderQuoteLines, renderRollback } = require("./metrics");

function createEngine(registry, journal) {
  function register(pairs) {
    const provider = registration(pairs);
    if (registry.findProvider(provider.ident) !== undefined) {
      throw new InputError("DUPLICATE");
    }
    journal.recordProvider(registry.providers.length);
    registry.addProvider(provider);
    return ["OK provider=" + provider.ident + " mode=" + provider.mode];
  }

  function update(pairs) {
    const request = updateRequest(pairs);
    const provider = registry.findProvider(request.ident);
    if (provider === undefined) throw new InputError("NOT_FOUND");
    const index = registry.providers.indexOf(provider);
    journal.recordDiscount(index, provider.discountBp);
    registry.updateDiscount(request.ident, request.discount);
    return ["OK provider=" + request.ident + " discount_bp=" + request.discount];
  }

  function quote(pairs) {
    const request = quoteRequest(pairs);
    if (registry.providers.length === 0) throw new InputError("EMPTY");
    const ranked = registry.providers.map((provider) => ({
      fare: provider.fare(request.distance, request.duration),
      provider,
    }));
    ranked.sort((left, right) => {
      if (left.fare !== right.fare) return left.fare - right.fare;
      if (left.provider.ident < right.provider.ident) return -1;
      if (left.provider.ident > right.provider.ident) return 1;
      return 0;
    });
    journal.recordQuotes(registry.quotes.length);
    const batch = ranked.map((entry, rank) => new Quote(
      request.route, entry.provider.ident, entry.provider.mode, entry.fare, rank === 0,
    ));
    registry.addQuotes(batch);
    return renderQuoteLines(batch, ranked);
  }

  function rollback(pairs) {
    const steps = stepsRequest(pairs);
    if (journal.count() === 0) throw new InputError("EMPTY");
    let undone = 0;
    while (undone < steps) {
      const entry = journal.pop();
      if (entry === undefined) break;
      if (entry.kind === "provider") {
        registry.removeProviderAt(entry.index);
      } else if (entry.kind === "discount") {
        registry.providers[entry.index].discountBp = entry.oldDiscount;
      } else {
        registry.truncateQuotes(entry.oldCount);
      }
      undone += 1;
    }
    return [renderRollback(undone, journal.count())];
  }

  return { registry, journal, register, update, quote, rollback };
}

module.exports = { createEngine };
