"use strict";

const parser = require("./parser");
const store_mod = require("./store");

function cmd_event(store, hist, toks) {
  if (toks.length !== 7) {
    return ["ERR SYNTAX"];
  }
  const eid = parser.parse_int(toks[1], 1, 9999);
  const etype = parser.parse_event_type(toks[2]);
  const guests = parser.parse_int(toks[3], 1, 100000);
  const budget = parser.parse_int(toks[4], 1, 100000000);
  const date = parser.parse_int(toks[5], 20000101, 20991231);
  const req = parser.parse_requirements(toks[6]);
  if (eid === null || etype === null || guests === null || budget === null
      || date === null || !req.ok) {
    return ["ERR ARG"];
  }
  if (store.event(eid) !== undefined) {
    return ["ERR DUP_ID"];
  }
  if (Object.keys(store.events).length >= store_mod.MAX_EVENTS) {
    return ["ERR LIMIT"];
  }
  hist.push(store);
  const event = store_mod.make_event(eid, etype, guests, budget, date, req.reqs);
  store.add_event(event);
  return ["OK EVENT " + eid];
}

function cmd_vendor(store, hist, toks) {
  if (toks.length !== 8) {
    return ["ERR SYNTAX"];
  }
  const vid = parser.parse_int(toks[1], 1, 9999);
  const category = parser.parse_category(toks[2]);
  const name = parser.parse_name(toks[3]);
  const price = parser.parse_int(toks[4], 1, 100000000);
  const capacity = parser.parse_int(toks[5], 1, 100000);
  const rating = parser.parse_int(toks[6], 0, 10000);
  const tags = parser.parse_tags(toks[7]);
  if (vid === null || category === null || name === null || price === null
      || capacity === null || rating === null || tags === null) {
    return ["ERR ARG"];
  }
  if (store.vendor(vid) !== undefined) {
    return ["ERR DUP_ID"];
  }
  if (Object.keys(store.vendors).length >= store_mod.MAX_VENDORS) {
    return ["ERR LIMIT"];
  }
  hist.push(store);
  const vendor = store_mod.make_vendor(vid, category, name, price,
                                       capacity, rating, tags);
  store.add_vendor(vendor);
  return ["OK VENDOR " + vid + " " + category];
}

function cmd_update(store, hist, toks) {
  if (toks.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const vid = parser.parse_int(toks[1], 1, 9999);
  const price = parser.parse_int(toks[2], 1, 100000000);
  const capacity = parser.parse_int(toks[3], 1, 100000);
  const rating = parser.parse_int(toks[4], 0, 10000);
  if (vid === null || price === null || capacity === null || rating === null) {
    return ["ERR ARG"];
  }
  const vendor = store.vendor(vid);
  if (vendor === undefined) {
    return ["ERR NOT_FOUND"];
  }
  hist.push(store);
  vendor.price = price;
  vendor.capacity = capacity;
  vendor.rating = rating;
  return ["OK UPDATE " + vid];
}

function cmd_remove(store, hist, toks) {
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const vid = parser.parse_int(toks[1], 1, 9999);
  if (vid === null) {
    return ["ERR ARG"];
  }
  if (store.vendor(vid) === undefined) {
    return ["ERR NOT_FOUND"];
  }
  hist.push(store);
  delete store.vendors[vid];
  return ["OK REMOVE " + vid];
}

module.exports = { cmd_event, cmd_vendor, cmd_update, cmd_remove };
