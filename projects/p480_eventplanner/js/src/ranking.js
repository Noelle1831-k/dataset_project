"use strict";

const parser = require("./parser");

function vendor_score(vendor, event) {
  const fit = Math.min(10000,
    Math.floor(vendor.capacity * 10000 / (event.guests * 2)));
  const price_bp = 10000 - Math.min(10000,
    Math.floor(vendor.price * 10000 / event.budget));
  return Math.floor((vendor.rating * 5 + fit * 3 + price_bp * 2) / 10);
}

function eligible(vendor, event) {
  return vendor.capacity >= event.guests && vendor.price <= event.budget;
}

function better(candidate, current, event) {
  const left = vendor_score(candidate, event);
  const right = vendor_score(current, event);
  if (left !== right) {
    return left > right;
  }
  if (candidate.price !== current.price) {
    return candidate.price < current.price;
  }
  return candidate.vid < current.vid;
}

function best_unused(store, event, category, used, remaining) {
  let best = null;
  const keys = Object.keys(store.vendors);
  for (let i = 0; i < keys.length; i += 1) {
    const vendor = store.vendors[keys[i]];
    if (vendor.category !== category || used[vendor.vid] === true) {
      continue;
    }
    if (!eligible(vendor, event) || vendor.price > remaining) {
      continue;
    }
    if (best === null || better(vendor, best, event)) {
      best = vendor;
    }
  }
  return best;
}

function plan_event(store, event) {
  const used = {};
  let remaining = event.budget;
  const assigned = [];
  const missed = [];
  for (let i = 0; i < event.reqs.length; i += 1) {
    const category = event.reqs[i];
    const vendor = best_unused(store, event, category, used, remaining);
    if (vendor === null) {
      missed.push(category);
      continue;
    }
    used[vendor.vid] = true;
    remaining -= vendor.price;
    assigned.push({ category: category, vendor: vendor });
  }
  return { assigned: assigned, missed: missed, remaining: remaining };
}

function cmd_plan(store, toks) {
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const eid = parser.parse_int(toks[1], 1, 9999);
  if (eid === null) {
    return ["ERR ARG"];
  }
  const event = store.event(eid);
  if (event === undefined) {
    return ["ERR NOT_FOUND"];
  }
  const plan = plan_event(store, event);
  const spent = event.budget - plan.remaining;
  const lines = ["PLAN " + eid];
  for (let i = 0; i < plan.assigned.length; i += 1) {
    const entry = plan.assigned[i];
    lines.push("ASSIGN " + entry.category + " " + entry.vendor.vid + " "
               + entry.vendor.name + " " + entry.vendor.price);
  }
  for (let i = 0; i < plan.missed.length; i += 1) {
    lines.push("MISS " + plan.missed[i]);
  }
  lines.push("TOTAL " + spent + " " + plan.remaining);
  return lines;
}

function cmd_recommend(store, toks) {
  if (toks.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const eid = parser.parse_int(toks[1], 1, 9999);
  const category = parser.parse_category(toks[2]);
  const limit = parser.parse_int(toks[3], 1, 20);
  if (eid === null || category === null || limit === null) {
    return ["ERR ARG"];
  }
  const event = store.event(eid);
  if (event === undefined) {
    return ["ERR NOT_FOUND"];
  }
  const picked = [];
  const keys = Object.keys(store.vendors);
  for (let i = 0; i < keys.length; i += 1) {
    const vendor = store.vendors[keys[i]];
    if (vendor.category === category && eligible(vendor, event)) {
      picked.push(vendor);
    }
  }
  picked.sort(function (a, b) {
    const sa = vendor_score(a, event);
    const sb = vendor_score(b, event);
    if (sa !== sb) {
      return sb - sa;
    }
    if (a.price !== b.price) {
      return a.price - b.price;
    }
    return a.vid - b.vid;
  });
  const shown = Math.min(limit, picked.length);
  const lines = [];
  for (let i = 0; i < shown; i += 1) {
    const vendor = picked[i];
    lines.push("REC " + (i + 1) + " " + vendor.vid + " " + vendor.name + " "
               + vendor_score(vendor, event));
  }
  lines.push("END " + shown);
  return lines;
}

module.exports = { vendor_score, eligible, plan_event, cmd_plan, cmd_recommend };
