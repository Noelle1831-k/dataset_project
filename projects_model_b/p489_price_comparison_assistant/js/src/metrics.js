"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function evaluateMetrics(offers) {
  const landed = offers.map((offer) => offer.landed()).sort((a, b) => a - b);
  const count = landed.length;

  function meanLanded() {
    const total = landed.reduce((sum, value) => sum + value, 0);
    return Math.floor(total / count);
  }

  function medianLanded() {
    return landed[Math.floor((count - 1) / 2)];
  }

  function p90Landed() {
    const index = Math.floor((9 * count + 9) / 10) - 1;
    return landed[index];
  }

  function averageRating() {
    const total = offers.reduce((sum, offer) => sum + offer.rating, 0);
    return Math.floor(total / count);
  }

  function outlierCount() {
    const threshold = 2 * medianLanded();
    return landed.filter((value) => value > threshold).length;
  }

  return {
    landed,
    meanLanded,
    medianLanded,
    p90Landed,
    averageRating,
    outlierCount,
  };
}

function renderReport(registry, tokens) {
  if (tokens.length > 1) {
    throw new domain.DomainError(domain.CODES.SYNTAX);
  }
  let productId = null;
  if (tokens.length === 1) {
    const pair = lexer.splitPair(tokens[0]);
    if (pair === null) {
      throw new domain.DomainError(domain.CODES.SYNTAX);
    }
    if (pair.key !== "product" ||
        !lexer.validIdent(pair.value, domain.LIMITS.productId)) {
      throw new domain.DomainError(domain.CODES.ARG);
    }
    productId = pair.value;
  }
  const offers = productId === null ? registry.all() : registry.forProduct(productId);
  if (offers.length === 0) {
    throw new domain.DomainError(domain.CODES.EMPTY);
  }
  const stats = evaluateMetrics(offers);
  const totals = registry.counts(offers);
  const instock = offers.filter((offer) => offer.stock > 0).length;
  const scope = productId === null ? "all" : productId;
  return [`REPORT scope=${scope} offers=${offers.length} ` +
    `products=${totals.products} retailers=${totals.retailers} instock=${instock} ` +
    `mean_landed=${stats.meanLanded()} median_landed=${stats.medianLanded()} ` +
    `p90_landed=${stats.p90Landed()} min_landed=${stats.landed[0]} ` +
    `max_landed=${stats.landed[stats.landed.length - 1]} ` +
    `avg_rating=${stats.averageRating()} outliers=${stats.outlierCount()}`];
}

module.exports = { evaluateMetrics, renderReport };
