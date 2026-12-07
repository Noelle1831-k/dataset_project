"use strict";

const fs = require("fs");
const { splitCmd, toInt } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { dispatchMutation, isMutation } = require("./mutations");
const { runQuery } = require("./query");
const { renderPlan, topK } = require("./ranking");
const { statsLine, histLine } = require("./analytics");

function handle(store, hist, cmd, args) {
  if (isMutation(cmd)) {
    return [dispatchMutation(store, hist, cmd, args)];
  }
  if (cmd === "SCHEDULE") {
    if (args.length !== 0) {
      return ["ERR E_ARG"];
    }
    return renderPlan(store);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR E_ARG"];
    }
    return [hist.undo(store)];
  }
  if (cmd === "QUERY") {
    return runQuery(store, args);
  }
  if (cmd === "STATS") {
    if (args.length === 0) {
      return [statsLine(store)];
    }
    if (args.length === 1 && args[0].toUpperCase() === "LOAD") {
      const out = [statsLine(store)];
      let total = 0;
      for (const tid of store.order) {
        const task = store.get(tid);
        if (task !== null) {
          total += task.dur;
        }
      }
      let ratio = 0;
      if (store.work > 0) {
        ratio = Math.floor((total * 10000) / store.work);
      }
      out.push("LOAD " + ratio);
      return out;
    }
    return ["ERR E_ARG"];
  }
  if (cmd === "HIST") {
    if (args.length !== 0) {
      return ["ERR E_ARG"];
    }
    return [histLine(store, hist)];
  }
  if (cmd === "TOPK") {
    if (args.length !== 1) {
      return ["ERR E_ARG"];
    }
    const val = toInt(args[0]);
    if (val === null || val < 0) {
      return ["ERR E_ARG"];
    }
    const picked = topK(store, val);
    const lines = ["K " + picked.length];
    for (const task of picked) {
      lines.push("T " + task.tid + " " + task.name + " " + task.dur + " " + task.prio + " " + task.fixed);
    }
    return lines;
  }
  return ["ERR E_CMD"];
}

function run(lines) {
  const store = new Store();
  const hist = new History();
  const out = [];
  for (const line of lines) {
    const stripped = line.trim();
    if (stripped === "") {
      continue;
    }
    if (stripped.toUpperCase() === "QUIT") {
      break;
    }
    const parsed = splitCmd(stripped);
    if (parsed.cmd === null) {
      continue;
    }
    const result = handle(store, hist, parsed.cmd, parsed.args);
    for (const item of result) {
      out.push(item);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  const out = run(lines);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { run, handle };
