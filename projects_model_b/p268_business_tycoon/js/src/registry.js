// Id-indexed repository factory and aggregate employee counters.
const ROLES = ["ENG", "SALES", "OPS"];

function createRegistry(backing) {
  const items = backing || {};

  function find(id) {
    return items[id];
  }

  function add(employee) {
    if (Object.prototype.hasOwnProperty.call(items, employee.id)) {
      return false;
    }
    items[employee.id] = employee;
    return true;
  }

  function remove(id) {
    if (!Object.prototype.hasOwnProperty.call(items, id)) {
      return undefined;
    }
    const employee = items[id];
    delete items[id];
    return employee;
  }

  function all() {
    return Object.values(items).sort((left, right) => {
      if (left.id < right.id) return -1;
      if (left.id > right.id) return 1;
      return 0;
    });
  }

  function count() {
    return Object.keys(items).length;
  }

  function roleCount(role) {
    let total = 0;
    for (const employee of Object.values(items)) {
      if (employee.role === role) total += 1;
    }
    return total;
  }

  function payroll() {
    let total = 0;
    for (const employee of Object.values(items)) {
      total += employee.salary;
    }
    return total;
  }

  function roleCounts() {
    const counts = {};
    for (const role of ROLES) counts[role] = roleCount(role);
    return counts;
  }

  return { find, add, remove, all, count, roleCount, payroll, roleCounts };
}

module.exports = { createRegistry };
