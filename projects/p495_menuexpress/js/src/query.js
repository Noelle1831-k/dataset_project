"use strict";

const parser = require("./parser");
const store = require("./store");

function lineRows(st, menu) {
  const rows = [];
  for (let i = 0; i < menu.lines.length; i += 1) {
    const line = menu.lines[i];
    const dish = store.findDish(st, line.did);
    if (dish === null) {
      continue;
    }
    rows.push({ did: line.did, name: dish.name, qty: line.qty,
      price: dish.price, total: dish.price * line.qty });
  }
  return rows;
}

function sortRows(rows) {
  rows.sort(function (left, right) {
    if (left.price !== right.price) {
      return right.price - left.price;
    }
    if (left.did < right.did) {
      return -1;
    }
    return left.did > right.did ? 1 : 0;
  });
  return rows;
}

function renderMenu(st, menu) {
  const rows = sortRows(lineRows(st, menu));
  const out = [];
  let items = 0;
  let subtotal = 0;
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    out.push("ITEM " + row.did + " " + row.name + " " + String(row.qty)
      + " " + String(row.price) + " " + String(row.total));
    items += row.qty;
    subtotal += row.total;
  }
  out.push("TOTAL " + menu.id + " " + menu.rid + " " + String(rows.length)
    + " " + String(items) + " " + String(subtotal));
  return out.join("\n");
}

function dishesOfRest(st, rid) {
  const picked = [];
  for (let i = 0; i < st.dish.length; i += 1) {
    if (st.dish[i].rid === rid) {
      picked.push(st.dish[i]);
    }
  }
  return picked;
}

function dishesWithTag(st, rid, tag) {
  const picked = [];
  for (let i = 0; i < st.dish.length; i += 1) {
    const dish = st.dish[i];
    if (dish.rid === rid && dish.tag === tag) {
      picked.push(dish);
    }
  }
  return picked;
}

function menuShowCommand(st, hist, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const mid = args[0];
  if (!parser.validId(mid)) {
    return "ERR BAD_ID";
  }
  const menu = store.findMenu(st, mid);
  if (menu === null) {
    return "ERR NO_MENU";
  }
  return renderMenu(st, menu);
}

module.exports = { lineRows, sortRows, renderMenu, dishesOfRest, dishesWithTag, menuShowCommand };
