// Company state, immutable snapshots, and employee invariants.
const lex = require("./lexer");

const ROLES = ["ENG", "SALES", "OPS"];
const MAX_STAFF = 96;

function createState() {
  return {
    capital: 0,
    turn: 0,
    initialized: false,
    totalRevenue: 0,
    totalCost: 0,
    employees: {},
  };
}

function resetState(state, capital) {
  state.capital = capital;
  state.turn = 0;
  state.initialized = true;
  state.totalRevenue = 0;
  state.totalCost = 0;
  for (const key of Object.keys(state.employees)) {
    delete state.employees[key];
  }
}

function snapshotState(state) {
  const employees = {};
  for (const [key, employee] of Object.entries(state.employees)) {
    employees[key] = { ...employee };
  }
  return {
    capital: state.capital,
    turn: state.turn,
    initialized: state.initialized,
    totalRevenue: state.totalRevenue,
    totalCost: state.totalCost,
    employees,
  };
}

function ensureInitialized(state) {
  if (!state.initialized) {
    throw new lex.ProtocolError("UNINIT");
  }
}

function createEmployee(idText, roleText, skillText, salaryText) {
  const id = lex.parseId(idText);
  const role = lex.parseChoice(roleText, ROLES);
  const skill = lex.parseInteger(skillText, 0, 100);
  const salary = lex.parseInteger(salaryText, 0, 100000);
  return { id, role, skill, salary };
}

function canonical(employee) {
  return `id=${employee.id} role=${employee.role} skill=${employee.skill} salary=${employee.salary}`;
}

function validateCapital(text) {
  return lex.parseInteger(text, 0, 1000000000);
}

module.exports = {
  ROLES,
  MAX_STAFF,
  canonical,
  createEmployee,
  createState,
  ensureInitialized,
  resetState,
  snapshotState,
  validateCapital,
};
