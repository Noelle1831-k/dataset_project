// Indexed repository with cargo and archive aggregates.
function createRegistry(initialState) {
  let state = initialState;

  function bind(nextState) {
    state = nextState;
  }

  function find(id) {
    return state.finds.find((item) => item.id === id) || null;
  }

  function add(artifact) {
    state.finds.push(artifact);
    return artifact;
  }

  function collect(artifact) {
    artifact.collected = true;
    state.cargoCount += 1;
    state.cargoWeight += artifact.weight;
    state.cargoValue += artifact.value;
    return state.cargoCount;
  }

  function archive(record) {
    state.runs.push(record);
    return state.runs.length;
  }

  function counters() {
    return {
      finds: state.finds.length,
      runs: state.runs.length,
      dives: state.dives,
      cargoCount: state.cargoCount,
      cargoWeight: state.cargoWeight,
      cargoValue: state.cargoValue,
    };
  }

  return { bind, find, add, collect, archive, counters };
}

module.exports = { createRegistry };
