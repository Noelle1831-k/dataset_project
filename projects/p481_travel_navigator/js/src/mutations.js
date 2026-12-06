"use strict";

const { makePlace } = require("./store");
const history = require("./history");

function addPlace(store, pid, name, category) {
  if (store.hasPlace(pid)) {
    return "ERR DUP_ID";
  }
  if (store.extraPlace()) {
    return "ERR CAPACITY";
  }
  store.addPlace(makePlace(pid, name, category));
  history.record(store, ["addplace", pid]);
  return "OK ADDPLACE " + String(pid);
}

function addRoute(store, src, dst, minutes, mode) {
  if (!store.hasPlace(src) || !store.hasPlace(dst)) {
    return "ERR NO_PLACE";
  }
  if (store.extraRoute()) {
    return "ERR CAPACITY";
  }
  const route = store.addRoute(src, dst, minutes, mode);
  history.record(store, ["addroute", route.rid]);
  return "OK ADDROUTE " + String(src) + " " + String(dst) + " " + String(minutes);
}

function delPlace(store, pid) {
  const place = store.getPlace(pid);
  if (place === undefined) {
    return "ERR NO_PLACE";
  }
  const removed = store.incidentRoutes(pid);
  for (const route of removed) {
    store.routes.delete(route.rid);
  }
  store.removePlace(pid);
  const copies = removed.map((route) => ({
    rid: route.rid,
    src: route.src,
    dst: route.dst,
    minutes: route.minutes,
    mode: route.mode,
  }));
  history.record(store, ["delplace", {
    pid: place.pid,
    name: place.name,
    category: place.category,
    landmark: place.landmark,
    contact: place.contact,
  }, copies]);
  return "OK DELPLACE " + String(pid) + " " + String(removed.length);
}

function mark(store, pid, flag) {
  const place = store.getPlace(pid);
  if (place === undefined) {
    return "ERR NO_PLACE";
  }
  const old = place.landmark;
  place.landmark = flag;
  history.record(store, ["mark", pid, old]);
  return "OK MARK " + String(pid) + " " + String(flag);
}

function contact(store, pid, phone) {
  const place = store.getPlace(pid);
  if (place === undefined) {
    return "ERR NO_PLACE";
  }
  const old = place.contact;
  place.contact = phone;
  history.record(store, ["contact", pid, old]);
  return "OK CONTACT " + String(pid) + " " + String(phone);
}

module.exports = { addPlace, addRoute, delPlace, mark, contact };
