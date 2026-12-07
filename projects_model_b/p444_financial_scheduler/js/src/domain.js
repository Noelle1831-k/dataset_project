"use strict";
// Domain entities, symbolic enumerations and invariant validation.

const KIND_INCOME = "income";
const KIND_EXPENSE = "expense";
const KINDS = [KIND_INCOME, KIND_EXPENSE];
const CYCLE_MONTHLY = "monthly";
const CYCLE_ONCE = "once";
const CYCLES = [CYCLE_MONTHLY, CYCLE_ONCE];
const STATUS_ACTIVE = "active";
const STATUS_SUSPENDED = "suspended";
const STATUSES = [STATUS_ACTIVE, STATUS_SUSPENDED];
const AMOUNT_MIN = 1;
const AMOUNT_MAX = 100000000;
const DAY_MIN = 1;
const DAY_MAX = 31;
const MONTH_MAX = 12;
const FIELDS = ["name", "amount", "day", "cycle", "month", "status"];
const REQUIRED = ["id", "kind", "name", "amount", "day", "cycle"];
const OPTIONAL = ["month", "status"];

function checkFields(kind, name, amount, day, cycle, month, status) {
  if (!KINDS.includes(kind) || !CYCLES.includes(cycle) || !STATUSES.includes(status)) {
    return "E_ARG";
  }
  if (typeof name !== "string" || !name) return "E_ARG";
  if (amount < AMOUNT_MIN || amount > AMOUNT_MAX) return "E_RANGE";
  if (day < DAY_MIN || day > DAY_MAX) return "E_RANGE";
  if (cycle === CYCLE_MONTHLY && month !== 0) return "E_RANGE";
  if (cycle === CYCLE_ONCE && (month < 1 || month > MONTH_MAX)) return "E_RANGE";
  return "OK";
}

function buildEntry(values) {
  const code = checkFields(values.kind, values.name, values.amount, values.day,
    values.cycle, values.month, values.status);
  if (code !== "OK") return { code, entry: null };
  const entry = {
    entryId: values.id,
    kind: values.kind,
    name: values.name,
    amount: values.amount,
    day: values.day,
    cycle: values.cycle,
    month: values.month,
    status: values.status,
  };
  return { code: "OK", entry };
}

function applyPatch(entry, field, value) {
  if (!FIELDS.includes(field)) return { code: "E_ARG", entry: null };
  const patched = copyEntry(entry);
  patched[field] = value;
  const code = checkFields(patched.kind, patched.name, patched.amount, patched.day,
    patched.cycle, patched.month, patched.status);
  if (code !== "OK") return { code, entry: null };
  return { code: "OK", entry: patched };
}

function inMonthScope(entry, month) {
  if (entry.cycle === CYCLE_MONTHLY) return true;
  return entry.month === month;
}

function renderEntry(entry) {
  return "id=" + entry.entryId + " kind=" + entry.kind + " name=" + entry.name +
    " amount=" + entry.amount + " day=" + entry.day + " cycle=" + entry.cycle +
    " month=" + entry.month + " status=" + entry.status;
}

function copyEntry(entry) {
  return {
    entryId: entry.entryId,
    kind: entry.kind,
    name: entry.name,
    amount: entry.amount,
    day: entry.day,
    cycle: entry.cycle,
    month: entry.month,
    status: entry.status,
  };
}

module.exports = {
  KIND_INCOME, KIND_EXPENSE, KINDS, CYCLE_MONTHLY, CYCLE_ONCE, CYCLES,
  STATUS_ACTIVE, STATUS_SUSPENDED, STATUSES, AMOUNT_MIN, AMOUNT_MAX,
  DAY_MIN, DAY_MAX, MONTH_MAX, FIELDS, REQUIRED, OPTIONAL,
  checkFields, buildEntry, applyPatch, inMonthScope, renderEntry, copyEntry,
};
