#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::summaryLines(const Engine &engine) {
    const vector<QuestRow> quests = engine.repo.questRows();
    const StatusCounts counts = engine.repo.statusCounts();
    vector<i64> pcts;
    for (const QuestRow &row : quests) {
        pcts.push_back(row.pct);
    }
    sort(pcts.begin(), pcts.end());
    i64 totalPct = 0;
    for (i64 value : pcts) {
        totalPct += value;
    }
    const i64 meanPct = pcts.empty() ? 0 : totalPct / static_cast<i64>(pcts.size());
    i64 medianPct = 0;
    if (!pcts.empty()) {
        const size_t middle = pcts.size() / 2;
        if (pcts.size() % 2 == 1) {
            medianPct = pcts[middle];
        } else {
            medianPct = (pcts[middle - 1] + pcts[middle]) / 2;
        }
    }
    const i64 total = static_cast<i64>(quests.size());
    const i64 completion = total == 0 ? 0 : counts.done * 10000 / total;
    i64 rewardTotal = 0;
    for (const QuestRow &row : quests) {
        if (row.status == "done") {
            rewardTotal += row.reward;
        }
    }
    const i64 meanReward = counts.done == 0 ? 0 : rewardTotal / counts.done;
    i64 pointsTotal = 0;
    for (const auto &pair : engine.state.members) {
        pointsTotal += pair.second.points;
    }
    const RoleCounts roles = engine.repo.roleCounts();
    vector<string> lines;
    lines.push_back("REPORT SUMMARY party=" + engine.state.party + " capacity=" +
                    to_string(engine.state.capacity) + " members=" +
                    to_string(engine.state.members.size()) + " quests=" + to_string(total) +
                    " active=" + to_string(counts.active) + " done=" +
                    to_string(counts.done) + " tick=" + to_string(engine.state.tick));
    lines.push_back("METRIC completion_bp=" + to_string(completion) +
                    " mean_progress_bp=" + to_string(meanPct) +
                    " median_progress_bp=" + to_string(medianPct));
    lines.push_back("METRIC reward_total=" + to_string(rewardTotal) +
                    " mean_reward=" + to_string(meanReward) +
                    " points_total=" + to_string(pointsTotal));
    lines.push_back("METRIC roles tank=" + to_string(roles.tank) + " healer=" +
                    to_string(roles.healer) + " dps=" + to_string(roles.dps) +
                    " support=" + to_string(roles.support) + " journal=" +
                    to_string(engine.journal.size()));
    return lines;
}

string engine::teamText(const vector<string> &team) {
    if (team.empty()) {
        return "-";
    }
    string text;
    for (size_t i = 0; i < team.size(); i += 1) {
        if (i > 0) {
            text += ",";
        }
        text += team[i];
    }
    return text;
}

vector<string> engine::questLines(const vector<QuestRow> &rows, const string &title) {
    vector<string> lines;
    lines.push_back("REPORT " + title + " count=" + to_string(rows.size()));
    for (const QuestRow &row : rows) {
        lines.push_back("QUEST id=" + row.id + " status=" + row.status +
                        " difficulty=" + to_string(row.difficulty) + " progress=" +
                        to_string(row.progress) + "/" + to_string(row.required) +
                        " pct=" + to_string(row.pct) + " team=" + teamText(row.team) +
                        " reward=" + to_string(row.reward));
    }
    return lines;
}

vector<string> engine::memberLines(const vector<MemberRow> &rows) {
    vector<string> lines;
    lines.push_back("REPORT MEMBERS count=" + to_string(rows.size()));
    for (const MemberRow &row : rows) {
        lines.push_back("MEMBER id=" + row.id + " name=" + row.name + " role=" +
                        row.role + " slot=" + to_string(row.slot) + " points=" +
                        to_string(row.points) + " completed=" + to_string(row.completed) +
                        " active=" + to_string(row.active));
    }
    return lines;
}

vector<string> engine::questDetailLines(const QuestRow &row) {
    vector<string> lines;
    lines.push_back("REPORT QUEST id=" + row.id + " title=" + row.title +
                    " status=" + row.status + " difficulty=" + to_string(row.difficulty) +
                    " reward=" + to_string(row.reward) + " progress=" +
                    to_string(row.progress) + "/" + to_string(row.required) +
                    " pct=" + to_string(row.pct) + " team=" + teamText(row.team));
    return lines;
}

vector<string> engine::historyLines(const vector<JournalEntry> &rows) {
    vector<string> lines;
    lines.push_back("REPORT HISTORY count=" + to_string(rows.size()));
    for (const JournalEntry &row : rows) {
        lines.push_back("JOURNAL seq=" + to_string(row.seq) + " tick=" +
                        to_string(row.tick) + " command=" + row.command +
                        " note=" + row.note);
    }
    return lines;
}
