#include "common.h"

const char *dom_status_for(int64_t threat) {
    if (threat <= 24) return "active";
    if (threat <= 59) return "alert";
    return "critical";
}

static void copy_name(char *dst, size_t capacity, const char *src) {
    snprintf(dst, capacity, "%s", src);
}

void dom_build_agent(Agent *agent, int64_t id, const char *call, const char *role,
                     const char *zone, int64_t threat, int64_t ammo, int64_t medkits) {
    memset(agent, 0, sizeof(*agent));
    agent->id = id;
    copy_name(agent->call, sizeof(agent->call), call);
    copy_name(agent->role, sizeof(agent->role), role);
    copy_name(agent->zone, sizeof(agent->zone), zone);
    copy_name(agent->status, sizeof(agent->status), dom_status_for(threat));
    agent->threat = threat;
    agent->ammo = ammo;
    agent->medkits = medkits;
}

void dom_apply_threat(Agent *agent, int64_t drop) {
    agent->threat -= drop;
    if (agent->threat < 0) agent->threat = 0;
    copy_name(agent->status, sizeof(agent->status), dom_status_for(agent->threat));
}

void dom_agent_line(const Agent *agent, char *out, size_t capacity) {
    snprintf(out, capacity,
             "AGENT id=%" PRId64 " call=%s role=%s zone=%s status=%s threat=%" PRId64
             " ammo=%" PRId64 " medkits=%" PRId64 " score=%" PRId64 " kills=%" PRId64
             " shots=%" PRId64 " engagements=%" PRId64,
             agent->id, agent->call, agent->role, agent->zone, agent->status,
             agent->threat, agent->ammo, agent->medkits, agent->score,
             agent->kills, agent->shots, agent->engagements);
}

void dom_rank_line(int rank, const Agent *agent, char *out, size_t capacity) {
    snprintf(out, capacity,
             "RANK rank=%d id=%" PRId64 " call=%s role=%s status=%s score=%" PRId64
             " kills=%" PRId64 " shots=%" PRId64,
             rank, agent->id, agent->call, agent->role, agent->status,
             agent->score, agent->kills, agent->shots);
}
