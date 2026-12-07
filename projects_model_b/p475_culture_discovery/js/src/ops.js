"use strict";
const {
    FEATURED_THRESHOLD,
    LANDMARK_THRESHOLD,
    buildItem,
    reviseItem,
} = require("./domain");
const { createJournal } = require("./journal");
const { LexError, parseSlug, parseIntStrict } = require("./lexer");
const { createRegistry } = require("./registry");

function scoreTier(score) {
    if (score >= LANDMARK_THRESHOLD) {
        return "landmark";
    }
    if (score >= FEATURED_THRESHOLD) {
        return "featured";
    }
    return "emerging";
}

function createOperationEngine() {
    const registry = createRegistry();
    const journal = createJournal(registry.snapshot());

    function commit() {
        return journal.record(registry.snapshot());
    }

    function register(fields) {
        try {
            const item = buildItem(fields);
            if (registry.get(item.ident) !== undefined) {
                return { ok: false, code: "CONFLICT" };
            }
            registry.add(item);
            const version = commit();
            return {
                ok: true,
                message: `OK REGISTER id=${item.ident} version=${version} tier=${scoreTier(item.score)}`,
            };
        } catch (error) {
            if (error instanceof LexError) {
                return { ok: false, code: "BAD_ARG" };
            }
            throw error;
        }
    }

    function update(fields) {
        try {
            if (!Object.prototype.hasOwnProperty.call(fields, "id")) {
                return { ok: false, code: "BAD_ARG" };
            }
            const ident = parseSlug(fields.id);
            const old = registry.get(ident);
            if (old === undefined) {
                return { ok: false, code: "NOT_FOUND" };
            }
            const item = reviseItem(old, fields);
            registry.replace(item);
            const version = commit();
            return {
                ok: true,
                message: `OK UPDATE id=${item.ident} version=${version} tier=${scoreTier(item.score)}`,
            };
        } catch (error) {
            if (error instanceof LexError) {
                return { ok: false, code: "BAD_ARG" };
            }
            throw error;
        }
    }

    function remove(fields) {
        try {
            const keys = Object.keys(fields);
            if (keys.length !== 1 || keys[0] !== "id") {
                return { ok: false, code: "BAD_ARG" };
            }
            const ident = parseSlug(fields.id);
            if (!registry.remove(ident)) {
                return { ok: false, code: "NOT_FOUND" };
            }
            const version = commit();
            return { ok: true, message: `OK REMOVE id=${ident} version=${version}` };
        } catch (error) {
            if (error instanceof LexError) {
                return { ok: false, code: "BAD_ARG" };
            }
            throw error;
        }
    }

    function rollback(fields) {
        try {
            const keys = Object.keys(fields);
            if (keys.length !== 1 || keys[0] !== "version") {
                return { ok: false, code: "BAD_ARG" };
            }
            const target = parseIntStrict(fields.version, 0);
            const previous = journal.current();
            if (!journal.contains(target)) {
                return { ok: false, code: "RANGE" };
            }
            registry.restore(journal.replay(target));
            const version = commit();
            return {
                ok: true,
                message: `OK ROLLBACK from=${previous} target=${target} version=${version}`,
            };
        } catch (error) {
            if (error instanceof LexError) {
                return { ok: false, code: "BAD_ARG" };
            }
            throw error;
        }
    }

    return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine, scoreTier };
