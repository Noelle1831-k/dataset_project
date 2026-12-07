"use strict";

// Offer filtering, range scans and canonical output formatting.

const { isIdent, parseInteger } = require("./parser");

function parseFilters(args) {
  if (args.length < 1 || args.length > 4) {
    return null;
  }
  const product = args[0];
  if (!isIdent(product)) {
    return null;
  }
  let maxTotal = null;
  let minRating = null;
  let retailer = null;
  if (args.length >= 2) {
    const text = args[1];
    if (text !== "-") {
      maxTotal = parseInteger(text);
      if (maxTotal === null || maxTotal < 0 || maxTotal > 99999999) {
        return null;
      }
    }
  }
  if (args.length >= 3) {
    const text = args[2];
    if (text !== "-") {
      minRating = parseInteger(text);
      if (minRating === null || minRating < 0 || minRating > 500) {
        return null;
      }
    }
  }
  if (args.length >= 4) {
    const text = args[3];
    if (text !== "-") {
      if (!isIdent(text)) {
        return null;
      }
      retailer = text;
    }
  }
  return { product: product, maxTotal: maxTotal, minRating: minRating, retailer: retailer };
}

function matches(offer, maxTotal, minRating, retailer) {
  if (!offer.buyable()) {
    return false;
  }
  if (maxTotal !== null && offer.total() > maxTotal) {
    return false;
  }
  if (minRating !== null && offer.rating < minRating) {
    return false;
  }
  if (retailer !== null && offer.retailer !== retailer) {
    return false;
  }
  return true;
}

function collect(store, criteria) {
  const rows = [];
  for (const offer of store.all()) {
    if (offer.product !== criteria.product) {
      continue;
    }
    if (matches(offer, criteria.maxTotal, criteria.minRating, criteria.retailer)) {
      rows.push(offer);
    }
  }
  return rows;
}

function formatOffer(offer) {
  return "OFFER " + offer.oid + " " + offer.product + " " + offer.retailer +
    " " + offer.total() + " " + offer.rating + " " + offer.stock + " " + offer.coupon;
}

function formatRanked(pos, offer) {
  return "RANK " + pos + " " + offer.oid + " " + offer.product + " " + offer.retailer +
    " " + offer.total() + " " + offer.rating;
}

module.exports = { parseFilters, matches, collect, formatOffer, formatRanked };
