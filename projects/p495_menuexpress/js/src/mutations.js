"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function addRestaurant(st, hist, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const rid = args[0];
  const name = args[1];
  const eta = parser.parseInteger(args[2]);
  if (!parser.validId(rid)) {
    return "ERR BAD_ID";
  }
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  if (eta === null || eta < 0 || eta > 86400000) {
    return "ERR BAD_NUM";
  }
  if (store.findRest(st, rid) !== null) {
    return "ERR DUP_RESTAURANT";
  }
  if (st.rest.length >= store.MAX_REST) {
    return "ERR CAPACITY";
  }
  history.push(st, hist);
  st.rest.push({ id: rid, name: name, eta: eta });
  return "OK RESTAURANT " + rid + " " + String(st.rest.length);
}

function addDish(st, hist, args) {
  if (args.length !== 7) {
    return "ERR ARGS";
  }
  const rid = args[0];
  const did = args[1];
  const name = args[2];
  const price = parser.parseInteger(args[3]);
  const prep = parser.parseInteger(args[4]);
  const cal = parser.parseInteger(args[5]);
  const tag = args[6];
  if (!parser.validId(rid) || !parser.validId(did)) {
    return "ERR BAD_ID";
  }
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  if (price === null || price < 1 || price > 1000000) {
    return "ERR BAD_NUM";
  }
  if (prep === null || prep < 0 || prep > 14400000) {
    return "ERR BAD_NUM";
  }
  if (cal === null || cal < 0 || cal > 5000) {
    return "ERR BAD_NUM";
  }
  if (!parser.validTag(tag)) {
    return "ERR BAD_TAG";
  }
  if (store.findRest(st, rid) === null) {
    return "ERR NO_RESTAURANT";
  }
  if (store.findDish(st, did) !== null) {
    return "ERR DUP_DISH";
  }
  if (st.dish.length >= store.MAX_DISH) {
    return "ERR CAPACITY";
  }
  history.push(st, hist);
  st.dish.push({ id: did, rid: rid, name: name, price: price,
    prep: prep, cal: cal, tag: tag });
  return "OK DISH " + did + " " + rid + " " + String(store.dishCountOf(st, rid));
}

function menuAdd(st, hist, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const mid = args[0];
  const rid = args[1];
  const did = args[2];
  const qty = parser.parseInteger(args[3]);
  if (!parser.validId(mid) || !parser.validId(rid) || !parser.validId(did)) {
    return "ERR BAD_ID";
  }
  if (qty === null || qty < 1 || qty > store.MAX_QTY) {
    return "ERR BAD_NUM";
  }
  if (store.findRest(st, rid) === null) {
    return "ERR NO_RESTAURANT";
  }
  const dish = store.findDish(st, did);
  if (dish === null) {
    return "ERR NO_DISH";
  }
  if (dish.rid !== rid) {
    return "ERR DISH_MISMATCH";
  }
  let menu = store.findMenu(st, mid);
  if (menu !== null && menu.rid !== rid) {
    return "ERR MENU_CONFLICT";
  }
  if (menu === null && st.menu.length >= store.MAX_MENU) {
    return "ERR CAPACITY";
  }
  const line = menu === null ? null : store.findLine(menu, did);
  if (line === null && menu !== null && menu.lines.length >= store.MAX_LINE) {
    return "ERR CAPACITY";
  }
  let wanted = line === null ? qty : line.qty + qty;
  if (wanted > store.MAX_QTY) {
    wanted = store.MAX_QTY;
  }
  history.push(st, hist);
  if (menu === null) {
    menu = { id: mid, rid: rid, lines: [], sched: null };
    st.menu.push(menu);
  }
  if (line === null) {
    menu.lines.push({ did: did, qty: wanted });
  } else {
    line.qty = wanted;
  }
  return "OK MENU " + mid + " " + did + " " + String(wanted)
    + " " + String(menu.lines.length);
}

function menuDrop(st, hist, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const mid = args[0];
  const did = args[1];
  if (!parser.validId(mid) || !parser.validId(did)) {
    return "ERR BAD_ID";
  }
  const menu = store.findMenu(st, mid);
  if (menu === null) {
    return "ERR NO_MENU";
  }
  const line = store.findLine(menu, did);
  if (line === null) {
    return "ERR NO_LINE";
  }
  history.push(st, hist);
  const idx = menu.lines.indexOf(line);
  menu.lines.splice(idx, 1);
  return "OK DROP " + mid + " " + did + " " + String(menu.lines.length);
}

function schedule(st, hist, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const mid = args[0];
  const mode = args[1];
  const slot = parser.parseInteger(args[2]);
  if (!parser.validId(mid)) {
    return "ERR BAD_ID";
  }
  if (!parser.validMode(mode)) {
    return "ERR BAD_MODE";
  }
  if (slot === null || slot < 0 || slot > 604800000) {
    return "ERR BAD_NUM";
  }
  const menu = store.findMenu(st, mid);
  if (menu === null) {
    return "ERR NO_MENU";
  }
  if (menu.lines.length === 0) {
    return "ERR EMPTY_MENU";
  }
  const rest = store.findRest(st, menu.rid);
  const subtotal = store.menuSubtotal(st, menu);
  let fee = 0;
  if (mode === "delivery") {
    fee = 300 + Math.floor((subtotal * 5) / 100);
    if (fee > 900) {
      fee = 900;
    }
  }
  let tax = Math.floor((subtotal * 875) / 10000);
  const total = subtotal + fee + tax;
  let peak = 0;
  for (let i = 0; i < menu.lines.length; i += 1) {
    const dish = store.findDish(st, menu.lines[i].did);
    if (dish !== null && dish.prep > peak) {
      peak = dish.prep;
    }
  }
  let prep = rest.eta + peak;
  if (mode === "delivery") {
    prep += 600;
  }
  const ready = slot + prep;
  history.push(st, hist);
  menu.sched = { mode: mode, slot: slot, fee: fee, tax: tax,
    total: total, prep: prep, ready: ready };
  return "OK SCHEDULE " + [mid, mode, slot, fee, tax, total, prep, ready].join(" ");
}

module.exports = { addRestaurant, addDish, menuAdd, menuDrop, schedule };
