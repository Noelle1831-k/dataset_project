// Stateful company actions, production policy, and alert evaluation.
const domain = require("./domain");

class OperationError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createOperationEngine(journal) {
  const weights = { ENG: 2, OPS: 3, SALES: 4 };

  function capacity(employees) {
    let total = 30;
    for (const employee of employees) {
      total += weights[employee.role] * employee.skill;
    }
    return total;
  }

  function hire(state, registry, employee) {
    domain.ensureInitialized(state);
    if (registry.find(employee.id) !== undefined) {
      throw new OperationError("EXISTS");
    }
    if (registry.count() >= domain.MAX_STAFF) {
      throw new OperationError("LIMIT");
    }
    journal.record(state);
    registry.add(employee);
    return `OK HIRED ${domain.canonical(employee)} staff=${registry.count()}`;
  }

  function update(state, registry, id, skill, salary) {
    domain.ensureInitialized(state);
    const employee = registry.find(id);
    if (employee === undefined) {
      throw new OperationError("NOT_FOUND");
    }
    if (skill === undefined && salary === undefined) {
      throw new OperationError("ARG");
    }
    journal.record(state);
    if (skill !== undefined) employee.skill = skill;
    if (salary !== undefined) employee.salary = salary;
    return `OK UPDATED ${domain.canonical(employee)} staff=${registry.count()}`;
  }

  function remove(state, registry, id) {
    domain.ensureInitialized(state);
    if (registry.find(id) === undefined) {
      throw new OperationError("NOT_FOUND");
    }
    journal.record(state);
    registry.remove(id);
    return `OK REMOVED id=${id} staff=${registry.count()}`;
  }

  function step(state, registry, demand, price, marketing) {
    domain.ensureInitialized(state);
    journal.record(state);
    const cap = capacity(registry.all());
    const reach = demand + Math.floor(marketing / 25);
    let sold = Math.min(reach, cap);
    if (price > 50) {
      sold = Math.floor((sold * 50) / price);
    }
    const revenue = sold * price;
    const cost = registry.payroll() + marketing;
    state.capital += revenue - cost;
    state.totalRevenue += revenue;
    state.totalCost += cost;
    state.turn += 1;
    const lines = [
      `OK STEP turn=${state.turn} sold=${sold} revenue=${revenue} cost=${cost} capital=${state.capital}`,
    ];
    if (registry.count() === 0) lines.push("ALERT NO_STAFF");
    if (state.capital < 0) lines.push("ALERT LOW_CAPITAL");
    if (reach > cap && sold === cap) lines.push("ALERT CAPACITY_LIMIT");
    return lines;
  }

  return { capacity, hire, update, remove, step };
}

module.exports = { OperationError, createOperationEngine };
