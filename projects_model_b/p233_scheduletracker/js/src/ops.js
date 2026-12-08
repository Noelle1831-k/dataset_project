// Stateful mutation operations with validation and checkpoint coupling.
const lexer = require("./lexer");
const domain = require("./domain");

function decodeNumber(token, validator) {
  const value = lexer.parseInteger(token);
  if (value === undefined) {
    return { value: undefined, error: "ERR ARG" };
  }
  if (!validator(value)) {
    return { value: undefined, error: "ERR RANGE" };
  }
  return { value, error: null };
}

function register(registry, journal, args) {
  if (args.length !== 5) {
    return { lines: ["ERR SYNTAX"] };
  }
  const taskId = decodeNumber(args[0], lexer.validId);
  if (taskId.error) return { lines: [taskId.error] };
  if (!lexer.validName(args[1])) return { lines: ["ERR ARG"] };
  const start = decodeNumber(args[2], lexer.validStart);
  if (start.error) return { lines: [start.error] };
  const duration = decodeNumber(args[3], lexer.validDuration);
  if (duration.error) return { lines: [duration.error] };
  const priority = decodeNumber(args[4], lexer.validPriority);
  if (priority.error) return { lines: [priority.error] };
  if (registry.contains(taskId.value)) return { lines: ["ERR DUP"] };
  journal.record(registry);
  registry.add(domain.createTask(taskId.value, args[1], start.value, duration.value, priority.value));
  return { lines: [`OK REGISTER ${taskId.value} ${start.value} ${duration.value} ${priority.value}`] };
}

function update(registry, journal, args) {
  if (args.length !== 4) return { lines: ["ERR SYNTAX"] };
  const taskId = decodeNumber(args[0], lexer.validId);
  if (taskId.error) return { lines: [taskId.error] };
  const start = decodeNumber(args[1], lexer.validStart);
  if (start.error) return { lines: [start.error] };
  const duration = decodeNumber(args[2], lexer.validDuration);
  if (duration.error) return { lines: [duration.error] };
  const priority = decodeNumber(args[3], lexer.validPriority);
  if (priority.error) return { lines: [priority.error] };
  const previous = registry.get(taskId.value);
  if (previous === undefined) return { lines: ["ERR NOTFOUND"] };
  journal.record(registry);
  registry.replace(domain.buildUpdate(previous, start.value, duration.value, priority.value));
  return { lines: [`OK UPDATE ${taskId.value} ${start.value} ${duration.value} ${priority.value}`] };
}

function remove(registry, journal, args) {
  if (args.length !== 1) return { lines: ["ERR SYNTAX"] };
  const taskId = decodeNumber(args[0], lexer.validId);
  if (taskId.error) return { lines: [taskId.error] };
  if (!registry.contains(taskId.value)) return { lines: ["ERR NOTFOUND"] };
  journal.record(registry);
  registry.remove(taskId.value);
  return { lines: [`OK REMOVE ${taskId.value} ${registry.count()}`] };
}

function rollback(registry, journal, args) {
  if (args.length !== 1) return { lines: ["ERR SYNTAX"] };
  const steps = decodeNumber(args[0], lexer.validSteps);
  if (steps.error) return { lines: [steps.error] };
  const applied = journal.rollback(registry, steps.value);
  return { lines: [`OK ROLLBACK ${applied} ${registry.count()}`] };
}

module.exports = { register, update, remove, rollback, decodeNumber };
