"use strict";

const { MAX_POINTS, buildDataset, cloneDataset } = require("./domain");
const { createJournal } = require("./journal");
const { LexError, decodeId, decodeInt, decodeValues } = require("./lexer");
const { createRegistry } = require("./registry");

function checkKeys(args, allowed) {
    for (const key of Object.keys(args)) {
        if (!allowed.includes(key)) throw new LexError("SYNTAX");
    }
}

function requireKeys(args, required) {
    for (const key of required) {
        if (!Object.prototype.hasOwnProperty.call(args, key)) {
            throw new LexError("BAD_ARG");
        }
    }
}

function createOperationEngine() {
    const registry = createRegistry();
    const journal = createJournal();

    function register(args) {
        try {
            checkKeys(args, ["id", "name", "values", "sensitivity"]);
            requireKeys(args, ["id", "name", "values"]);
            const ident = decodeId(args.id);
            const name = decodeId(args.name);
            const values = decodeValues(args.values);
            const sensitivity = decodeInt(args.sensitivity || "50", 1, 100);
            if (registry.contains(ident)) return ["ERR DUPLICATE"];
            const dataset = buildDataset(ident, name, values, sensitivity);
            registry.put(dataset);
            journal.recordCreate(ident);
            return [`OK REGISTER id=${ident} n=${values.length}`];
        } catch (error) {
            return ["ERR BAD_ARG"];
        }
    }

    function update(args) {
        try {
            checkKeys(args, ["id", "add"]);
            requireKeys(args, ["id", "add"]);
            const ident = decodeId(args.id);
            const value = decodeInt(args.add, 0, 1000000);
            const dataset = registry.get(ident);
            if (dataset === null) return ["ERR NOT_FOUND"];
            if (dataset.values.length >= MAX_POINTS) return ["ERR BAD_ARG"];
            journal.recordUpdate(dataset);
            dataset.values.push(value);
            return [`OK UPDATE id=${ident} n=${dataset.values.length}`];
        } catch (error) {
            return ["ERR BAD_ARG"];
        }
    }

    function remove(args) {
        try {
            checkKeys(args, ["id"]);
            requireKeys(args, ["id"]);
            const ident = decodeId(args.id);
            const dataset = registry.get(ident);
            if (dataset === null) return ["ERR NOT_FOUND"];
            journal.recordRemove(cloneDataset(dataset));
            registry.remove(ident);
            return [`OK REMOVE id=${ident}`];
        } catch (error) {
            return ["ERR BAD_ARG"];
        }
    }

    function rollback(args) {
        let steps;
        try {
            checkKeys(args, ["steps"]);
            requireKeys(args, ["steps"]);
            steps = decodeInt(args.steps, 1, 64);
        } catch (error) {
            return ["ERR BAD_ARG"];
        }
        if (steps > journal.count()) return ["ERR EMPTY"];
        const restored = journal.rollback(registry, steps);
        return [`OK ROLLBACK steps=${steps} restored=${restored}`];
    }

    return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine, checkKeys, requireKeys };
