"use strict";

// Stateful trading operations, policy guards and rollback orchestration.
const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

function createEngine(board, journal) {
  function commit() {
    journal.capture(board);
  }

  function register(tokens) {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX args"];
    }
    const pid = tokens[1];
    const flair = tokens[2];
    if (!lexer.isValidId(pid)) {
      return ["ERR BAD_ARG pid"];
    }
    if (!lexer.isValidId(flair)) {
      return ["ERR BAD_ARG flair"];
    }
    if (board.player(pid) !== undefined) {
      return ["ERR DUP_PLAYER " + pid];
    }
    if (board.playerCount() >= domain.MAX_PLAYERS) {
      return ["ERR FULL players"];
    }
    commit();
    board.addPlayer(domain.makePlayer(pid, flair));
    return ["OK REGISTER pid=" + pid + " flair=" + flair +
      " balance=" + domain.INITIAL_BALANCE];
  }

  function post(tokens) {
    if (tokens.length !== 7) {
      return ["ERR SYNTAX args"];
    }
    const lid = tokens[1];
    const seller = tokens[2];
    const item = tokens[3];
    const cat = tokens[4];
    const fields = [["lid", lid], ["seller", seller], ["item", item], ["cat", cat]];
    for (let i = 0; i < fields.length; i += 1) {
      if (!lexer.isValidId(fields[i][1])) {
        return ["ERR BAD_ARG " + fields[i][0]];
      }
    }
    const qty = lexer.parseUint(tokens[5], 1, domain.MAX_QTY);
    const price = lexer.parseUint(tokens[6], 1, domain.MAX_PRICE);
    if (qty === null) {
      return ["ERR BAD_ARG qty"];
    }
    if (price === null) {
      return ["ERR BAD_ARG price"];
    }
    if (board.player(seller) === undefined) {
      return ["ERR NO_PLAYER " + seller];
    }
    if (board.listing(lid) !== undefined) {
      return ["ERR DUP_LISTING " + lid];
    }
    if (board.listingCount() >= domain.MAX_LISTINGS) {
      return ["ERR FULL listings"];
    }
    commit();
    board.addListing(domain.makeListing(lid, seller, item, cat, qty, price));
    return ["OK POST lid=" + lid + " seller=" + seller + " item=" + item +
      " cat=" + cat + " qty=" + qty + " price=" + price];
  }

  function buy(tokens) {
    if (tokens.length !== 4) {
      return ["ERR SYNTAX args"];
    }
    const lid = tokens[1];
    const buyer = tokens[2];
    if (!lexer.isValidId(lid)) {
      return ["ERR BAD_ARG lid"];
    }
    if (!lexer.isValidId(buyer)) {
      return ["ERR BAD_ARG buyer"];
    }
    const qty = lexer.parseUint(tokens[3], 1, domain.MAX_QTY);
    if (qty === null) {
      return ["ERR BAD_ARG qty"];
    }
    const listing = board.listing(lid);
    if (listing === undefined) {
      return ["ERR NO_LISTING " + lid];
    }
    const payer = board.player(buyer);
    if (payer === undefined) {
      return ["ERR NO_PLAYER " + buyer];
    }
    if (listing.seller === buyer) {
      return ["ERR SELF_TRADE " + lid];
    }
    if (qty > listing.qty) {
      return ["ERR QTY_SHORT avail=" + listing.qty];
    }
    const cost = domain.tradeCost(listing.price, qty);
    if (payer.balance < cost) {
      return ["ERR FUNDS need=" + cost + " have=" + payer.balance];
    }
    commit();
    const fee = domain.tradeFee(cost);
    const net = cost - fee;
    payer.balance -= cost;
    board.player(listing.seller).balance += net;
    listing.qty -= qty;
    const left = listing.qty;
    board.counter.trades += 1;
    board.counter.gmv += cost;
    board.counter.fees += fee;
    if (left === 0) {
      board.dropListing(lid);
    }
    return [metrics.renderTrade(lid, qty, cost, fee, net, payer.balance, left)];
  }

  function remove(tokens) {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX args"];
    }
    const lid = tokens[1];
    const seller = tokens[2];
    if (!lexer.isValidId(lid)) {
      return ["ERR BAD_ARG lid"];
    }
    if (!lexer.isValidId(seller)) {
      return ["ERR BAD_ARG seller"];
    }
    const listing = board.listing(lid);
    if (listing === undefined) {
      return ["ERR NO_LISTING " + lid];
    }
    if (listing.seller !== seller) {
      return ["ERR NOT_OWNER " + lid];
    }
    commit();
    const qty = listing.qty;
    board.dropListing(lid);
    board.counter.removed += 1;
    return [metrics.renderRemove(lid, qty)];
  }

  function rate(tokens) {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX args"];
    }
    const pid = tokens[1];
    if (!lexer.isValidId(pid)) {
      return ["ERR BAD_ARG pid"];
    }
    const score = lexer.parseUint(tokens[2], domain.RATING_MIN, domain.RATING_MAX);
    if (score === null) {
      return ["ERR BAD_ARG score"];
    }
    const entity = board.player(pid);
    if (entity === undefined) {
      return ["ERR NO_PLAYER " + pid];
    }
    commit();
    entity.rating_sum += score;
    entity.rating_count += 1;
    const mean = metrics.ratingBps(entity.rating_sum, entity.rating_count);
    return [metrics.renderRate(pid, score, entity.rating_count, mean)];
  }

  function filterBoard(tokens) {
    let cat;
    let priceToken;
    let limit = domain.FILTER_DEFAULT_LIMIT;
    if (tokens.length === 3) {
      cat = tokens[1];
      priceToken = tokens[2];
    } else if (tokens.length === 4) {
      cat = tokens[1];
      priceToken = tokens[2];
      limit = lexer.parseUint(tokens[3], 1, domain.FILTER_MAX_LIMIT);
      if (limit === null) {
        return ["ERR BAD_ARG limit"];
      }
    } else {
      return ["ERR SYNTAX args"];
    }
    if (cat !== "*" && !lexer.isValidId(cat)) {
      return ["ERR BAD_ARG cat"];
    }
    const maxPrice = lexer.parseUint(priceToken, 0, domain.MAX_PRICE);
    if (maxPrice === null) {
      return ["ERR BAD_ARG price"];
    }
    const found = search.queryBoard(board, cat, maxPrice, limit);
    return metrics.renderFilter(found.rows, found.total);
  }

  function rollback(tokens) {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX args"];
    }
    const steps = lexer.parseUint(tokens[1], 1, 100000);
    if (steps === null) {
      return ["ERR BAD_ARG steps"];
    }
    if (!journal.canReplay(steps)) {
      return ["ERR EMPTY depth=" + journal.depth()];
    }
    const result = journal.rollback(board, steps);
    return ["OK ROLLBACK applied=" + steps + " depth=" + result.depth];
  }

  return { register, post, buy, remove, rate, filterBoard, rollback };
}

module.exports = { createEngine };
