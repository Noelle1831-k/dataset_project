"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const FILTER_KEYS = new Set([
  "retailer", "max_landed", "min_rating", "in_stock", "sort", "desc",
]);
const SORT_MODES = new Set(["landed", "score", "rating", "stock"]);

function primaryValue(offer, mode) {
  if (mode === "landed") {
    return offer.landed();
  }
  if (mode === "score") {
    return offer.score();
  }
  return offer[mode];
}

function compareOffers(left, right, mode, desc) {
  const a = primaryValue(left, mode);
  const b = primaryValue(right, mode);
  if (a !== b) {
    const order = a > b ? 1 : -1;
    return desc ? -order : order;
  }
  if (left.score() !== right.score()) {
    return left.score() > right.score() ? -1 : 1;
  }
  if (left.landed() !== right.landed()) {
    return left.landed() < right.landed() ? -1 : 1;
  }
  if (left.rating !== right.rating) {
    return left.rating > right.rating ? -1 : 1;
  }
  if (left.stock !== right.stock) {
    return left.stock > right.stock ? -1 : 1;
  }
  if (left.offerId === right.offerId) {
    return 0;
  }
  return left.offerId < right.offerId ? -1 : 1;
}

function parseFilterOptions(tokens) {
  const options = {
    retailer: null,
    maxLanded: null,
    minRating: null,
    inStock: null,
    sortMode: "landed",
    desc: false,
  };
  const seen = new Set();
  for (const token of tokens) {
    const pair = lexer.splitPair(token);
    if (pair === null) {
      throw new domain.DomainError(domain.CODES.SYNTAX);
    }
    if (!FILTER_KEYS.has(pair.key) || seen.has(pair.key)) {
      throw new domain.DomainError(domain.CODES.ARG);
    }
    seen.add(pair.key);
    if (pair.key === "retailer") {
      if (!lexer.validIdent(pair.value, domain.LIMITS.retailer)) {
        throw new domain.DomainError(domain.CODES.ARG);
      }
      options.retailer = pair.value;
    } else if (pair.key === "max_landed") {
      options.maxLanded = domain.parseBounded(pair.value, 0, 110000000);
    } else if (pair.key === "min_rating") {
      options.minRating = domain.parseBounded(pair.value, 0, domain.LIMITS.ratingMax);
    } else if (pair.key === "in_stock") {
      options.inStock = domain.parseBounded(pair.value, 0, 1) === 1;
    } else if (pair.key === "sort") {
      if (!SORT_MODES.has(pair.value)) {
        throw new domain.DomainError(domain.CODES.ARG);
      }
      options.sortMode = pair.value;
    } else {
      options.desc = domain.parseBounded(pair.value, 0, 1) === 1;
    }
  }
  return options;
}

function createSearch(registry) {
  function filter(tokens) {
    if (tokens.length < 1) {
      throw new domain.DomainError(domain.CODES.SYNTAX);
    }
    const productId = tokens[0];
    if (!lexer.validIdent(productId, domain.LIMITS.productId)) {
      throw new domain.DomainError(domain.CODES.ARG);
    }
    const options = parseFilterOptions(tokens.slice(1));
    const matches = registry.forProduct(productId).filter((offer) => {
      if (options.retailer !== null && offer.retailer !== options.retailer) {
        return false;
      }
      if (options.maxLanded !== null && offer.landed() > options.maxLanded) {
        return false;
      }
      if (options.minRating !== null && offer.rating < options.minRating) {
        return false;
      }
      if (options.inStock !== null && (offer.stock > 0) !== options.inStock) {
        return false;
      }
      return true;
    });
    if (matches.length === 0) {
      throw new domain.DomainError(domain.CODES.EMPTY);
    }
    matches.sort((a, b) => compareOffers(a, b, options.sortMode, options.desc));
    const lines = [`FILTER product=${productId} matched=${matches.length}`];
    matches.forEach((offer) => lines.push(domain.formatOffer(offer)));
    return lines;
  }

  function compare(tokens) {
    if (tokens.length < 1) {
      throw new domain.DomainError(domain.CODES.SYNTAX);
    }
    const productId = tokens[0];
    if (!lexer.validIdent(productId, domain.LIMITS.productId)) {
      throw new domain.DomainError(domain.CODES.ARG);
    }
    let limit = 5;
    let seen = false;
    for (const token of tokens.slice(1)) {
      const pair = lexer.splitPair(token);
      if (pair === null) {
        throw new domain.DomainError(domain.CODES.SYNTAX);
      }
      if (pair.key !== "limit" || seen) {
        throw new domain.DomainError(domain.CODES.ARG);
      }
      seen = true;
      limit = domain.parseBounded(pair.value, 1, 50);
    }
    const offers = registry.forProduct(productId);
    if (offers.length === 0) {
      throw new domain.DomainError(domain.CODES.EMPTY);
    }
    const ranked = offers.slice().sort((a, b) =>
      compareOffers(a, b, "score", true)).slice(0, limit);
    const best = ranked[0];
    const worst = offers.reduce((high, offer) => Math.max(high, offer.landed()), 0);
    const lines = [
      `COMPARE product=${productId} matched=${offers.length} ranked=${ranked.length} ` +
      `best=${best.offerId} best_landed=${best.landed()} ` +
      `best_score=${best.score()} savings=${worst - best.landed()}`,
    ];
    ranked.forEach((offer, index) => {
      lines.push(`RANK pos=${index + 1} offer=${offer.offerId} ` +
        `landed=${offer.landed()} score=${offer.score()}`);
    });
    return lines;
  }

  return { filter, compare };
}

module.exports = { createSearch, compareOffers };
