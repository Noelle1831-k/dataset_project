const { lexError, boundedInt, requireKeys } = require("./lexer");

const KINDS = ["EDGE", "CORE", "DB", "IOT", "USER"];
const STATES = ["OPEN", "ACKED", "SUPPRESSED"];
const REGISTER_KEYS = ["id", "ip", "zone", "kind", "risk"];

function validToken(text, limit = 32) {
    return typeof text === "string" && text.length >= 1 && text.length <= limit &&
        /^[A-Za-z0-9_-]+$/.test(text);
}

function validIpv4(text) {
    const parts = text.split(".");
    if (parts.length !== 4) {
        return false;
    }
    return parts.every((part) => /^\d+$/.test(part) &&
        (part.length === 1 || part[0] !== "0") && Number(part) <= 255);
}

function severity(risk, state) {
    if (state === "SUPPRESSED" || risk < 750) {
        return "NONE";
    }
    return risk >= 900 ? "CRITICAL" : "HIGH";
}

function parseState(raw) {
    const state = raw.toUpperCase();
    if (!STATES.includes(state)) {
        throw lexError("BAD_VALUE");
    }
    return state;
}

function buildNode(pairs) {
    requireKeys(pairs, REGISTER_KEYS, REGISTER_KEYS);
    if (!validToken(pairs.id)) {
        throw lexError("BAD_VALUE");
    }
    if (!validToken(pairs.zone, 16) || !validIpv4(pairs.ip)) {
        throw lexError("BAD_VALUE");
    }
    const kind = pairs.kind.toUpperCase();
    if (!KINDS.includes(kind)) {
        throw lexError("BAD_VALUE");
    }
    return { id: pairs.id, ip: pairs.ip, zone: pairs.zone, kind,
        risk: boundedInt(pairs.risk, "risk", 0, 1000), state: "OPEN" };
}

function nodeCopy(node) {
    return { id: node.id, ip: node.ip, zone: node.zone,
        kind: node.kind, risk: node.risk, state: node.state };
}

module.exports = { KINDS, STATES, validToken, validIpv4, severity, parseState, buildNode, nodeCopy };
