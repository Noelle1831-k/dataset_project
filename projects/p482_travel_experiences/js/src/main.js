const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { add, update, del, book, cancel, review, pref } = require("./mutations");
const { History, undo } = require("./history");
const { find } = require("./query");
const { recommend } = require("./ranking");
const { stats } = require("./analytics");

const HANDLERS = {
  ADD: add,
  UPD: update,
  DEL: del,
  BOOK: book,
  CANCEL: cancel,
  REVIEW: review,
  PREF: pref,
  FIND: find,
  REC: recommend,
  STATS: stats,
};

function run(text) {
  const store = new Store();
  const hist = new History();
  const out = [];
  const lines = text.split("\n");
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const cmd = tokens[0].toUpperCase();
    if (cmd === "QUIT") {
      break;
    }
    if (cmd === "UNDO") {
      out.push(...undo(store, hist));
      continue;
    }
    const handler = HANDLERS[cmd];
    if (handler === undefined) {
      out.push("ERR PARSE");
      continue;
    }
    out.push(...handler(store, hist, tokens));
  }
  return out;
}

const data = fs.readFileSync(0, "utf8");
const result = run(data);
if (result.length > 0) {
  process.stdout.write(result.join("\n") + "\n");
}
