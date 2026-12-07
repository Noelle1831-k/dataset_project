"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const UPDATE_RANGES = Object.freeze({
  price: [domain.LIMITS.priceMin, domain.LIMITS.priceMax],
  shipping: [domain.LIMITS.shipMin, domain.LIMITS.shipMax],
  stock: [domain.LIMITS.stockMin, domain.LIMITS.stockMax],
  rating: [domain.LIMITS.ratingMin, domain.LIMITS.ratingMax],
});

function createOperations(registry, journal) {
  function register(tokens) {
    if (tokens.length !== 7) {
      throw new domain.DomainError(domain.CODES.SYNTAX);
    }
    const offer = domain.buildOffer(tokens);
    if (registry.has(offer.offerId)) {
      throw new domain.DomainError(domain.CODES.DUP);
    }
    journal.capture(registry);
    registry.add(offer);
    return `OK REGISTER offer=${offer.offerId} landed=${offer.landed()} ` +
      `score=${offer.score()} rev=${offer.rev}`;
  }

  function update(tokens) {
    if (tokens.length < 2) {
      throw new domain.DomainError(domain.CODES.SYNTAX);
    }
    const offerId = tokens[0];
    if (!lexer.validIdent(offerId, domain.LIMITS.offerId)) {
      throw new domain.DomainError(domain.CODES.ARG);
    }
    const current = registry.get(offerId);
    if (current === null) {
      throw new domain.DomainError(domain.CODES.NOT_FOUND);
    }
    const pending = domain.cloneOffer(current);
    const seen = new Set();
    for (const token of tokens.slice(1)) {
      const pair = lexer.splitPair(token);
      if (pair === null) {
        throw new domain.DomainError(domain.CODES.SYNTAX);
      }
      if (!Object.prototype.hasOwnProperty.call(UPDATE_RANGES, pair.key) ||
          seen.has(pair.key)) {
        throw new domain.DomainError(domain.CODES.ARG);
      }
      seen.add(pair.key);
      const range = UPDATE_RANGES[pair.key];
      pending[pair.key] = domain.parseBounded(pair.value, range[0], range[1]);
    }
    pending.rev += 1;
    journal.capture(registry);
    registry.save(pending);
    return `OK UPDATE offer=${pending.offerId} landed=${pending.landed()} ` +
      `score=${pending.score()} rev=${pending.rev}`;
  }

  function remove(tokens) {
    if (tokens.length !== 1) {
      throw new domain.DomainError(domain.CODES.SYNTAX);
    }
    const offerId = tokens[0];
    if (!lexer.validIdent(offerId, domain.LIMITS.offerId)) {
      throw new domain.DomainError(domain.CODES.ARG);
    }
    if (registry.get(offerId) === null) {
      throw new domain.DomainError(domain.CODES.NOT_FOUND);
    }
    journal.capture(registry);
    registry.remove(offerId);
    return `OK REMOVE offer=${offerId} remaining=${registry.size()}`;
  }

  function rollback(tokens) {
    if (tokens.length !== 1) {
      throw new domain.DomainError(domain.CODES.SYNTAX);
    }
    const steps = lexer.parseIntStrict(tokens[0]);
    if (steps === null) {
      throw new domain.DomainError(domain.CODES.ARG);
    }
    if (steps < 1 || steps > journal.count()) {
      throw new domain.DomainError(domain.CODES.HISTORY);
    }
    const remaining = journal.rollback(registry, steps);
    return `OK ROLLBACK steps=${steps} offers=${remaining}`;
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
