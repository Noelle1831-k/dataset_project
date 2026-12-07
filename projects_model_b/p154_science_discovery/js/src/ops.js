"use strict";

const domain = require("./domain");

function createOperations(registry, journal) {
    function register(ident, field, tier) {
        if (registry.get(ident) !== undefined) return { code: "DUP", line: null };
        const experiment = domain.createExperiment(ident, field, tier);
        if (!registry.add(experiment)) return { code: "LIMIT", line: null };
        return { code: null, line: `OK REGISTER ${ident}` };
    }

    function run(ident, samples) {
        const experiment = registry.get(ident);
        if (experiment === undefined) return { code: "NOTFOUND", line: null };
        if (experiment.status === domain.STATUS_REMOVED || experiment.status === domain.STATUS_VERIFIED) {
            return { code: "STATE", line: null };
        }
        if (experiment.runs >= domain.RUN_CAP || experiment.samples + samples > domain.SAMPLE_CAP) {
            return { code: "LIMIT", line: null };
        }
        if (!journal.record(experiment)) return { code: "LIMIT", line: null };
        const gain = domain.applyRun(experiment, samples);
        const state = domain.statusName(experiment.status);
        return { code: null, line: `OK RUN ${ident} gain=${gain} score=${experiment.score} status=${state}` };
    }

    function update(ident, tier) {
        const experiment = registry.get(ident);
        if (experiment === undefined) return { code: "NOTFOUND", line: null };
        if (experiment.status === domain.STATUS_REMOVED || experiment.status === domain.STATUS_VERIFIED) {
            return { code: "STATE", line: null };
        }
        if (experiment.tier === tier) return { code: "NOOP", line: null };
        if (!journal.record(experiment)) return { code: "LIMIT", line: null };
        experiment.tier = tier;
        experiment.revision += 1;
        return { code: null, line: `OK UPDATE ${ident} tier=${tier} rev=${experiment.revision}` };
    }

    function remove(ident) {
        const experiment = registry.get(ident);
        if (experiment === undefined) return { code: "NOTFOUND", line: null };
        if (experiment.status === domain.STATUS_REMOVED) return { code: "STATE", line: null };
        if (!journal.record(experiment)) return { code: "LIMIT", line: null };
        experiment.status = domain.STATUS_REMOVED;
        experiment.revision += 1;
        return { code: null, line: `OK REMOVE ${ident} rev=${experiment.revision}` };
    }

    function rollback(ident) {
        if (registry.get(ident) === undefined) return { code: "NOTFOUND", line: null };
        const restored = journal.restore(ident);
        if (restored === undefined) return { code: "EMPTY", line: null };
        registry.put(restored);
        return {
            code: null,
            line: `OK ROLLBACK ${ident} rev=${restored.revision} status=${domain.statusName(restored.status)}`,
        };
    }

    return { register, run, update, remove, rollback };
}

module.exports = { createOperations };
