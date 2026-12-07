const fs = require("fs");
const {
  splitLine,
  parseDay,
  parseAmount,
  parseKind,
  parseUInt,
  validId,
  validCategory,
} = require("./parser");
const { makeStore } = require("./store");
const { addEntry, updateEntry, deleteEntry } = require("./mutations");
const { historyDepth, pushRecord, undoLast } = require("./history");
const { listSchedule } = require("./query");
const { rankSchedule } = require("./ranking");
const { summaryLine } = require("./analytics");

function fail(code) {
  console.log(`ERR ${code}`);
}

function handleAdd(store, stack, args) {
  if (args.length !== 5) {
    fail("ARGS");
    return;
  }
  const [ident, kindText, amountText, dayText, category] = args;
  const kind = parseKind(kindText);
  const amount = parseAmount(amountText);
  const day = parseDay(dayText);
  if (!validId(ident) || kind === null || amount === null || day === null || !validCategory(category)) {
    fail("TYPE");
    return;
  }
  const [code, record] = addEntry(store, ident, kind, amount, day, category);
  if (code !== "OK") {
    fail(code);
    return;
  }
  pushRecord(stack, record);
  console.log(`OK ADD ${ident}`);
}

function handleUpdate(store, stack, args) {
  if (args.length !== 4) {
    fail("ARGS");
    return;
  }
  const [ident, amountText, dayText, category] = args;
  const amount = parseAmount(amountText);
  const day = parseDay(dayText);
  if (!validId(ident) || amount === null || day === null || !validCategory(category)) {
    fail("TYPE");
    return;
  }
  const [code, record] = updateEntry(store, ident, amount, day, category);
  if (code !== "OK") {
    fail(code);
    return;
  }
  pushRecord(stack, record);
  console.log(`OK UPDATE ${ident}`);
}

function handleDelete(store, stack, args) {
  if (args.length !== 1) {
    fail("ARGS");
    return;
  }
  const ident = args[0];
  if (!validId(ident)) {
    fail("TYPE");
    return;
  }
  const [code, record] = deleteEntry(store, ident);
  if (code !== "OK") {
    fail(code);
    return;
  }
  pushRecord(stack, record);
  console.log(`OK DELETE ${ident}`);
}

function handleList(store, args) {
  if (args.length !== 2 && args.length !== 3) {
    fail("ARGS");
    return;
  }
  const low = parseDay(args[0]);
  const high = parseDay(args[1]);
  let kind = null;
  if (args.length === 3) {
    kind = parseKind(args[2]);
  }
  if (low === null || high === null || (args.length === 3 && kind === null)) {
    fail("TYPE");
    return;
  }
  if (low > high) {
    fail("RANGE");
    return;
  }
  const found = listSchedule(store, low, high, kind);
  for (const entry of found) {
    console.log(`ITEM ${entry.line()}`);
  }
  console.log(`LISTEND ${found.length}`);
}

function handleRank(store, args) {
  if (args.length !== 3 && args.length !== 4) {
    fail("ARGS");
    return;
  }
  const low = parseDay(args[0]);
  const high = parseDay(args[1]);
  const limit = parseUInt(args[2], 1, 2000);
  let kind = null;
  if (args.length === 4) {
    kind = parseKind(args[3]);
  }
  if (low === null || high === null || limit === null || (args.length === 4 && kind === null)) {
    fail("TYPE");
    return;
  }
  if (low > high) {
    fail("RANGE");
    return;
  }
  const [shown, total] = rankSchedule(store, low, high, limit, kind);
  let index = 1;
  for (const entry of shown) {
    console.log(`RANK ${index} ${entry.line()}`);
    index += 1;
  }
  console.log(`RANKEND ${shown.length} ${total}`);
}

function handleSummary(store, args) {
  if (args.length !== 2) {
    fail("ARGS");
    return;
  }
  const low = parseDay(args[0]);
  const high = parseDay(args[1]);
  if (low === null || high === null) {
    fail("TYPE");
    return;
  }
  if (low > high) {
    fail("RANGE");
    return;
  }
  console.log(summaryLine(store, low, high));
}

function run(input) {
  const store = makeStore();
  const stack = [];
  const lines = input.split(/\r?\n/);
  let index = 0;
  while (index < lines.length) {
    const [command, args] = splitLine(lines[index]);
    index += 1;
    if (command === null) {
      continue;
    }
    if (command === "QUIT") {
      break;
    }
    if (command === "ADD") {
      handleAdd(store, stack, args);
    } else if (command === "UPDATE") {
      handleUpdate(store, stack, args);
    } else if (command === "DELETE") {
      handleDelete(store, stack, args);
    } else if (command === "LIST") {
      handleList(store, args);
    } else if (command === "RANK") {
      handleRank(store, args);
    } else if (command === "SUMMARY") {
      handleSummary(store, args);
    } else if (command === "UNDO") {
      if (args.length !== 0) {
        fail("ARGS");
      } else if (historyDepth(stack) === 0) {
        console.log("UNDO EMPTY");
      } else {
        const record = undoLast(store, stack);
        console.log(`UNDO OK ${record.op} ${record.id}`);
      }
    } else {
      fail("UNKNOWN");
    }
  }
  return 0;
}

const source = fs.readFileSync(0, "utf8");
process.exitCode = run(source);
