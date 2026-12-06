// Filtering, range scans and listing views over the territory registry.

const parser = require("./parser");

function terrLine(item) {
  const who = item.rep !== null ? item.rep : "-";
  return (
    "TERR " + item.tid + " " + item.quota + " " + item.sales + " " +
    item.region + " " + who + " " + item.name
  );
}

function sortedTerrs(storeObj) {
  const keys = Array.from(storeObj.terrs.keys()).sort();
  const out = [];
  for (const key of keys) {
    out.push(storeObj.terrs.get(key));
  }
  return out;
}

function cmdQuery(storeObj, rest) {
  const tokens = parser.tokenize(rest);
  if (tokens.length === 0) {
    return ["ERR ARGS"];
  }
  const head = tokens[0];
  if (head === "ALL") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    const lines = sortedTerrs(storeObj).map((item) => terrLine(item));
    if (lines.length === 0) {
      return ["OK EMPTY"];
    }
    return lines;
  }
  if (head === "REP") {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    const rep = storeObj.rep(tokens[1]);
    if (rep === null) {
      return ["ERR NOENT"];
    }
    const held = storeObj.assignedTerrs(rep.rid);
    let total = 0;
    for (const item of held) {
      total += item.sales;
    }
    const active = rep.active ? 1 : 0;
    const lines = [
      "REP " + rep.rid + " " + active + " " + held.length + " " + total + " " + rep.name,
    ];
    for (const item of held) {
      lines.push(terrLine(item));
    }
    return lines;
  }
  if (head === "REGION") {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    const region = tokens[1];
    if (!parser.validRegion(region)) {
      return ["ERR ARGS"];
    }
    const hits = [];
    let sales = 0;
    let quota = 0;
    for (const item of storeObj.terrs.values()) {
      if (item.region !== region) {
        continue;
      }
      hits.push(item);
      sales += item.sales;
      quota += item.quota;
    }
    if (hits.length === 0) {
      return ["OK EMPTY"];
    }
    const lines = ["REGION " + region + " " + hits.length + " " + sales + " " + quota];
    for (const item of sortedTerrs(storeObj)) {
      if (item.region === region) {
        lines.push(terrLine(item));
      }
    }
    return lines;
  }
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  const item = storeObj.terr(tokens[0]);
  if (item === null) {
    return ["ERR NOENT"];
  }
  return [terrLine(item)];
}

module.exports = { terrLine, sortedTerrs, cmdQuery };
