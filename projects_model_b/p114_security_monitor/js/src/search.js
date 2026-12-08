const { KINDS, parseState, validToken } = require("./domain");
const { lexError, boundedInt, requireKeys } = require("./lexer");
const { formatNode } = require("./metrics");

const FILTER_KEYS = ["zone", "kind", "state", "minrisk", "maxrisk", "sort", "order", "limit"];

function parseFilter(pairs) {
    requireKeys(pairs, FILTER_KEYS, []);
    const query = { sort: "id", order: "asc", limit: 0 };
    if (Object.prototype.hasOwnProperty.call(pairs, "zone")) {
        if (!validToken(pairs.zone, 16)) {
            throw lexError("BAD_VALUE");
        }
        query.zone = pairs.zone;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "kind")) {
        const kind = pairs.kind.toUpperCase();
        if (!KINDS.includes(kind)) {
            throw lexError("BAD_VALUE");
        }
        query.kind = kind;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "state")) {
        query.state = parseState(pairs.state);
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "minrisk")) {
        query.minrisk = boundedInt(pairs.minrisk, "minrisk", 0, 1000);
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "maxrisk")) {
        query.maxrisk = boundedInt(pairs.maxrisk, "maxrisk", 0, 1000);
    }
    if ((query.minrisk === undefined ? 0 : query.minrisk) >
        (query.maxrisk === undefined ? 1000 : query.maxrisk)) {
        throw lexError("BAD_VALUE");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "sort")) {
        if (!["id", "risk", "zone"].includes(pairs.sort)) {
            throw lexError("BAD_VALUE");
        }
        query.sort = pairs.sort;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "order")) {
        if (!["asc", "desc"].includes(pairs.order)) {
            throw lexError("BAD_VALUE");
        }
        query.order = pairs.order;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "limit")) {
        query.limit = boundedInt(pairs.limit, "limit", 0, 1000);
    }
    return query;
}

function matches(node, query) {
    if (query.zone !== undefined && node.zone !== query.zone) {
        return false;
    }
    if (query.kind !== undefined && node.kind !== query.kind) {
        return false;
    }
    if (query.state !== undefined && node.state !== query.state) {
        return false;
    }
    if (node.risk < (query.minrisk === undefined ? 0 : query.minrisk) ||
        node.risk > (query.maxrisk === undefined ? 1000 : query.maxrisk)) {
        return false;
    }
    return true;
}

function compareNodes(left, right, field, order) {
    let a;
    let b;
    if (field === "risk") {
        a = left.risk;
        b = right.risk;
    } else if (field === "zone") {
        a = left.zone;
        b = right.zone;
    } else {
        a = left.id;
        b = right.id;
    }
    if (a !== b) {
        const value = a < b ? -1 : 1;
        return order === "asc" ? value : -value;
    }
    if (left.id === right.id) {
        return 0;
    }
    return left.id < right.id ? -1 : 1;
}

function sortNodes(nodes, field, order) {
    return nodes.slice().sort((left, right) => compareNodes(left, right, field, order));
}

function runFilter(registry, pairs) {
    const query = parseFilter(pairs);
    const found = registry.allNodes().filter((node) => matches(node, query));
    const ordered = sortNodes(found, query.sort, query.order);
    const shown = query.limit === 0 ? ordered : ordered.slice(0, query.limit);
    const lines = [`FILTER matched=${ordered.length} shown=${shown.length}`];
    return lines.concat(shown.map((node) => formatNode(node)));
}

module.exports = { parseFilter, matches, compareNodes, sortNodes, runFilter };
