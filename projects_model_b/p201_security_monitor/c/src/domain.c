#include "common.h"

static int64_t dom_base(const char *proto) {
    if (strcmp(proto, "tcp") == 0) {
        return 20;
    }
    if (strcmp(proto, "udp") == 0) {
        return 12;
    }
    return 8;
}

static int dom_sensitive_port(int64_t port) {
    return port == 22 || port == 23 || port == 445 || port == 3389;
}

int64_t dom_score(const char *proto, int64_t bytes, int64_t port) {
    int64_t volume = (bytes / 1024) * 3;
    if (volume > 4000) {
        volume = 4000;
    }
    int64_t port_points = 0;
    if (port < 1024) {
        port_points = 30;
    } else if (port >= 49152) {
        port_points = 10;
    }
    int64_t service_points = dom_sensitive_port(port) ? 150 : 0;
    int64_t total = dom_base(proto) + volume + port_points + service_points;
    return total > 10000 ? 10000 : total;
}

Severity dom_severity(int64_t score) {
    if (score >= 3000) {
        return SEV_CRITICAL;
    }
    if (score >= 1500) {
        return SEV_HIGH;
    }
    if (score >= 600) {
        return SEV_MEDIUM;
    }
    return SEV_LOW;
}

const char *dom_severity_name(Severity level) {
    switch (level) {
        case SEV_CRITICAL:
            return "CRITICAL";
        case SEV_HIGH:
            return "HIGH";
        case SEV_MEDIUM:
            return "MEDIUM";
        default:
            return "LOW";
    }
}

int dom_alert(int64_t score) { return score >= 1500 ? 1 : 0; }

Flow dom_build(const char *id, const char *src, const char *dst, const char *proto,
               int64_t bytes, int64_t port) {
    Flow flow;
    memset(&flow, 0, sizeof flow);
    strcpy(flow.id, id);
    strcpy(flow.src, src);
    strcpy(flow.dst, dst);
    strcpy(flow.proto, proto);
    flow.bytes = bytes;
    flow.port = port;
    flow.score = dom_score(proto, bytes, port);
    flow.severity = dom_severity(flow.score);
    flow.alert = dom_alert(flow.score);
    return flow;
}

void dom_rescore(Flow *flow, int64_t bytes) {
    flow->bytes = bytes;
    flow->score = dom_score(flow->proto, bytes, flow->port);
    flow->severity = dom_severity(flow->score);
    flow->alert = dom_alert(flow->score);
}

void dom_render_ack(const char *action, const Flow *flow, char *out, size_t cap) {
    snprintf(out, cap, "OK %s id=%s bytes=%" PRId64 " score=%" PRId64 " severity=%s alert=%d",
             action, flow->id, flow->bytes, flow->score, dom_severity_name(flow->severity),
             flow->alert);
}
