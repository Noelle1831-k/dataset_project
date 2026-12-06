"use strict";

const { parseIntCode, validKind } = require("./parser");
const { score } = require("./ranking");

// Ordered scan honouring both the kind predicate and the income floor.
function select(state, kind, minIncome) {
  const selected = [];
  for (let index = 0; index < state.structures.length; index += 1) {
    const structure = state.structures[index];
    if (kind !== "ALL" && structure.kind !== kind) {
      continue;
    }
    if (structure.income < minIncome) {
      continue;
    }
    selected.push(structure);
  }
  return selected;
}

function incomeTotal(state, kind) {
  let total = 0;
  for (let index = 0; index < state.structures.length; index += 1) {
    const structure = state.structures[index];
    if (kind !== "ALL" && structure.kind !== kind) {
      continue;
    }
    total += structure.income;
  }
  return total;
}

function buildRow(structure, turn) {
  return "ROW " + structure.sid + " " + structure.kind + " " +
    structure.income + " " + score(structure, turn);
}

function parseFilter(args) {
  if (args.length !== 2) {
    return { kind: "ALL", floor: 0, code: "ERR ARGS" };
  }
  const kind = args[0];
  if (kind !== "ALL" && !validKind(kind)) {
    return { kind: "ALL", floor: 0, code: "ERR RANGE" };
  }
  const parsed = parseIntCode(args[1], 0, 1000000);
  if (parsed.code !== "") {
    return { kind: "ALL", floor: 0, code: parsed.code };
  }
  return { kind, floor: parsed.value, code: "" };
}

module.exports = { select, incomeTotal, buildRow, parseFilter };
