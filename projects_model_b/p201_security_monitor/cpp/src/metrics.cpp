#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::medianBytes(const vector<i64> &sortedValues) {
    i64 total = static_cast<i64>(sortedValues.size());
    if (total == 0) {
        return 0;
    }
    i64 middle = total / 2;
    if (total % 2 == 1) {
        return sortedValues[static_cast<size_t>(middle)];
    }
    return (sortedValues[static_cast<size_t>(middle - 1)] +
            sortedValues[static_cast<size_t>(middle)]) / 2;
}

i64 engine::percentile(const vector<i64> &sortedValues, int rankPercent) {
    i64 total = static_cast<i64>(sortedValues.size());
    if (total == 0) {
        return 0;
    }
    i64 rank = (static_cast<i64>(rankPercent) * total + 99) / 100;
    i64 index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > total - 1) {
        index = total - 1;
    }
    return sortedValues[static_cast<size_t>(index)];
}

Stats engine::computeStats(const vector<Flow> &flows) {
    Stats stats;
    stats.flows = static_cast<i64>(flows.size());
    vector<i64> values;
    for (const Flow &flow : flows) {
        values.push_back(flow.bytes);
        stats.bytesTotal += flow.bytes;
        stats.alerts += flow.alert;
        stats.severity[severityIndex(flow.severity)] += 1;
        if (flow.proto == "icmp") {
            stats.protos[0] += 1;
        } else if (flow.proto == "tcp") {
            stats.protos[1] += 1;
        } else {
            stats.protos[2] += 1;
        }
    }
    sort(values.begin(), values.end());
    if (stats.flows > 0) {
        stats.bytesMean = stats.bytesTotal / stats.flows;
    }
    stats.bytesMedian = medianBytes(values);
    stats.bytesP95 = percentile(values, 95);
    return stats;
}

string engine::renderFlow(const Flow &flow) {
    ostringstream out;
    out << "FLOW id=" << flow.id << " src=" << flow.src << " dst=" << flow.dst
        << " proto=" << flow.proto << " bytes=" << flow.bytes << " port=" << flow.port
        << " score=" << flow.score << " severity=" << severityName(flow.severity);
    return out.str();
}

string engine::renderRank(int position, const Flow &flow) {
    ostringstream out;
    out << "RANK pos=" << position << " id=" << flow.id << " score=" << flow.score
        << " severity=" << severityName(flow.severity);
    return out.str();
}

string engine::renderReport(const Stats &stats) {
    ostringstream out;
    out << "REPORT flows=" << stats.flows << " alerts=" << stats.alerts
        << " bytes_total=" << stats.bytesTotal << " bytes_mean=" << stats.bytesMean
        << " bytes_median=" << stats.bytesMedian << " bytes_p95=" << stats.bytesP95
        << " severity=CRITICAL:" << stats.severity[0] << ",HIGH:" << stats.severity[1]
        << ",MEDIUM:" << stats.severity[2] << ",LOW:" << stats.severity[3]
        << " protos=icmp:" << stats.protos[0] << ",tcp:" << stats.protos[1]
        << ",udp:" << stats.protos[2];
    return out.str();
}
