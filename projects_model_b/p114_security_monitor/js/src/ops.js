const { severity, buildNode, parseState } = require("./domain");
const { lexError, boundedInt, requireKeys } = require("./lexer");

function createEngine(registry, journal) {
    function commit() {
        journal.commit(registry.snapshot());
    }

    function alertLines(node) {
        const level = severity(node.risk, node.state);
        return level === "NONE" ? [] :
            [`ALERT id=${node.id} level=${level} risk=${node.risk}`];
    }

    function register(pairs) {
        const node = buildNode(pairs);
        if (registry.get(node.id) !== undefined) {
            return ["ERR EXISTS"];
        }
        registry.add(node);
        commit();
        const lines = [`OK registered id=${node.id} rev=${journal.getVersion()}`];
        return lines.concat(alertLines(node));
    }

    function update(pairs) {
        requireKeys(pairs, ["id", "risk", "state"], ["id"]);
        if (Object.keys(pairs).length === 1) {
            throw lexError("BAD_ARG");
        }
        const node = registry.get(pairs.id);
        if (node === undefined) {
            return ["ERR NOT_FOUND"];
        }
        if (Object.prototype.hasOwnProperty.call(pairs, "risk")) {
            node.risk = boundedInt(pairs.risk, "risk", 0, 1000);
        }
        if (Object.prototype.hasOwnProperty.call(pairs, "state")) {
            node.state = parseState(pairs.state);
        }
        commit();
        const lines = [`OK updated id=${node.id} risk=${node.risk} state=${node.state} rev=${journal.getVersion()}`];
        return lines.concat(alertLines(node));
    }

    function remove(pairs) {
        requireKeys(pairs, ["id"], ["id"]);
        const node = registry.get(pairs.id);
        if (node === undefined) {
            return ["ERR NOT_FOUND"];
        }
        registry.remove(node.id);
        commit();
        return [`OK removed id=${node.id} rev=${journal.getVersion()}`];
    }

    function rollback(pairs) {
        requireKeys(pairs, ["rev"], ["rev"]);
        const target = boundedInt(pairs.rev, "rev", 0, 1000000000);
        const state = journal.rollback(target);
        registry.restore(state);
        return [`OK rollback rev=${target} nodes=${registry.count()}`];
    }

    return { register, update, remove, rollback };
}

module.exports = { createEngine };
