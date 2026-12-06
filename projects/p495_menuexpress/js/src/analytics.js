"use strict";

const ranking = require("./ranking");
const store = require("./store");

function totals(st) {
  const nrest = st.rest.length;
  const ndish = st.dish.length;
  const nmenu = st.menu.length;
  let nlines = 0;
  let items = 0;
  let subtotal = 0;
  for (let i = 0; i < st.menu.length; i += 1) {
    const menu = st.menu[i];
    nlines += menu.lines.length;
    items += store.menuItems(menu);
    subtotal += store.menuSubtotal(st, menu);
  }
  return [nrest, ndish, nmenu, nlines, items, subtotal];
}

function tagStats(st) {
  const counts = {};
  const sums = {};
  for (let i = 0; i < st.dish.length; i += 1) {
    const dish = st.dish[i];
    if (counts[dish.tag] === undefined) {
      counts[dish.tag] = 0;
      sums[dish.tag] = 0;
    }
    counts[dish.tag] += 1;
    sums[dish.tag] += dish.price;
  }
  const tags = Object.keys(counts);
  if (tags.length === 0) {
    return null;
  }
  let best = tags[0];
  for (let i = 1; i < tags.length; i += 1) {
    const tag = tags[i];
    if (counts[tag] > counts[best]) {
      best = tag;
    } else if (counts[tag] === counts[best] && tag < best) {
      best = tag;
    }
  }
  const count = counts[best];
  return [best, count, Math.floor(sums[best] / count)];
}

function statsCommand(st, hist, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  const row = totals(st);
  const out = ["STATS " + row.join(" ")];
  const top = ranking.topRestaurant(st);
  if (top === null) {
    out.push("TOP - 0");
  } else {
    out.push("TOP " + top.rid + " " + String(top.n));
  }
  const tag = tagStats(st);
  if (tag === null) {
    out.push("TAG - 0 0");
  } else {
    out.push("TAG " + tag[0] + " " + String(tag[1]) + " " + String(tag[2]));
  }
  return out.join("\n");
}

module.exports = { totals, tagStats, statsCommand };
