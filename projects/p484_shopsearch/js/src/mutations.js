"use strict";
// Catalog write operations. Every accepted mutation is journaled for UNDO.

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function fail(code) {
  return { ok: false, code: code, payload: null };
}

function addProduct(state, tokens) {
  if (!parser.requireArity(tokens, 7)) {
    return fail("ERR ARGS");
  }
  const pid = tokens[1];
  const name = tokens[2];
  const category = tokens[3];
  const price = parser.parseBounded(tokens[4], 0, parser.MAX_PRICE);
  if (price.error !== null) {
    return fail(price.error);
  }
  const rating = parser.parseBounded(tokens[5], 0, parser.MAX_RATING);
  if (rating.error !== null) {
    return fail(rating.error);
  }
  const stock = parser.parseBounded(tokens[6], 0, parser.MAX_STOCK);
  if (stock.error !== null) {
    return fail(stock.error);
  }
  if (store.hasProduct(state, pid)) {
    return fail("ERR DUP");
  }
  const product = store.makeProduct(pid, name, category, price.value, rating.value, stock.value);
  history.record(state, "ADD", pid, null);
  store.putProduct(state, pid, product);
  return { ok: true, code: null, payload: { id: pid } };
}

function applyReview(state, tokens) {
  if (!parser.requireArity(tokens, 3)) {
    return fail("ERR ARGS");
  }
  const pid = tokens[1];
  const product = store.getProduct(state, pid);
  if (product === null) {
    return fail("ERR NOTFOUND");
  }
  const stars = parser.parseStars(tokens[2]);
  if (stars.error !== null) {
    return fail(stars.error);
  }
  history.record(state, "REVIEW", pid, store.cloneProduct(product));
  product.reviews += 1;
  product.reviewSum += stars.value;
  return {
    ok: true,
    code: null,
    payload: { id: pid, reviews: product.reviews, avg: store.reviewAvgBp(product) },
  };
}

function applyOffer(state, tokens) {
  if (!parser.requireArity(tokens, 4)) {
    return fail("ERR ARGS");
  }
  const pid = tokens[1];
  const retailer = tokens[2];
  const product = store.getProduct(state, pid);
  if (product === null) {
    return fail("ERR NOTFOUND");
  }
  const price = parser.parseBounded(tokens[3], 0, parser.MAX_PRICE);
  if (price.error !== null) {
    return fail(price.error);
  }
  history.record(state, "OFFER", pid, store.cloneProduct(product));
  product.offers[retailer] = price.value;
  const best = store.bestPrice(product);
  return {
    ok: true,
    code: null,
    payload: {
      id: pid,
      retailer: retailer,
      best: best,
      spread: store.worstPrice(product) - best,
    },
  };
}

function applyUpdate(state, tokens) {
  if (!parser.requireArity(tokens, 4)) {
    return fail("ERR ARGS");
  }
  const pid = tokens[1];
  const field = tokens[2];
  const text = tokens[3];
  const product = store.getProduct(state, pid);
  if (product === null) {
    return fail("ERR NOTFOUND");
  }
  let value = null;
  let error = null;
  if (field === "price") {
    const parsed = parser.parseBounded(text, 0, parser.MAX_PRICE);
    value = parsed.value;
    error = parsed.error;
  } else if (field === "rating") {
    const parsed = parser.parseBounded(text, 0, parser.MAX_RATING);
    value = parsed.value;
    error = parsed.error;
  } else if (field === "stock") {
    const parsed = parser.parseBounded(text, 0, parser.MAX_STOCK);
    value = parsed.value;
    error = parsed.error;
  } else if (field === "name" || field === "category") {
    value = text;
  } else {
    return fail("ERR FIELD");
  }
  if (error !== null) {
    return fail(error);
  }
  history.record(state, "UPDATE", pid, store.cloneProduct(product));
  product[field] = value;
  return { ok: true, code: null, payload: { id: pid, field: field, value: value } };
}

function applyDelete(state, tokens) {
  if (!parser.requireArity(tokens, 2)) {
    return fail("ERR ARGS");
  }
  const pid = tokens[1];
  const product = store.getProduct(state, pid);
  if (product === null) {
    return fail("ERR NOTFOUND");
  }
  history.record(state, "DEL", pid, store.cloneProduct(product));
  store.dropProduct(state, pid);
  return { ok: true, code: null, payload: { id: pid } };
}

module.exports = { addProduct, applyReview, applyOffer, applyUpdate, applyDelete };
