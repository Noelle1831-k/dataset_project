const { severity } = require("./domain");

function formatNode(node, revision) {
    let line = `NODE id=${node.id} ip=${node.ip} zone=${node.zone} kind=${node.kind} ` +
        `risk=${node.risk} state=${node.state} alert=${severity(node.risk, node.state)}`;
    if (revision !== undefined) {
        line += ` rev=${revision}`;
    }
    return line;
}

function median(values) {
    if (values.length === 0) {
        return 0;
    }
    const middle = Math.floor(values.length / 2);
    if (values.length % 2 === 1) {
        return values[middle];
    }
    return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function percentile90(values) {
    if (values.length === 0) {
        return 0;
    }
    const index = Math.floor((90 * values.length + 99) / 100) - 1;
    return values[index];
}

function buildReport(nodes, revision) {
    const active = nodes.filter((node) => node.state !== "SUPPRESSED");
    const values = active.map((node) => node.risk).sort((a, b) => a - b);
    const critical = active.filter((node) => node.risk >= 900).length;
    const high = active.filter((node) => node.risk >= 750 && node.risk < 900).length;
    const total = values.reduce((accumulator, value) => accumulator + value, 0);
    const mean = values.length === 0 ? 0 : Math.floor(total / values.length);
    const low = values.length === 0 ? 0 : values[0];
    const highValue = values.length === 0 ? 0 : values[values.length - 1];
    return `REPORT nodes=${nodes.length} active=${active.length} ` +
        `suppressed=${nodes.length - active.length} critical=${critical} high=${high} ` +
        `mean=${mean} median=${median(values)} p90=${percentile90(values)} ` +
        `min=${low} max=${highValue} rev=${revision}`;
}

module.exports = { formatNode, median, percentile90, buildReport };
