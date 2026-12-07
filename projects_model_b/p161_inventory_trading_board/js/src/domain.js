"use strict";

// Domain constants, entity builders and numeric invariant helpers.
const INITIAL_BALANCE = 100000;
const FEE_BPS = 250;
const MAX_QTY = 1000;
const MAX_PRICE = 100000000;
const MIN_PRICE = 1;
const RATING_MIN = 1;
const RATING_MAX = 5;
const FILTER_DEFAULT_LIMIT = 5;
const FILTER_MAX_LIMIT = 50;
const MAX_PLAYERS = 64;
const MAX_LISTINGS = 128;
const MAX_JOURNAL = 256;

function makePlayer(pid, flair) {
  return {
    id: pid,
    flair: flair,
    balance: INITIAL_BALANCE,
    rating_sum: 0,
    rating_count: 0,
  };
}

function makeListing(lid, seller, item, cat, qty, price) {
  return {
    id: lid,
    seller: seller,
    item: item,
    cat: cat,
    qty: qty,
    price: price,
  };
}

function validQty(qty) {
  return qty !== null && qty >= MIN_PRICE && qty <= MAX_QTY;
}

function validPrice(price) {
  return price !== null && price >= MIN_PRICE && price <= MAX_PRICE;
}

function tradeCost(price, qty) {
  return price * qty;
}

function tradeFee(cost) {
  return Math.floor((cost * FEE_BPS) / 10000);
}

function isValidScore(score) {
  return score !== null && score >= RATING_MIN && score <= RATING_MAX;
}

function categoryMatches(wanted, actual) {
  return wanted === "*" || wanted === actual;
}

module.exports = {
  INITIAL_BALANCE, FEE_BPS, MAX_QTY, MAX_PRICE, MIN_PRICE, RATING_MIN,
  RATING_MAX, FILTER_DEFAULT_LIMIT, FILTER_MAX_LIMIT, MAX_PLAYERS,
  MAX_LISTINGS, MAX_JOURNAL, makePlayer, makeListing, validQty, validPrice,
  tradeCost, tradeFee, isValidScore, categoryMatches,
};
