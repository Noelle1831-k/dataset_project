#include "common.hpp"

namespace engine {
using namespace std;

string status_for_threat(i64 threat) {
    if (threat <= 24) return "active";
    if (threat <= 59) return "alert";
    return "critical";
}

Agent build_agent(i64 id, const string &call, const string &role,
                  const string &zone, i64 threat, i64 ammo, i64 medkits) {
    Agent agent;
    agent.id = id;
    agent.call = call;
    agent.role = role;
    agent.zone = zone;
    agent.status = status_for_threat(threat);
    agent.threat = threat;
    agent.ammo = ammo;
    agent.medkits = medkits;
    return agent;
}

void apply_threat(Agent &agent, i64 drop) {
    agent.threat = max<i64>(0, agent.threat - drop);
    agent.status = status_for_threat(agent.threat);
}

string agent_line(const Agent &agent) {
    ostringstream out;
    out << "AGENT id=" << agent.id << " call=" << agent.call << " role=" << agent.role
        << " zone=" << agent.zone << " status=" << agent.status << " threat=" << agent.threat
        << " ammo=" << agent.ammo << " medkits=" << agent.medkits << " score=" << agent.score
        << " kills=" << agent.kills << " shots=" << agent.shots
        << " engagements=" << agent.engagements;
    return out.str();
}

string rank_line(i64 rank, const Agent &agent) {
    ostringstream out;
    out << "RANK rank=" << rank << " id=" << agent.id << " call=" << agent.call
        << " role=" << agent.role << " status=" << agent.status << " score=" << agent.score
        << " kills=" << agent.kills << " shots=" << agent.shots;
    return out.str();
}
} // namespace engine
