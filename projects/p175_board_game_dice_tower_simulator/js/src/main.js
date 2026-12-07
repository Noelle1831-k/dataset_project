// Command router and stdin -> stdout execution loop.
const fs = require("fs");

const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

class Engine {
  constructor() {
    this.game = null;
    this.hist = new history.History();
  }

  cmdInit(args) {
    if (args.length !== 1) {
      return parser.ERR_ARGS;
    }
    const seed = parser.requireRange(args[0], 1, 2147483647);
    if (seed === null) {
      return parser.ERR_NUM;
    }
    this.game = new store.Game(seed);
    this.hist.clear();
    return "OK INIT " + seed;
  }

  dispatch(cmd, args) {
    if (cmd === "INIT") {
      return this.cmdInit(args);
    }
    if (cmd === "") {
      return parser.ERR_UNKNOWN;
    }
    if (this.game === null) {
      return parser.ERR_NO_INIT;
    }
    switch (cmd) {
      case "TIER":
        return mutations.cmdTier(this.game, this.hist, args);
      case "ADD":
        return mutations.cmdAdd(this.game, this.hist, args);
      case "ROLL":
        return mutations.cmdRoll(this.game, this.hist, args);
      case "STEP":
        return mutations.cmdStep(this.game, this.hist, args);
      case "UNDO": {
        if (args.length !== 0) {
          return parser.ERR_ARGS;
        }
        const result = history.undoCommand(this.game, this.hist);
        return result.line;
      }
      case "QUERY":
        return query.cmdQuery(this.game, args);
      case "RANK":
        return ranking.cmdRank(this.game, args);
      case "STATS":
        if (args.length !== 0) {
          return parser.ERR_ARGS;
        }
        return analytics.statsLine(this.game);
      case "STATE":
        if (args.length !== 0) {
          return parser.ERR_ARGS;
        }
        return query.reportState(this.game, this.hist);
      default:
        return parser.ERR_UNKNOWN;
    }
  }
}

function run(source) {
  const engine = new Engine();
  const lines = source.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const raw = lines[i];
    if (parser.isBlank(raw)) {
      continue;
    }
    const head = parser.splitHead(parser.tokenize(raw));
    if (head.cmd === "QUIT") {
      break;
    }
    console.log(engine.dispatch(head.cmd, head.args));
  }
  return 0;
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (err) {
    text = "";
  }
  return run(text);
}

process.exitCode = main();

module.exports = { Engine, run, main };
