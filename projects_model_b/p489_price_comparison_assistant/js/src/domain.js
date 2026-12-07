"use strict";

const lexer = require("./lexer");

const LIMITS = Object.freeze({
  offerId: 24,
  productId: 24,
  retailer: 16,
  priceMin: 1,
  priceMax: 100000000,
  shipMin: 0,
  shipMax: 1000000,
  stockMin: 0,
  stockMax: 1000000,
  ratingMin: 0,
  ratingMax: 10000,
});

const CODES = Object.freeze({
  OK: "OK",
  ARG: "ERR ARG",
  SYNTAX: "ERR SYNTAX",
  DUP: "ERR DUP",
  NOT_FOUND: "ERR NOT_FOUND",
  EMPTY: "ERR EMPTY",
  HISTORY: "ERR HISTORY",
  UNKNOWN: "ERR UNKNOWN",
});

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.name = "DomainError";
    this.code = code;
  }
}

function parseBounded(raw, low, high) {
  const value = lexer.parseIntStrict(raw);
  if (value === null || value < low || value > high) {
    throw new DomainError(CODES.ARG);
  }
  return value;
}

function buildOffer(tokens) {
  if (tokens.length !== 7) {
    throw new DomainError(CODES.SYNTAX);
  }
  if (!lexer.validIdent(tokens[0], LIMITS.offerId) ||
      !lexer.validIdent(tokens[1], LIMITS.productId) ||
      !lexer.validIdent(tokens[2], LIMITS.retailer)) {
    throw new DomainError(CODES.ARG);
  }
  const offer = {
    offerId: tokens[0],
    productId: tokens[1],
    retailer: tokens[2],
    price: parseBounded(tokens[3], LIMITS.priceMin, LIMITS.priceMax),
    shipping: parseBounded(tokens[4], LIMITS.shipMin, LIMITS.shipMax),
    stock: parseBounded(tokens[5], LIMITS.stockMin, LIMITS.stockMax),
    rating: parseBounded(tokens[6], LIMITS.ratingMin, LIMITS.ratingMax),
    rev: 1,
  };
  offer.landed = () => offer.price + offer.shipping;
  offer.score = () => Math.floor((offer.rating * 1000000) / offer.landed());
  return offer;
}

function cloneOffer(offer) {
  const copy = Object.assign({}, offer);
  copy.landed = () => copy.price + copy.shipping;
  copy.score = () => Math.floor((copy.rating * 1000000) / copy.landed());
  return copy;
}

function formatOffer(offer) {
  return `OFFER id=${offer.offerId} product=${offer.productId} ` +
    `retailer=${offer.retailer} landed=${offer.landed()} score=${offer.score()} ` +
    `rating=${offer.rating} stock=${offer.stock} rev=${offer.rev}`;
}

module.exports = {
  LIMITS,
  CODES,
  DomainError,
  parseBounded,
  buildOffer,
  cloneOffer,
  formatOffer,
};
