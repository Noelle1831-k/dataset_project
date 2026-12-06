"use strict";

const { isAlert } = require("./mutations");

function findVendor(store, id) {
  if (!store.has(id)) {
    return null;
  }
  return store.get(id);
}

function listByTier(store, tier) {
  const rows = [];
  const ids = store.allIds();
  for (let index = 0; index < ids.length; index++) {
    const vendor = store.get(ids[index]);
    if (vendor.tier === tier) {
      rows.push(vendor);
    }
  }
  return rows;
}

function alertVendors(store) {
  const rows = [];
  const ids = store.allIds();
  for (let index = 0; index < ids.length; index++) {
    const vendor = store.get(ids[index]);
    if (isAlert(vendor)) {
      rows.push(vendor);
    }
  }
  return rows;
}

function alertCount(store) {
  let total = 0;
  const ids = store.allIds();
  for (let index = 0; index < ids.length; index++) {
    if (isAlert(store.get(ids[index]))) {
      total += 1;
    }
  }
  return total;
}

module.exports = { findVendor, listByTier, alertVendors, alertCount };
