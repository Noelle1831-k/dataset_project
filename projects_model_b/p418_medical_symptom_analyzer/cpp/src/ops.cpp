#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::registerCmd(const vector<string>& args) {
    if (args.size() != 5) return {"ERR SYNTAX"};
    const string& cid = args[0];
    const string& name = args[1];
    if (!validId(cid) || !validName(name)) return {"ERR SYNTAX"};
    i64 acuity = 0;
    i64 weight = 0;
    if (decodeBound(args[2], ACUITY_MIN, ACUITY_MAX, acuity) != Status::Ok) {
        return {"ERR VALUE"};
    }
    if (decodeBound(args[3], WEIGHT_MIN, WEIGHT_MAX, weight) != Status::Ok) {
        return {"ERR VALUE"};
    }
    vector<string> symptoms;
    if (decodeSymptoms(args[4], symptoms) != Status::Ok) return {"ERR SYNTAX"};
    if (registry_.get(cid) != nullptr) return {"ERR DUPLICATE"};
    if (registry_.count() >= MAX_RECORDS) return {"ERR LIMIT"};
    Condition cond = copyCondition(Condition());
    cond.cid = cid;
    cond.name = name;
    cond.acuity = static_cast<int>(acuity);
    cond.weight = static_cast<int>(weight);
    cond.symptoms = symptoms;
    journal_.record(registry_);
    registry_.add(cond);
    int risk = conditionRisk(cond);
    ostringstream out;
    out << "REGISTERED id=" << cid << " name=" << name
        << " acuity=" << cond.acuity << " weight=" << cond.weight
        << " syms=" << cond.symptoms.size() << " risk=" << risk
        << " band=" << conditionBand(cond);
    vector<string> lines;
    lines.push_back(out.str());
    if (cond.acuity >= 85) {
        ostringstream alert;
        alert << "ALERT id=" << cid << " acuity=" << cond.acuity << " risk=" << risk;
        lines.push_back(alert.str());
    }
    return lines;
}

vector<string> OperationEngine::updateCmd(const vector<string>& args) {
    if (args.size() < 2) return {"ERR SYNTAX"};
    const string& cid = args[0];
    if (!validId(cid)) return {"ERR SYNTAX"};
    const Condition* current = registry_.get(cid);
    if (current == nullptr) return {"ERR NOT_FOUND"};
    vector<pair<string, string>> fields;
    vector<string> rhs(args.begin() + 1, args.end());
    Status status = decodeFields(rhs, fields);
    if (status == Status::Syntax) return {"ERR SYNTAX"};
    if (status != Status::Ok) return {"ERR BAD_FIELD"};
    Condition updated = copyCondition(*current);
    for (size_t i = 0; i < fields.size(); ++i) {
        i64 value = 0;
        if (fields[i].first == "acuity") {
            if (decodeBound(fields[i].second, ACUITY_MIN, ACUITY_MAX, value) != Status::Ok) {
                return {"ERR VALUE"};
            }
            updated.acuity = static_cast<int>(value);
        } else if (fields[i].first == "weight") {
            if (decodeBound(fields[i].second, WEIGHT_MIN, WEIGHT_MAX, value) != Status::Ok) {
                return {"ERR VALUE"};
            }
            updated.weight = static_cast<int>(value);
        } else {
            vector<string> symptoms;
            if (decodeSymptoms(fields[i].second, symptoms) != Status::Ok) {
                return {"ERR SYNTAX"};
            }
            updated.symptoms = symptoms;
        }
    }
    int previousAcuity = current->acuity;
    journal_.record(registry_);
    registry_.replace(updated);
    int risk = conditionRisk(updated);
    ostringstream out;
    out << "UPDATED id=" << cid << " acuity=" << updated.acuity
        << " weight=" << updated.weight << " syms=" << updated.symptoms.size()
        << " risk=" << risk << " band=" << conditionBand(updated);
    vector<string> lines;
    lines.push_back(out.str());
    if (updated.acuity >= 85 && previousAcuity < 85) {
        ostringstream alert;
        alert << "ALERT id=" << cid << " acuity=" << updated.acuity << " risk=" << risk;
        lines.push_back(alert.str());
    }
    return lines;
}

vector<string> OperationEngine::removeCmd(const vector<string>& args) {
    if (args.size() != 1) return {"ERR SYNTAX"};
    const string& cid = args[0];
    if (!validId(cid)) return {"ERR SYNTAX"};
    if (registry_.get(cid) == nullptr) return {"ERR NOT_FOUND"};
    journal_.record(registry_);
    registry_.remove(cid);
    ostringstream out;
    out << "REMOVED id=" << cid << " count=" << registry_.count();
    return {out.str()};
}

vector<string> OperationEngine::rollbackCmd(const vector<string>& args) {
    if (args.size() != 1) return {"ERR SYNTAX"};
    i64 steps = 0;
    if (decodeBound(args[0], 1, 1000, steps) != Status::Ok) return {"ERR VALUE"};
    if (journal_.depth() == 0) return {"ERR EMPTY"};
    int applied = journal_.rollback(registry_, static_cast<int>(steps));
    ostringstream out;
    out << "ROLLBACK applied=" << applied << " count=" << steps
        << " seq=" << journal_.depth();
    return {out.str()};
}
