"use strict";

const domain = require("./domain");

function createRegistry() {
  const offers = new Map();

  function has(offerId) {
    return offers.has(offerId);
  }

  function get(offerId) {
    const found = offers.get(offerId);
    return found === undefined ? null : found;
  }

  function add(offer) {
    offers.set(offer.offerId, offer);
  }

  function save(offer) {
    offers.set(offer.offerId, offer);
  }

  function remove(offerId) {
    offers.delete(offerId);
  }

  function offerIdOrder(left, right) {
    if (left.offerId < right.offerId) {
      return -1;
    }
    if (left.offerId > right.offerId) {
      return 1;
    }
    return 0;
  }

  function all() {
    return Array.from(offers.values()).sort(offerIdOrder);
  }

  function forProduct(productId) {
    return all().filter((offer) => offer.productId === productId);
  }

  function snapshot() {
    const copy = new Map();
    offers.forEach((offer, offerId) => copy.set(offerId, domain.cloneOffer(offer)));
    return copy;
  }

  function restore(saved) {
    offers.clear();
    saved.forEach((offer, offerId) => offers.set(offerId, domain.cloneOffer(offer)));
  }

  function counts(selected) {
    const products = new Set(selected.map((offer) => offer.productId));
    const retailers = new Set(selected.map((offer) => offer.retailer));
    return { products: products.size, retailers: retailers.size };
  }

  return {
    size: () => offers.size,
    has,
    get,
    add,
    save,
    remove,
    all,
    forProduct,
    snapshot,
    restore,
    counts,
  };
}

module.exports = { createRegistry };
