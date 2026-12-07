const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { newStore } = require("./store");

const HANDLERS = {
  MEMBER: mutations.cmdMember,
  TASK: mutations.cmdTask,
  ASSIGN: mutations.cmdAssign,
  LOG: mutations.cmdLog,
  STATUS: mutations.cmdStatus,
  DEL: mutations.cmdDel,
  LIST: query.cmdList,
  RANK: ranking.cmdRank,
  STATS: analytics.cmdStats,
};

function handle(store, cmd, args) {
  if (cmd === "UNDO") {
    return history.undo(store);
  }
  if (cmd === "NOW") {
    if (args.length !== 1) {
      return "ERR ARG";
    }
    const day = parser.parseIntStrict(args[0]);
    if (day === null) {
      return "ERR ARG";
    }
    if (!parser.inRange(day, 0, 100000)) {
      return "ERR RANGE";
    }
    store.now = day;
    return "OK NOW " + String(day);
  }
  if (!Object.prototype.hasOwnProperty.call(HANDLERS, cmd)) {
    return "ERR CMD";
  }
  return HANDLERS[cmd](store, args);
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const store = newStore();
  for (let i = 0; i < lines.length; i += 1) {
    const parsed = parser.splitCommand(lines[i]);
    if (parsed === null) {
      continue;
    }
    if (parsed.cmd === "QUIT") {
      break;
    }
    process.stdout.write(handle(store, parsed.cmd, parsed.args) + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { handle, run };
