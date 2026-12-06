"use strict";
// ShopSearch CLI entry point: stdin line router and deterministic formatter.

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function runFilter(state, tokens, lines) {
  if (!parser.requireArity(tokens, 5)) {
    lines.push("ERR ARGS");
    return;
  }
  const minPrice = parser.parseBounded(tokens[2], 0, parser.MAX_PRICE);
  if (minPrice.error !== null) {
    lines.push(minPrice.error);
    return;
  }
  const maxPrice = parser.parseBounded(tokens[3], 0, parser.MAX_PRICE);
  if (maxPrice.error !== null) {
    lines.push(maxPrice.error);
    return;
  }
  const minRating = parser.parseBounded(tokens[4], 0, parser.MAX_RATING);
  if (minRating.error !== null) {
    lines.push(minRating.error);
    return;
  }
  if (maxPrice.value < minPrice.value) {
    lines.push("ERR RANGE");
    return;
  }
  const pool = ranking.filterOrder(
    query.filterRange(state, tokens[1], minPrice.value, maxPrice.value, minRating.value));
  lines.push("RESULT " + pool.length);
  for (let i = 0; i < pool.length; i += 1) {
    const product = pool[i];
    lines.push(product.id + " " + store.bestPrice(product) + " " +
      store.effectiveRating(product) + " " + product.category);
  }
}

function runTop(state, tokens, lines) {
  if (!parser.requireArity(tokens, 3)) {
    lines.push("ERR ARGS");
    return;
  }
  const limit = parser.parseBounded(tokens[1], 1, 100);
  if (limit.error !== null) {
    lines.push(limit.error);
    return;
  }
  const pool = ranking.topProducts(state, limit.value, tokens[2]);
  lines.push("RESULT " + pool.length);
  for (let i = 0; i < pool.length; i += 1) {
    lines.push((i + 1) + " " + pool[i].id + " " + ranking.compositeScore(pool[i]));
  }
}

function runOffers(state, tokens, lines) {
  if (!parser.requireArity(tokens, 2)) {
    lines.push("ERR ARGS");
    return;
  }
  const product = store.getProduct(state, tokens[1]);
  if (product === null) {
    lines.push("ERR NOTFOUND");
    return;
  }
  const rows = query.offerRows(product);
  lines.push("RESULT " + rows.length);
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(rows[i][0] + " " + rows[i][1]);
  }
}

function runCommand(state, tokens, lines) {
  const command = tokens[0];
  if (command === "ADD") {
    const result = mutations.addProduct(state, tokens);
    lines.push(result.ok ? "OK ADD " + result.payload.id : result.code);
  } else if (command === "REVIEW") {
    const result = mutations.applyReview(state, tokens);
    if (result.ok) {
      lines.push("OK REVIEW " + result.payload.id + " " + result.payload.reviews +
        " " + result.payload.avg);
    } else {
      lines.push(result.code);
    }
  } else if (command === "OFFER") {
    const result = mutations.applyOffer(state, tokens);
    if (result.ok) {
      lines.push("OK OFFER " + result.payload.id + " " + result.payload.retailer + " " +
        result.payload.best + " " + result.payload.spread);
    } else {
      lines.push(result.code);
    }
  } else if (command === "UPDATE") {
    const result = mutations.applyUpdate(state, tokens);
    if (result.ok) {
      lines.push("OK UPDATE " + result.payload.id + " " + result.payload.field +
        " " + result.payload.value);
    } else {
      lines.push(result.code);
    }
  } else if (command === "DEL") {
    const result = mutations.applyDelete(state, tokens);
    lines.push(result.ok ? "OK DEL " + result.payload.id : result.code);
  } else if (command === "UNDO") {
    const entry = history.undo(state);
    lines.push(entry === null ? "ERR EMPTY" : "OK UNDO " + entry.action + " " + entry.id);
  } else if (command === "SEARCH") {
    if (!parser.requireArity(tokens, 2)) {
      lines.push("ERR ARGS");
      return;
    }
    const pool = ranking.searchOrder(query.search(state, tokens[1]));
    lines.push("RESULT " + pool.length);
    for (let i = 0; i < pool.length; i += 1) {
      const product = pool[i];
      lines.push(product.id + " " + product.name + " " + product.category + " " +
        store.bestPrice(product) + " " + store.effectiveRating(product));
    }
  } else if (command === "FILTER") {
    runFilter(state, tokens, lines);
  } else if (command === "TOP") {
    runTop(state, tokens, lines);
  } else if (command === "STATS") {
    if (!parser.requireArity(tokens, 2)) {
      lines.push("ERR ARGS");
      return;
    }
    lines.push(analytics.statsLine(state, tokens[1]));
  } else if (command === "OFFERS") {
    runOffers(state, tokens, lines);
  } else {
    lines.push("ERR CMD");
  }
}

function main() {
  const state = store.createStore();
  const lines = [];
  const input = fs.readFileSync(0, "utf8");
  const rawLines = input.split("\n");
  for (let i = 0; i < rawLines.length; i += 1) {
    const tokens = parser.splitTokens(rawLines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    runCommand(state, tokens, lines);
  }
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
}

main();
