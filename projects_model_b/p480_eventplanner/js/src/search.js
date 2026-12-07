"use strict";

const domain = require("./domain");

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function feeOrder(left, right) {
  if (left.fee !== right.fee) {
    return left.fee - right.fee;
  }
  if (left.rating !== right.rating) {
    return right.rating - left.rating;
  }
  return compareText(left.vid, right.vid);
}

function ratingOrder(left, right) {
  if (left.rating !== right.rating) {
    return right.rating - left.rating;
  }
  if (left.fee !== right.fee) {
    return left.fee - right.fee;
  }
  return compareText(left.vid, right.vid);
}

function idOrder(left, right) {
  return compareText(left.vid, right.vid);
}

function candidates(registry, event, category) {
  const booked = registry.bookedVendorIds(event.eid);
  return registry.listVendors().filter((vendor) => vendor.category === category
    && !booked.has(vendor.vid)
    && vendor.fee <= event.budget);
}

function pickBest(registry, event, category) {
  const pool = candidates(registry, event, category);
  if (pool.length === 0) {
    return null;
  }
  return pool.sort((left, right) => {
    const leftScore = domain.scoreVendor(event, left);
    const rightScore = domain.scoreVendor(event, right);
    if (leftScore !== rightScore) {
      return rightScore - leftScore;
    }
    if (left.rating !== right.rating) {
      return right.rating - left.rating;
    }
    if (left.fee !== right.fee) {
      return left.fee - right.fee;
    }
    return compareText(left.vid, right.vid);
  })[0];
}

function filterVendors(registry, category, maxfee, minrating, mincap, mode) {
  const pool = registry.listVendors().filter((vendor) => vendor.category === category
    && (maxfee === null || vendor.fee <= maxfee)
    && (minrating === null || vendor.rating >= minrating)
    && (mincap === null || vendor.capacity >= mincap));
  if (mode === "rating") {
    return pool.sort(ratingOrder);
  }
  if (mode === "id") {
    return pool.sort(idOrder);
  }
  return pool.sort(feeOrder);
}

module.exports = { candidates, pickBest, filterVendors, compareText };
