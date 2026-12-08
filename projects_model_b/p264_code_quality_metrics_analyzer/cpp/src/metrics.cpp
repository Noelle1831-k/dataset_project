#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::computeScore(const Project& project) {
    i64 complexityScore = 10000 - project.complexity * 10;
    i64 raw = project.coverage * 35 + project.style * 25 +
              (10000 - project.duplication) * 25 + complexityScore * 15;
    return raw / 1000;
}

string engine::gradeFor(i64 score) {
    if (score >= 850) return "excellent";
    if (score >= 700) return "healthy";
    if (score >= 500) return "watch";
    return "critical";
}

vector<string> engine::alertsFor(const Project& project) {
    vector<string> alerts;
    if (project.duplication >= 3000) alerts.push_back("DUP");
    if (project.coverage < 7000) alerts.push_back("COV");
    if (project.style < 7500) alerts.push_back("STYLE");
    if (project.complexity >= 750) alerts.push_back("CMPLX");
    return alerts;
}

string engine::mutationLine(const string& action, const Project& project,
                            const string& fieldName, i64 value) {
    string line = "OK " + action + " id=" + project.projectId;
    if (!fieldName.empty()) {
        line += " field=" + fieldName + " value=" + to_string(value);
    }
    i64 score = computeScore(project);
    return line + " score=" + to_string(score) + " grade=" + gradeFor(score);
}

string engine::reportLine(const Project& project) {
    i64 score = computeScore(project);
    vector<string> alerts = alertsFor(project);
    string alertText;
    for (size_t index = 0; index < alerts.size(); ++index) {
        if (index != 0U) alertText += ",";
        alertText += alerts[index];
    }
    if (alertText.empty()) alertText = "NONE";
    return "REPORT id=" + project.projectId +
           " complexity=" + to_string(project.complexity) +
           " duplication=" + to_string(project.duplication) +
           " coverage=" + to_string(project.coverage) +
           " style=" + to_string(project.style) +
           " score=" + to_string(score) + " grade=" + gradeFor(score) +
           " alerts=" + alertText;
}

string engine::projectLine(const Project& project) {
    i64 score = computeScore(project);
    return "PROJECT id=" + project.projectId +
           " complexity=" + to_string(project.complexity) +
           " duplication=" + to_string(project.duplication) +
           " coverage=" + to_string(project.coverage) +
           " style=" + to_string(project.style) +
           " score=" + to_string(score) + " grade=" + gradeFor(score);
}

string engine::rankLine(int rank, const Project& project) {
    return "RANK " + to_string(rank) + " id=" + project.projectId +
           " score=" + to_string(computeScore(project));
}

string engine::rollbackLine(int applied, int remaining) {
    return "ROLLBACK applied=" + to_string(applied) + " history=" + to_string(remaining);
}
