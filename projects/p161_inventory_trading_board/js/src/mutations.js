"use strict";

const { bounded, validWord } = require("./parser");
const { Listing } = require("./store");

const MAX_PRICE = 1000000000;
const MAX_QTY = 1000000000;

function addListing(board, history, args) {
  if (args.length !== 6) {
    return "ERR ARG";
  }
  const [itemId, owner, name, priceToken, qtyToken, category] = args;
  if (!validWord(itemId) || !validWord(owner)) {
    return "ERR ARG";
  }
  if (!validWord(name) || !validWord(category)) {
    return "ERR ARG";
  }
  const price = bounded(priceToken, 0, MAX_PRICE);
  const qty = bounded(qtyToken, 1, MAX_QTY);
  if (price === null || qty === null) {
    return "ERR ARG";
  }
  if (board.getListing(itemId) !== undefined) {
    return "ERR EXISTS";
  }
  history.record(board);
  board.ensurePlayer(owner);
  board.addListing(new Listing(itemId, owner, name, category, price, qty));
  return `OK ADD ${itemId}`;
}

function updateListing(board, history, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const itemId = args[0];
  const price = bounded(args[1], 0, MAX_PRICE);
  const qty = bounded(args[2], 0, MAX_QTY);
  if (!validWord(itemId) || price === null || qty === null) {
    return "ERR ARG";
  }
  const listing = board.getListing(itemId);
  if (listing === undefined) {
    return "ERR NOT_FOUND";
  }
  history.record(board);
  listing.price = price;
  listing.qty = qty;
  return `OK UPDATE ${itemId}`;
}

function deleteListing(board, history, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const itemId = args[0];
  if (!validWord(itemId)) {
    return "ERR ARG";
  }
  if (board.getListing(itemId) === undefined) {
    return "ERR NOT_FOUND";
  }
  history.record(board);
  board.removeListing(itemId);
  return `OK DEL ${itemId}`;
}

function buyListing(board, history, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const [itemId, buyerId, qtyToken] = args;
  const qty = bounded(qtyToken, 1, MAX_QTY);
  if (!validWord(itemId) || !validWord(buyerId) || qty === null) {
    return "ERR ARG";
  }
  const listing = board.getListing(itemId);
  if (listing === undefined) {
    return "ERR NOT_FOUND";
  }
  if (!listing.active()) {
    return "ERR QTY";
  }
  if (qty > listing.qty) {
    return "ERR QTY";
  }
  if (buyerId === listing.owner) {
    return "ERR SELF";
  }
  let buyer = board.players.get(buyerId);
  const buyerGold = buyer === undefined ? board.startGold : buyer.gold;
  const total = listing.price * qty;
  if (total > buyerGold) {
    return "ERR GOLD";
  }
  history.record(board);
  if (buyer === undefined) {
    buyer = board.ensurePlayer(buyerId);
  }
  const seller = board.ensurePlayer(listing.owner);
  buyer.gold -= total;
  buyer.spent += total;
  buyer.trades += 1;
  seller.gold += total;
  seller.revenue += total;
  seller.trades += 1;
  listing.qty -= qty;
  board.tradeCount += 1;
  board.volume += total;
  board.nextTrade += 1;
  return `OK BUY ${itemId} ${qty} ${total} ${buyer.gold}`;
}

function ratePlayer(board, history, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const playerId = args[0];
  const score = bounded(args[1], 1, 5);
  if (!validWord(playerId) || score === null) {
    return "ERR ARG";
  }
  const player = board.players.get(playerId);
  if (player === undefined) {
    return "ERR NOT_FOUND";
  }
  history.record(board);
  player.ratingSum += score;
  player.ratingCount += 1;
  return `OK RATE ${playerId} ${player.avgX100()}`;
}

module.exports = {
  addListing, updateListing, deleteListing, buyListing, ratePlayer,
};
