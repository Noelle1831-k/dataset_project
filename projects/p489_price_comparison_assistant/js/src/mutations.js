"use strict";

// State transitions for offers plus validation of numeric fields.

const { Offer } = require("./store");
const { isIdent } = require("./parser");

const FIELD_MAP = {
  base: "base",
  ship: "ship",
  coupon: "coupon",
  stock: "stock",
  rating: "rating"
};

const BASE_LOW = 1;
const BASE_HIGH = 99999999;
const SHIP_LOW = 0;
const SHIP_HIGH = 9999999;
const COUPON_LOW = 0;
const COUPON_HIGH = 9000;
const STOCK_LOW = 0;
const STOCK_HIGH = 100000;
const RATING_LOW = 0;
const RATING_HIGH = 500;

function snapshot(offer) {
  return {
    oid: offer.oid,
    product: offer.product,
    retailer: offer.retailer,
    base: offer.base,
    ship: offer.ship,
    coupon: offer.coupon,
    stock: offer.stock,
    rating: offer.rating
  };
}

function restore(snap) {
  return new Offer(snap.oid, snap.product, snap.retailer, snap.base,
    snap.ship, snap.coupon, snap.stock, snap.rating);
}

function fieldLimits(field) {
  if (field === "base") {
    return [BASE_LOW, BASE_HIGH];
  }
  if (field === "ship") {
    return [SHIP_LOW, SHIP_HIGH];
  }
  if (field === "coupon") {
    return [COUPON_LOW, COUPON_HIGH];
  }
  if (field === "stock") {
    return [STOCK_LOW, STOCK_HIGH];
  }
  if (field === "rating") {
    return [RATING_LOW, RATING_HIGH];
  }
  return null;
}

function toInt(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  if (!/^[-+]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function createOffer(store, args) {
  if (args.length !== 8) {
    return { rec: null, err: "BAD_ARG" };
  }
  const oid = args[0];
  const product = args[1];
  const retailer = args[2];
  if (!isIdent(oid) || !isIdent(product) || !isIdent(retailer)) {
    return { rec: null, err: "BAD_ARG" };
  }
  const base = toInt(args[3]);
  const ship = toInt(args[4]);
  const coupon = toInt(args[5]);
  const stock = toInt(args[6]);
  const rating = toInt(args[7]);
  if (base === null || ship === null || coupon === null || stock === null || rating === null) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (base < BASE_LOW || base > BASE_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (ship < SHIP_LOW || ship > SHIP_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (coupon < COUPON_LOW || coupon > COUPON_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (stock < STOCK_LOW || stock > STOCK_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (rating < RATING_LOW || rating > RATING_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  const offer = new Offer(oid, product, retailer, base, ship, coupon, stock, rating);
  if (store.get(oid) !== null) {
    return { rec: null, err: "DUP_ID" };
  }
  if (store.full()) {
    return { rec: null, err: "TOO_MANY" };
  }
  store.put(offer);
  return { rec: { kind: "add", id: oid, before: null, after: snapshot(offer) }, err: null };
}

function setField(store, args) {
  if (args.length !== 3) {
    return { rec: null, err: "BAD_ARG" };
  }
  const oid = args[0];
  const offer = store.get(oid);
  if (offer === null) {
    return { rec: null, err: "NO_ID" };
  }
  const field = args[1];
  if (!Object.prototype.hasOwnProperty.call(FIELD_MAP, field)) {
    return { rec: null, err: "BAD_FIELD" };
  }
  const limits = fieldLimits(field);
  const value = toInt(args[2]);
  if (value === null) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (value < limits[0] || value > limits[1]) {
    return { rec: null, err: "BAD_ARG" };
  }
  const before = snapshot(offer);
  if (field === "base") {
    offer.base = value;
  } else if (field === "ship") {
    offer.ship = value;
  } else if (field === "coupon") {
    offer.coupon = value;
  } else if (field === "stock") {
    offer.stock = value;
  } else {
    offer.rating = value;
  }
  return { rec: { kind: "update", id: oid, before: before, after: snapshot(offer) }, err: null };
}

function replaceFields(store, args) {
  if (args.length !== 6) {
    return { rec: null, err: "BAD_ARG" };
  }
  const oid = args[0];
  const offer = store.get(oid);
  if (offer === null) {
    return { rec: null, err: "NO_ID" };
  }
  const base = toInt(args[1]);
  const ship = toInt(args[2]);
  const coupon = toInt(args[3]);
  const stock = toInt(args[4]);
  const rating = toInt(args[5]);
  if (base === null || ship === null || coupon === null || stock === null || rating === null) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (base < BASE_LOW || base > BASE_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (ship < SHIP_LOW || ship > SHIP_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (coupon < COUPON_LOW || coupon > COUPON_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (stock < STOCK_LOW || stock > STOCK_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  if (rating < RATING_LOW || rating > RATING_HIGH) {
    return { rec: null, err: "BAD_ARG" };
  }
  const before = snapshot(offer);
  offer.base = base;
  offer.ship = ship;
  offer.coupon = coupon;
  offer.stock = stock;
  offer.rating = rating;
  return { rec: { kind: "update", id: oid, before: before, after: snapshot(offer) }, err: null };
}

function deleteOffer(store, args) {
  if (args.length !== 1) {
    return { rec: null, err: "BAD_ARG" };
  }
  const oid = args[0];
  const offer = store.get(oid);
  if (offer === null) {
    return { rec: null, err: "NO_ID" };
  }
  const before = snapshot(offer);
  store.remove(oid);
  return { rec: { kind: "delete", id: oid, before: before, after: null }, err: null };
}

module.exports = {
  FIELD_MAP,
  snapshot,
  restore,
  fieldLimits,
  createOffer,
  setField,
  replaceFields,
  deleteOffer
};
