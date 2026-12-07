"use strict";

// Predicate filtering, inclusive price scans and deterministic ranking.
const domain = require("./domain");

function matchingListings(reg, cat, maxPrice) {
  const rows = [];
  reg.listingsKeys().forEach((lid) => {
    const listing = reg.listing(lid);
    if (!listing) {
      return;
    }
    if (!domain.categoryMatches(cat, listing.cat)) {
      return;
    }
    if (listing.price > maxPrice) {
      return;
    }
    rows.push(listing);
  });
  return rows;
}

function rankRows(reg, listings) {
  const rows = [];
  for (let i = 0; i < listings.length; i += 1) {
    const listing = listings[i];
    rows.push({ listing: listing, rating: reg.meanBps(listing.seller) });
  }
  rows.sort((left, right) => {
    if (left.listing.price !== right.listing.price) {
      return left.listing.price - right.listing.price;
    }
    if (left.rating !== right.rating) {
      return right.rating - left.rating;
    }
    return left.listing.id < right.listing.id ? -1 : 1;
  });
  return rows;
}

function queryBoard(reg, cat, maxPrice, limit) {
  const ranked = rankRows(reg, matchingListings(reg, cat, maxPrice));
  return { rows: ranked.slice(0, limit), total: ranked.length };
}

module.exports = { matchingListings, rankRows, queryBoard };
