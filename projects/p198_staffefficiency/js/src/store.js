class Employee {
  constructor(id, role, skill, wage) {
    this.id = id;
    this.role = role;
    this.skill = skill;
    this.perf = 50;
    this.wage = wage;
    this.trainings = 0;
    this.completed = 0;
    this.task = "-";
    this.priority = 0;
    this.effort = 0;
  }

  clone() {
    const copy = new Employee(this.id, this.role, this.skill, this.wage);
    copy.perf = this.perf;
    copy.trainings = this.trainings;
    copy.completed = this.completed;
    copy.task = this.task;
    copy.priority = this.priority;
    copy.effort = this.effort;
    return copy;
  }
}

function createState(budget, capacity) {
  return {
    budget,
    capacity,
    step: 0,
    employees: [],
    history: [],
    initialized: true,
  };
}

function findEmployee(state, empId) {
  for (const emp of state.employees) {
    if (emp.id === empId) {
      return emp;
    }
  }
  return null;
}

function removeEmployee(state, empId) {
  for (let index = 0; index < state.employees.length; index += 1) {
    const emp = state.employees[index];
    if (emp.id === empId) {
      state.employees.splice(index, 1);
      return emp;
    }
  }
  return null;
}

function sortedEmployees(state) {
  const ordered = [];
  for (const emp of state.employees) {
    ordered.push(emp);
  }
  ordered.sort((left, right) => left.id - right.id);
  return ordered;
}

function totalWage(state) {
  let total = 0;
  for (const emp of state.employees) {
    total += emp.wage;
  }
  return total;
}

function activeTasks(state) {
  let count = 0;
  for (const emp of state.employees) {
    if (emp.task !== "-") {
      count += 1;
    }
  }
  return count;
}

module.exports = {
  Employee,
  createState,
  findEmployee,
  removeEmployee,
  sortedEmployees,
  totalWage,
  activeTasks,
};
module.exports.default = module.exports;
