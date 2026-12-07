"use strict";

function apply(store, history, command, args) {
  if (command === "DEF") {
    const ident = args[0];
    if (store.assets.has(ident)) {
      return "ERR DUP";
    }
    history.remember(store);
    const base = store.addAsset(args[0], args[1], args[2], args[3], args[4]);
    return "OK DEF " + ident + " " + base;
  }
  if (command === "ADD") {
    const decoId = args[0];
    const assetId = args[1];
    if (store.decos.has(decoId)) {
      return "ERR DUP";
    }
    if (!store.assets.has(assetId)) {
      return "ERR MISSING";
    }
    history.remember(store);
    const value = store.addDeco(decoId, assetId, args[2], args[3], args[4]);
    return "OK ADD " + decoId + " " + value;
  }
  if (command === "MOVE") {
    const decoId = args[0];
    if (!store.decos.has(decoId)) {
      return "ERR MISSING";
    }
    history.remember(store);
    store.moveDeco(decoId, args[1], args[2]);
    return "OK MOVE " + decoId + " " + args[1] + " " + args[2];
  }
  if (command === "SCALE") {
    const decoId = args[0];
    if (!store.decos.has(decoId)) {
      return "ERR MISSING";
    }
    history.remember(store);
    const value = store.scaleDeco(decoId, args[1]);
    return "OK SCALE " + decoId + " " + args[1] + " " + value;
  }
  if (command === "DEL") {
    const decoId = args[0];
    if (!store.decos.has(decoId)) {
      return "ERR MISSING";
    }
    history.remember(store);
    store.deleteDeco(decoId);
    return "OK DEL " + decoId;
  }
  if (command === "UNDO") {
    if (history.depth() < args[0]) {
      return "ERR UNDO";
    }
    if (!history.undo(store, args[0])) {
      return "ERR UNDO";
    }
    return "OK UNDO " + args[0];
  }
  return "ERR CMD";
}

module.exports = { apply };
