"use strict";

const { MAX_PRICE, isWord, parseInteger } = require("./parser");
const { effectivePrice, productProfit } = require("./store");
const { topProducts } = require("./ranking");
const { formatStats } = require("./analytics");

function compareWords(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function formatRow(product) {
  return "P id=" + product.id + " name=" + product.name +
    " category=" + product.category + " stock=" + product.stock +
    " price=" + product.price + " eff=" + effectivePrice(product) +
    " promo=" + product.promo + " sold=" + product.sold +
    " revenue=" + product.revenue + " profit=" + productProfit(product);
}

function selectRows(store, category, maxPrice) {
  const rows = [];
  for (const product of store.products) {
    if (category !== "*" && product.category !== category) {
      continue;
    }
    if (maxPrice >= 0 && product.price > maxPrice) {
      continue;
    }
    rows.push(product);
  }
  rows.sort((a, b) => compareWords(a.id, b.id));
  return rows;
}

function searchRows(store, term) {
  const rows = [];
  for (const product of store.products) {
    if (product.id.includes(term) || product.name.includes(term)) {
      rows.push(product);
    }
  }
  rows.sort((a, b) => compareWords(a.id, b.id));
  return rows;
}

function finishRows(rows) {
  const lines = rows.map((product) => formatRow(product));
  lines.push("DONE count=" + lines.length);
  return lines;
}

function runQuery(store, args) {
  if (args.length === 0) {
    return { lines: [], err: "ERR ARG_COUNT" };
  }
  const mode = args[0];
  if (mode === "ALL") {
    if (args.length !== 1) {
      return { lines: [], err: "ERR ARG_COUNT" };
    }
    return { lines: finishRows(selectRows(store, "*", -1)), err: "" };
  }
  if (mode === "FILTER") {
    if (args.length !== 3) {
      return { lines: [], err: "ERR ARG_COUNT" };
    }
    const category = args[1];
    if (category !== "*" && !isWord(category)) {
      return { lines: [], err: "ERR_WORD" };
    }
    const parsed = parseInteger(args[2], -1, MAX_PRICE);
    if (parsed.err) {
      return { lines: [], err: parsed.err };
    }
    return {
      lines: finishRows(selectRows(store, category, parsed.value)),
      err: "",
    };
  }
  if (mode === "TOP") {
    if (args.length < 2 || args.length > 3) {
      return { lines: [], err: "ERR ARG_COUNT" };
    }
    const parsed = parseInteger(args[1], 1, 100);
    if (parsed.err) {
      return { lines: [], err: parsed.err };
    }
    let category = "*";
    if (args.length === 3) {
      category = args[2];
      if (category !== "*" && !isWord(category)) {
        return { lines: [], err: "ERR_WORD" };
      }
    }
    const ranked = topProducts(store, parsed.value, category);
    const lines = [];
    for (let rank = 0; rank < ranked.length; rank += 1) {
      const product = ranked[rank][0];
      lines.push("R rank=" + (rank + 1) + " id=" + product.id +
        " profit=" + productProfit(product) + " sold=" + product.sold);
    }
    lines.push("DONE count=" + lines.length);
    return { lines, err: "" };
  }
  if (mode === "FIND") {
    if (args.length !== 2) {
      return { lines: [], err: "ERR ARG_COUNT" };
    }
    const term = args[1];
    if (term.length === 0 || term.length > 32) {
      return { lines: [], err: "ERR_WORD" };
    }
    return { lines: finishRows(searchRows(store, term)), err: "" };
  }
  if (mode === "STATS") {
    if (args.length !== 1) {
      return { lines: [], err: "ERR ARG_COUNT" };
    }
    return { lines: [formatStats(store)], err: "" };
  }
  return { lines: [], err: "ERR MODE" };
}

module.exports = { runQuery, selectRows, searchRows, formatRow };
