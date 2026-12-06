"use strict";

const { MAX_SCORE } = require("./parser");

const ALERT_SCORE = 500;
const ALERT_SPEND = 5000000;

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function addVendor(store, vendor) {
  store.put(vendor);
  return vendor.id;
}

function updateVendor(store, id, field, value) {
  const vendor = store.get(id);
  if (vendor === undefined) {
    return false;
  }
  vendor[field] = value;
  return true;
}

function deleteVendor(store, id) {
  return store.remove(id);
}

function reviewVendor(store, id, delta) {
  const vendor = store.get(id);
  if (vendor === undefined) {
    return null;
  }
  const updated = clamp(vendor.score + delta, 0, MAX_SCORE);
  vendor.score = updated;
  return updated;
}

function isAlert(vendor) {
  if (vendor.score < ALERT_SCORE) {
    return true;
  }
  if (vendor.spend > ALERT_SPEND) {
    return true;
  }
  return false;
}

module.exports = {
  ALERT_SCORE,
  ALERT_SPEND,
  clamp,
  addVendor,
  updateVendor,
  deleteVendor,
  reviewVendor,
  isAlert,
};
