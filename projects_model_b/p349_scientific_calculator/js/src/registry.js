// Closure-based repositories for variables and immutable calculation records.
function createRegistry() {
  const variables = new Map();
  const calculations = new Map();
  let revision = 0;
  let setCount = 0;
  let evalCount = 0;

  function setVariable(name, value) {
    variables.set(name, { name, value });
    setCount += 1;
    revision += 1;
  }

  function getVariable(name) {
    return variables.get(name);
  }

  function addCalculation(calc) {
    calculations.set(calc.calcId, { ...calc });
    evalCount += 1;
    revision += 1;
  }

  function getCalculation(calcId) {
    return calculations.get(calcId);
  }

  function allCalculations() {
    return Array.from(calculations.values());
  }

  function exportState() {
    return {
      variables: Array.from(variables.values()).map((item) => ({ ...item })),
      calculations: allCalculations().map((item) => ({ ...item })),
      revision, setCount, evalCount,
    };
  }

  function importState(state) {
    variables.clear();
    state.variables.forEach((item) => variables.set(item.name, { ...item }));
    calculations.clear();
    state.calculations.forEach((item) => calculations.set(item.calcId, { ...item }));
    revision = state.revision;
    setCount = state.setCount;
    evalCount = state.evalCount;
  }

  return {
    setVariable, getVariable, addCalculation, getCalculation, allCalculations,
    exportState, importState,
    get revision() { return revision; },
    get evalCount() { return evalCount; },
  };
}

module.exports = { createRegistry };
