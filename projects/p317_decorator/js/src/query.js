"use strict";

const parser = require("./parser");
const geometry = require("./store");

function formatRecord(record) {
  return "D " + record[0] + " " + record[1] + " " + record[2] + " " + record[3] + " " + record[4] + " " + record[5] + " " + record[6] + " " + record[7];
}

function listing(records) {
  const lines = ["COUNT " + records.length];
  for (const record of records) {
    lines.push(formatRecord(record));
  }
  return lines;
}

function matches(record, field, value) {
  if (field === "kind") {
    return record[2] === value;
  }
  if (field === "color") {
    return record[3] === value;
  }
  return record[1] === value;
}

function runQuery(store, args) {
  const sub = args[0];
  if (sub === "list") {
    return listing(store.allRecords());
  }
  if (sub === "filter") {
    const field = args[1];
    const value = args[2];
    if (field === "kind" && !parser.KINDS.includes(value)) {
      return ["ERR KIND"];
    }
    if (field === "color" && !parser.isColor(value)) {
      return ["ERR FORMAT"];
    }
    if (field === "asset" && !parser.isIdent(value)) {
      return ["ERR FORMAT"];
    }
    const found = store.allRecords().filter((record) => matches(record, field, value));
    return listing(found);
  }
  if (sub === "box") {
    const [x1, y1, x2, y2] = [args[1], args[2], args[3], args[4]];
    const found = [];
    for (const ident of store.decoIds()) {
      const deco = store.decos.get(ident);
      const asset = store.assets.get(deco.asset);
      if (geometry.intersects(asset, deco, x1, y1, x2, y2)) {
        found.push(store.record(ident));
      }
    }
    return listing(found);
  }
  if (sub === "find") {
    const ident = args[1];
    if (!store.decos.has(ident)) {
      return ["ERR MISSING"];
    }
    return ["DECO " + formatRecord(store.record(ident)).slice(2)];
  }
  return ["ERR CMD"];
}

module.exports = { formatRecord, listing, matches, runQuery };
