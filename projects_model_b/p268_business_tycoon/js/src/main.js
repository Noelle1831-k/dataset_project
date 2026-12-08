// Business Tycoon stdin/stdout command dispatcher.
const fs = require("fs");
const domain = require("./domain");
const journalModule = require("./journal");
const lex = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registryModule = require("./registry");
const search = require("./search");

function createCli() {
  let state = domain.createState();
  const journal = journalModule.createJournal();
  let registry = registryModule.createRegistry(state.employees);
  const engine = ops.createOperationEngine(journal);

  function fail(error) {
    return { ok: false, lines: [`ERR ${error.code}`], stop: false };
  }

  function handleInit(fields) {
    lex.requireFields(fields, ["capital"]);
    const capital = domain.validateCapital(fields.capital);
    domain.resetState(state, capital);
    journal.clear();
    registry = registryModule.createRegistry(state.employees);
    return {
      ok: true,
      lines: [`OK INIT capital=${capital} turn=0 staff=0`],
      stop: false,
    };
  }

  function handleHire(fields) {
    lex.requireFields(fields, ["id", "role", "skill", "salary"]);
    const employee = domain.createEmployee(
      fields.id, fields.role, fields.skill, fields.salary
    );
    return {
      ok: true,
      lines: [engine.hire(state, registry, employee)],
      stop: false,
    };
  }

  function handleUpdate(fields) {
    lex.requireFields(fields, ["id"], ["skill", "salary"]);
    const id = lex.parseId(fields.id);
    const skill =
      fields.skill !== undefined ? lex.parseInteger(fields.skill, 0, 100) : undefined;
    const salary =
      fields.salary !== undefined
        ? lex.parseInteger(fields.salary, 0, 100000)
        : undefined;
    return {
      ok: true,
      lines: [engine.update(state, registry, id, skill, salary)],
      stop: false,
    };
  }

  function handleStep(fields) {
    lex.requireFields(fields, ["demand", "price", "marketing"]);
    const demand = lex.parseInteger(fields.demand, 0, 100000);
    const price = lex.parseInteger(fields.price, 0, 10000);
    const marketing = lex.parseInteger(fields.marketing, 0, 1000000);
    return {
      ok: true,
      lines: engine.step(state, registry, demand, price, marketing),
      stop: false,
    };
  }

  function handleRollback(fields) {
    lex.requireFields(fields, ["steps"]);
    const steps = lex.parseInteger(
      fields.steps, 1, journalModule.JOURNAL_LIMIT
    );
    state = journal.rollback(steps);
    registry = registryModule.createRegistry(state.employees);
    return {
      ok: true,
      lines: [
        `OK ROLLBACK steps=${steps} turn=${state.turn} capital=${state.capital} staff=${registry.count()}`,
      ],
      stop: false,
    };
  }

  function handleReport(fields) {
    domain.ensureInitialized(state);
    lex.requireFields(fields, [], ["role", "sort", "top"]);
    const role =
      fields.role !== undefined ? lex.parseChoice(fields.role, domain.ROLES) : undefined;
    const sortKey = fields.sort !== undefined ? fields.sort : "skill";
    if (!search.SORT_KEYS.includes(sortKey)) {
      throw new lex.ProtocolError("ARG");
    }
    const top =
      fields.top !== undefined ? lex.parseInteger(fields.top, 1, 20) : 20;
    const capacity = engine.capacity(registry.all());
    return {
      ok: true,
      lines: metrics.renderReport(state, registry, capacity, role, sortKey, top),
      stop: false,
    };
  }

  function dispatch(command, fields, tokens) {
    if (command === "INIT") return handleInit(fields);
    if (command === "HIRE") return handleHire(fields);
    if (command === "UPDATE") return handleUpdate(fields);
    if (command === "REMOVE") {
      lex.requireFields(fields, ["id"]);
      return {
        ok: true,
        lines: [engine.remove(state, registry, lex.parseId(fields.id))],
        stop: false,
      };
    }
    if (command === "STEP") return handleStep(fields);
    if (command === "ROLLBACK") return handleRollback(fields);
    if (command === "REPORT") return handleReport(fields);
    if (command === "EXIT" || command === "QUIT") {
      return tokens.length
        ? { ok: true, lines: ["ERR ARG"], stop: false }
        : { ok: true, lines: [], stop: true };
    }
    return { ok: false, lines: ["ERR UNKNOWN"], stop: false };
  }

  function handle(raw) {
    const decoded = lex.splitLine(raw);
    if (decoded === undefined) {
      return { ok: true, lines: [], stop: false };
    }
    try {
      const fields = lex.decodeFields(decoded.tokens);
      return dispatch(decoded.command, fields, decoded.tokens);
    } catch (error) {
      return fail(error);
    }
  }

  function run() {
    const raw = fs.readFileSync(0, "utf8");
    const output = [];
    for (const line of raw.split(/\r?\n/)) {
      const result = handle(line);
      output.push(...result.lines);
      if (result.stop) break;
    }
    if (output.length) process.stdout.write(output.join("\n") + "\n");
    return 0;
  }

  return { handle, run };
}

if (require.main === module) {
  process.exitCode = createCli().run();
}

module.exports = { createCli };
