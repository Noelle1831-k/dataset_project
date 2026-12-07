const fs = require("fs");
const { tokenize } = require("./parser");
const { Engine } = require("./store");
const { cmdEvent, cmdRule, cmdScan, cmdAck } = require("./mutations");
const { undoLast } = require("./history");
const { cmdList } = require("./query");
const { cmdRank } = require("./ranking");
const { cmdStats } = require("./analytics");

function dispatch(engine, tokens, out) {
  const command = tokens[0];
  if (command === "EVENT") {
    cmdEvent(engine, tokens, out);
  } else if (command === "RULE") {
    cmdRule(engine, tokens, out);
  } else if (command === "SCAN") {
    cmdScan(engine, tokens, out);
  } else if (command === "ACK") {
    cmdAck(engine, tokens, out);
  } else if (command === "LIST") {
    cmdList(engine, tokens, out);
  } else if (command === "RANK") {
    cmdRank(engine, tokens, out);
  } else if (command === "STATS") {
    cmdStats(engine, tokens, out);
  } else if (command === "UNDO") {
    if (tokens.length !== 1) {
      out.push("ERR SYNTAX");
      return false;
    }
    const action = undoLast(engine);
    if (action === null) {
      out.push("ERR EMPTY");
    } else {
      out.push("OK UNDO " + action);
    }
  } else if (command === "QUIT") {
    if (tokens.length !== 1) {
      out.push("ERR SYNTAX");
      return false;
    }
    return true;
  } else {
    out.push("ERR UNKNOWN");
  }
  return false;
}

function run(text) {
  const engine = new Engine();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = tokenize(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    const stop = dispatch(engine, tokens, output);
    if (stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
