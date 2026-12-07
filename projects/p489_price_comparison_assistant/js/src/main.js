"use strict";

// Command dispatcher and stdin->stdout execution loop.

const fs = require("fs");

const { Store } = require("./store");
const { History } = require("./history");
const {
  createOffer,
  setField,
  replaceFields,
  deleteOffer
} = require("./mutations");
const { isIdent, parseInteger, parseRange, tokenize } = require("./parser");
const { collect, parseFilters } = require("./query");
const { listingLines, rankLines, topK } = require("./ranking");
const { report, savings } = require("./analytics");

class Engine {
  constructor() {
    this.store = new Store();
    this.history = new History();
  }

  apply(rec) {
    if (rec !== null && rec !== undefined) {
      this.history.record(rec);
    }
  }

  cmdAdd(args) {
    const { rec, err } = createOffer(this.store, args);
    if (err !== null) {
      return "ERR " + err;
    }
    this.apply(rec);
    return "OK ADD " + args[0];
  }

  cmdOffer(args) {
    const { rec, err } = setField(this.store, args);
    if (err !== null) {
      return "ERR " + err;
    }
    this.apply(rec);
    return "OK OFFER " + args[0];
  }

  cmdUpdate(args) {
    const { rec, err } = replaceFields(this.store, args);
    if (err !== null) {
      return "ERR " + err;
    }
    this.apply(rec);
    return "OK UPDATE " + args[0];
  }

  cmdDelete(args) {
    const { rec, err } = deleteOffer(this.store, args);
    if (err !== null) {
      return "ERR " + err;
    }
    this.apply(rec);
    return "OK DELETE " + args[0];
  }

  cmdQuery(args) {
    const criteria = parseFilters(args);
    if (criteria === null) {
      return "ERR BAD_ARG";
    }
    const rows = collect(this.store, criteria);
    const lines = listingLines(rows);
    lines.push("COUNT " + rows.length);
    return lines.join("\n");
  }

  cmdTop(args) {
    if (args.length !== 2) {
      return "ERR BAD_ARG";
    }
    const product = args[0];
    if (!isIdent(product)) {
      return "ERR BAD_ARG";
    }
    const k = parseRange(args[1], 1, 100);
    if (k === null) {
      return "ERR BAD_ARG";
    }
    const rows = this.store.buyableByProduct(product);
    const picked = topK(rows, k);
    const lines = rankLines(picked);
    lines.push("COUNT " + picked.length);
    return lines.join("\n");
  }

  cmdStats(args) {
    if (args.length !== 1 || !isIdent(args[0])) {
      return "ERR BAD_ARG";
    }
    const product = args[0];
    const allRows = this.store.byProduct(product);
    const buyable = this.store.buyableByProduct(product);
    return report(product, allRows, buyable).join("\n");
  }

  cmdUndo(args) {
    let count = 1;
    if (args.length === 1) {
      count = parseRange(args[0], 1, 1000);
      if (count === null) {
        return "ERR BAD_ARG";
      }
    } else if (args.length > 1) {
      return "ERR BAD_ARG";
    }
    const applied = this.history.undo(this.store, count);
    return "UNDONE " + applied + "\nSIZE " + this.store.size();
  }

  dispatch(line) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      return null;
    }
    const verb = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    if (verb === "QUIT") {
      return "QUIT";
    }
    if (verb === "ADD") {
      return this.cmdAdd(args);
    }
    if (verb === "OFFER") {
      return this.cmdOffer(args);
    }
    if (verb === "UPDATE") {
      return this.cmdUpdate(args);
    }
    if (verb === "DELETE") {
      return this.cmdDelete(args);
    }
    if (verb === "QUERY") {
      return this.cmdQuery(args);
    }
    if (verb === "TOP") {
      return this.cmdTop(args);
    }
    if (verb === "STATS") {
      return this.cmdStats(args);
    }
    if (verb === "UNDO") {
      return this.cmdUndo(args);
    }
    if (verb === "SAVINGS") {
      if (args.length !== 2) {
        return "ERR BAD_ARG";
      }
      const ref = parseInteger(args[0]);
      const best = parseInteger(args[1]);
      if (ref === null || best === null || ref < 0 || best < 0) {
        return "ERR BAD_ARG";
      }
      return "SAVINGS " + savings(ref, best);
    }
    if (verb === "SIZE") {
      if (args.length !== 0) {
        return "ERR BAD_ARG";
      }
      return "SIZE " + this.store.size();
    }
    if (verb === "DEPTH") {
      if (args.length !== 0) {
        return "ERR BAD_ARG";
      }
      return "DEPTH " + this.history.depth();
    }
    return "ERR BAD_CMD";
  }
}

function run(text) {
  const engine = new Engine();
  const out = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const result = engine.dispatch(raw);
    if (result === null) {
      continue;
    }
    if (result === "QUIT") {
      break;
    }
    out.push(result);
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (err) {
    text = "";
  }
  run(text);
}

if (require.main === module) {
  main();
}

module.exports = { Engine, run };
