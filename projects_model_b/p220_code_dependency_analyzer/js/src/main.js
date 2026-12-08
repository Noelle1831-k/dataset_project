// Command router and stdin -> stdout line-protocol loop.
"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createOperationEngine } = require("./ops");
const { createJournal } = require("./journal");
const search = require("./search");
const metrics = require("./metrics");

const MAX_K = 10000;
const MAX_STEPS = 100000;

function createApp() {
  const registry = createRegistry();
  const engine = createOperationEngine(registry);
  const journal = createJournal();

  function emit(result) {
    return result && result.lines ? result.lines : [];
  }

  function mutate(label, call) {
    const snap = journal.capture(registry, label);
    const result = call();
    if (result.ok) {
      journal.push(snap);
    }
    return result;
  }

  function cmdRegister(tokens) {
    lexer.expectArity(tokens, 3);
    const name = lexer.decodeModule(tokens[1]);
    const loc = lexer.decodeCount(tokens[2], 0, domain.MAX_LOC);
    return mutate("REGISTER", () => engine.register(name, loc));
  }

  function cmdDepend(tokens) {
    lexer.expectArity(tokens, 3);
    const src = lexer.decodeModule(tokens[1]);
    const dst = lexer.decodeModule(tokens[2]);
    return mutate("DEPEND", () => engine.depend(src, dst));
  }

  function cmdUndepend(tokens) {
    lexer.expectArity(tokens, 3);
    const src = lexer.decodeModule(tokens[1]);
    const dst = lexer.decodeModule(tokens[2]);
    return mutate("UNDEPEND", () => engine.undepend(src, dst));
  }

  function cmdRemove(tokens) {
    lexer.expectArity(tokens, 2);
    const name = lexer.decodeModule(tokens[1]);
    return mutate("REMOVE", () => engine.remove(name));
  }

  function cmdAnalyze(tokens) {
    lexer.expectArity(tokens, 1);
    return engine.analyze();
  }

  function cmdImpact(tokens) {
    lexer.expectArity(tokens, 2);
    return search.impactLines(registry, lexer.decodeModule(tokens[1]));
  }

  function cmdInspect(tokens) {
    lexer.expectArity(tokens, 2);
    const name = lexer.decodeModule(tokens[1]);
    const node = registry.get(name);
    if (node === undefined) {
      return { ok: false, lines: [metrics.renderErr([domain.ERR_NOENT, "INSPECT", name])] };
    }
    const deps = Array.from(node.outEdges).sort().join(",") || "-";
    const head = "INSPECT " + name + " loc=" + node.loc + " out=" + node.outEdges.size +
      " in=" + node.inEdges.size + " deps=" + deps;
    return { ok: true, lines: [metrics.renderOk([head])] };
  }

  function cmdLeaderboard(tokens) {
    lexer.expectRangeArity(tokens, 1, 2);
    const k = lexer.decodeOptionalCount(tokens, 1, 5, 1, MAX_K);
    return search.leaderboardLines(registry, k);
  }

  function cmdMetrics(tokens) {
    lexer.expectArity(tokens, 1);
    return metrics.metricsLines(registry);
  }

  function cmdRollback(tokens) {
    lexer.expectRangeArity(tokens, 1, 2);
    const steps = lexer.decodeOptionalCount(tokens, 1, 1, 1, MAX_STEPS);
    if (journal.depth() === 0) {
      return { ok: false, lines: [metrics.renderErr([domain.ERR_EMPTY, "ROLLBACK"])] };
    }
    const done = journal.rollback(registry, steps);
    const head = "ROLLBACK " + done + " " + registry.nodeCount() + " " +
      registry.edgeCount();
    return { ok: true, lines: [metrics.renderOk([head])] };
  }

  const routes = {
    REGISTER: cmdRegister,
    DEPEND: cmdDepend,
    UNDEPEND: cmdUndepend,
    REMOVE: cmdRemove,
    ANALYZE: cmdAnalyze,
    IMPACT: cmdImpact,
    INSPECT: cmdInspect,
    LEADERBOARD: cmdLeaderboard,
    METRICS: cmdMetrics,
    ROLLBACK: cmdRollback,
  };

  function dispatch(tokens) {
    if (tokens.length === 0) {
      return [];
    }
    let cmd = "";
    try {
      cmd = lexer.canonicalCommand(tokens[0]);
    } catch (err) {
      if (err instanceof lexer.TokenError) {
        return [metrics.renderErr([domain.ERR_UNKNOWN, "-"])];
      }
      throw err;
    }
    const handler = routes[cmd];
    if (handler === undefined) {
      return [metrics.renderErr([domain.ERR_UNKNOWN, cmd])];
    }
    try {
      return emit(handler(tokens));
    } catch (err) {
      if (err instanceof lexer.TokenError) {
        return [metrics.renderErr([domain.ERR_ARGS, cmd])];
      }
      throw err;
    }
  }

  return { registry, engine, journal, dispatch, routes };
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const app = createApp();
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = lexer.splitLine(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const verb = tokens[0].toUpperCase();
    if (verb === "EXIT" || verb === "QUIT") {
      break;
    }
    const produced = app.dispatch(tokens);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { createApp, main };
