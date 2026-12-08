// Predicate filtering, deterministic comparison, and top-K selection.
const SORT_KEYS = ["skill", "salary", "id"];

function compareId(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function filterStaff(employees, role) {
  if (role === undefined || role === null) {
    return employees.slice();
  }
  return employees.filter((employee) => employee.role === role);
}

function sortStaff(employees, sortKey) {
  const ordered = employees.slice();
  if (sortKey === "id") {
    return ordered.sort(compareId);
  }
  if (sortKey === "salary") {
    return ordered.sort((left, right) => {
      return (
        right.salary - left.salary ||
        right.skill - left.skill ||
        compareId(left, right)
      );
    });
  }
  return ordered.sort((left, right) => {
    return (
      right.skill - left.skill ||
      right.salary - left.salary ||
      compareId(left, right)
    );
  });
}

function leaderboard(employees, role, sortKey, top) {
  return sortStaff(filterStaff(employees, role), sortKey).slice(0, top);
}

module.exports = { SORT_KEYS, filterStaff, leaderboard, sortStaff };
