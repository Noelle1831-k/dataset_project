"use strict";

const { bounded, validWord, lowerAscii, compareIds } = require("./parser");

function matches(listing, keyword, maxPrice) {
  if (listing.qty <= 0 || listing.price > maxPrice) {
    return false;
  }
  const name = lowerAscii(listing.name);
  const category = lowerAscii(listing.category);
  return name.includes(keyword) || category.includes(keyword);
}

function listingCompare(left, right) {
  if (left.price !== right.price) {
    return left.price - right.price;
  }
  return compareIds(left.itemId, right.itemId);
}

function searchListings(board, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const keywordToken = args[0];
  if (!validWord(keywordToken)) {
    return "ERR ARG";
  }
  const maxPrice = bounded(args[1], 0, 1000000000);
  if (maxPrice === null) {
    return "ERR ARG";
  }
  const keyword = lowerAscii(keywordToken);
  const rows = [];
  for (const listing of board.listings.values()) {
    if (matches(listing, keyword, maxPrice)) {
      rows.push(listing);
    }
  }
  rows.sort(listingCompare);
  const lines = [`RESULT ${rows.length}`];
  for (const item of rows) {
    lines.push(`${item.itemId} ${item.owner} ${item.price} ` +
      `${item.qty} ${item.name} ${item.category}`);
  }
  return lines.join("\n");
}

module.exports = { matches, searchListings };
