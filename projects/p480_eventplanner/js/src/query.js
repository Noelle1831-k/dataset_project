"use strict";

const parser = require("./parser");

function cmd_query(store, toks) {
  if (toks.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const category = parser.parse_category(toks[1]);
  const min_rating = parser.parse_int(toks[2], 0, 10000);
  if (category === null || min_rating === null) {
    return ["ERR ARG"];
  }
  const picked = [];
  const keys = Object.keys(store.vendors);
  for (let i = 0; i < keys.length; i += 1) {
    const vendor = store.vendors[keys[i]];
    if (vendor.category !== category) {
      continue;
    }
    if (vendor.rating < min_rating) {
      continue;
    }
    picked.push(vendor);
  }
  picked.sort(function (a, b) {
    if (a.rating !== b.rating) {
      return b.rating - a.rating;
    }
    if (a.price !== b.price) {
      return a.price - b.price;
    }
    return a.vid - b.vid;
  });
  const lines = [];
  for (let i = 0; i < picked.length; i += 1) {
    lines.push("Q " + picked[i].vid + " " + picked[i].name + " "
               + picked[i].price + " " + picked[i].capacity + " "
               + picked[i].rating);
  }
  lines.push("END " + picked.length);
  return lines;
}

function count_category(store, category) {
  let total = 0;
  const keys = Object.keys(store.vendors);
  for (let i = 0; i < keys.length; i += 1) {
    if (store.vendors[keys[i]].category === category) {
      total += 1;
    }
  }
  return total;
}

module.exports = { cmd_query, count_category };
