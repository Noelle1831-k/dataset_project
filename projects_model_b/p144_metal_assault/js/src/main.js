"use strict";

const fs = require("fs");
const { splitTokens, parseInteger, validId, parseOptions, roleValue } = require("./lexer");
const { createEngine } = require("./ops");
const { filterUnits } = require("./search");
const { reportLines } = require("./metrics");

const engine = createEngine();

function fail(code) {
  return ["ERR " + code];
}

function handleInit(tokens) {
  let capacity = 64;
  if (tokens.length === 1) {
    capacity = 64;
  } else if (tokens.length === 2) {
    if (tokens[1].indexOf("=") < 0) {
      const parsed = parseInteger(tokens[1], 1, 512);
      if (parsed.code) {
        return fail(parsed.code);
      }
      capacity = parsed.value;
    } else {
      const options = parseOptions([tokens[1]], ["capacity"]);
      if (options.code) {
        return fail(options.code);
      }
      const parsed = parseInteger(options.fields.capacity, 1, 512);
      if (parsed.code) {
        return fail(parsed.code);
      }
      capacity = parsed.value;
    }
  } else {
    return fail("SYNTAX");
  }
  return engine.init(capacity).lines;
}

function handleRegister(tokens) {
  if (tokens.length !== 5) {
    return fail("SYNTAX");
  }
  const eid = tokens[1];
  const role = roleValue(tokens[2]);
  if (!validId(eid)) {
    return fail("BAD_ID");
  }
  if (role === null) {
    return fail("BAD_ROLE");
  }
  const hp = parseInteger(tokens[3], 1, 1000);
  if (hp.code) {
    return fail(hp.code);
  }
  const atk = parseInteger(tokens[4], 1, 500);
  if (atk.code) {
    return fail(atk.code);
  }
  const result = engine.register(eid, role, hp.value, atk.value);
  return result.ok ? result.lines : fail(result.code);
}

function handleEngage(tokens) {
  if (tokens.length !== 4) {
    return fail("SYNTAX");
  }
  if (!validId(tokens[1]) || !validId(tokens[2])) {
    return fail("BAD_ID");
  }
  const power = parseInteger(tokens[3], 0, 500);
  if (power.code) {
    return fail(power.code);
  }
  const result = engine.engage(tokens[1], tokens[2], power.value);
  return result.ok ? result.lines : fail(result.code);
}

function handleReport(tokens) {
  const options = parseOptions(tokens.slice(1), ["role", "top"]);
  if (options.code) {
    return fail(options.code);
  }
  let role = null;
  if (options.fields.role !== undefined) {
    role = roleValue(options.fields.role);
    if (role === null) {
      return fail("BAD_ROLE");
    }
  }
  let top = 3;
  if (options.fields.top !== undefined) {
    const parsed = parseInteger(options.fields.top, 0, 10);
    if (parsed.code) {
      return fail(parsed.code);
    }
    top = parsed.value;
  }
  return reportLines(filterUnits(engine.registry.orderedUnits(), role), top);
}

function dispatch(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "INIT") {
    return { lines: handleInit(tokens), stop: false };
  }
  if (command === "REGISTER") {
    return { lines: handleRegister(tokens), stop: false };
  }
  if (command === "ENGAGE") {
    return { lines: handleEngage(tokens), stop: false };
  }
  if (command === "REMOVE") {
    if (tokens.length !== 2) {
      return { lines: fail("SYNTAX"), stop: false };
    }
    if (!validId(tokens[1])) {
      return { lines: fail("BAD_ID"), stop: false };
    }
    const result = engine.remove(tokens[1]);
    return { lines: result.ok ? result.lines : fail(result.code), stop: false };
  }
  if (command === "ROLLBACK") {
    if (tokens.length !== 2) {
      return { lines: fail("SYNTAX"), stop: false };
    }
    const steps = parseInteger(tokens[1], 1, 128);
    if (steps.code) {
      return { lines: fail(steps.code), stop: false };
    }
    return { lines: engine.rollback(steps.value).lines, stop: false };
  }
  if (command === "REPORT") {
    return { lines: handleReport(tokens), stop: false };
  }
  return { lines: fail("UNKNOWN_CMD"), stop: false };
}

const input = fs.readFileSync(0, "utf8");
const lines = input.split(/\r?\n/);
for (let index = 0; index < lines.length; index += 1) {
  const result = dispatch(lines[index]);
  if (result.lines.length > 0) {
    process.stdout.write(result.lines.join("\n") + "\n");
  }
  if (result.stop) {
    break;
  }
}
