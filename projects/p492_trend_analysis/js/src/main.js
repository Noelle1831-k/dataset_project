const fs = require("fs");

const { SCORE_MAX, classifyInt, tokenize, validCategory } = require("./parser");
const { newStore } = require("./store");
const { History, undo } = require("./history");
const { doAdd, doDelete, doUpdate, doView } = require("./mutations");
const { denseRank, matchCount, rangeScan } = require("./query");
const { parseTopk, topRows, trendOf } = require("./ranking");
const { categoryReport, globalReport } = require("./analytics");

function handleRange(store, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const loCheck = classifyInt(args[0], 0, SCORE_MAX);
  if (loCheck.code === "bad") {
    return "ERR ARGS";
  }
  if (loCheck.code === "range") {
    return "ERR RANGE";
  }
  const hiCheck = classifyInt(args[1], 0, SCORE_MAX);
  if (hiCheck.code === "bad") {
    return "ERR ARGS";
  }
  if (hiCheck.code === "range") {
    return "ERR RANGE";
  }
  if (loCheck.value > hiCheck.value) {
    return "ERR RANGE";
  }
  const rows = rangeScan(store, loCheck.value, hiCheck.value);
  const lines = ["RANGE " + matchCount(rows)];
  for (let idx = 0; idx < rows.length; idx += 1) {
    lines.push("ITEM " + rows[idx].id + " " + rows[idx].score);
  }
  lines.push("END");
  return lines.join("\n");
}

function handleTopn(store, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const check = parseTopk(args[0]);
  if (check.code === "bad") {
    return "ERR ARGS";
  }
  if (check.code === "range") {
    return "ERR RANGE";
  }
  const rows = topRows(store, check.value);
  const ranks = denseRank(rows, trendOf);
  const lines = [];
  for (let idx = 0; idx < rows.length; idx += 1) {
    const item = rows[idx];
    lines.push("TOP " + ranks[idx] + " " + item.id + " " + trendOf(item));
  }
  lines.push("END " + rows.length);
  return lines.join("\n");
}

function handleCat(store, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  if (!validCategory(args[0])) {
    return "ERR CAT";
  }
  return categoryReport(store, args[0]);
}

function handle(store, hist, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "ADD") {
    return doAdd(store, hist, args);
  } else if (cmd === "UPD") {
    return doUpdate(store, hist, args);
  } else if (cmd === "VIEW") {
    return doView(store, hist, args);
  } else if (cmd === "DEL") {
    return doDelete(store, hist, args);
  } else if (cmd === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return undo(store, hist);
  } else if (cmd === "TOPN") {
    return handleTopn(store, args);
  } else if (cmd === "CAT") {
    return handleCat(store, args);
  } else if (cmd === "RANGE") {
    return handleRange(store, args);
  } else if (cmd === "STATS") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return globalReport(store);
  }
  return "ERR CMD";
}

function run(text) {
  const store = newStore();
  const hist = new History();
  const lines = text.split("\n");
  for (let idx = 0; idx < lines.length; idx += 1) {
    const tokens = tokenize(lines[idx]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length > 1) {
        console.log("ERR ARGS");
        continue;
      }
      console.log("BYE");
      return 0;
    }
    console.log(handle(store, hist, tokens));
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const code = run(text);
  process.exit(code);
}

main();
