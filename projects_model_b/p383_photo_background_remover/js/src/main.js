// Table-driven command router and stdin -> stdout line loop.

const fs = require("fs");
const { ERR_BAD_ARG, ERR_BAD_FILTER, ERR_NO_PHOTO, ERR_SYNTAX } = require("./domain");
const { tokenizeLine, parseId, parseInteger } = require("./lexer");
const { renderInspect } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterPhotos, resolveKey, resolveOp } = require("./search");

function createRouter() {
  const registry = createRegistry();
  const engine = createOperationEngine(registry);

  function inspect(tokens) {
    if (tokens.length !== 2) {
      return [ERR_SYNTAX];
    }
    const pid = parseId(tokens[1]);
    const photo = registry.find(pid);
    if (photo === undefined) {
      return [pid === null ? ERR_BAD_ARG : ERR_NO_PHOTO];
    }
    return [renderInspect(photo)];
  }

  function filter(tokens) {
    if (tokens.length !== 4) {
      return [ERR_SYNTAX];
    }
    const key = resolveKey(tokens[1]);
    const op = resolveOp(tokens[2]);
    if (key === null || op === null) {
      return [ERR_BAD_FILTER];
    }
    const value = parseInteger(tokens[3]);
    if (value === null) {
      return [ERR_BAD_ARG];
    }
    const hits = filterPhotos(registry.all(), key, op, value);
    const listing = hits.length > 0 ? hits.join(",") : "-";
    return [`OK FILTER count=${hits.length} ids=${listing}`];
  }

  const table = {
    LOAD: engine.load,
    PAINT: engine.paint,
    MASK: engine.mask,
    APPLY: engine.apply,
    ROLLBACK: engine.rollback,
    INSPECT: inspect,
    FILTER: filter,
  };

  function dispatch(tokens) {
    const handler = table[tokens[0].toUpperCase()];
    if (handler === undefined) {
      return [ERR_SYNTAX];
    }
    return handler(tokens);
  }

  return { dispatch };
}

function run(lines, sink) {
  const router = createRouter();
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = tokenizeLine(line);
    if (tokens === null) {
      sink(ERR_SYNTAX);
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      return 0;
    }
    for (const output of router.dispatch(tokens)) {
      sink(output);
    }
  }
  return 0;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  return run(lines, (text) => process.stdout.write(text + "\n"));
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { createRouter, run, main };
