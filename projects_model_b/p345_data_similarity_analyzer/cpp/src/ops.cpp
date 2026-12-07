#include "common.hpp"
using namespace std;
namespace engine {
OperationEngine::OperationEngine() {}
Result OperationEngine::Register(const string& name, const vector<string>& raw) {
    Dataset dataset;
    if (!BuildDataset(name, raw, dataset)) {
        return {Status::BadArg, ""};
    }
    if (!registry.Add(dataset)) {
        return {Status::Exists, ""};
    }
    journal.Record("REGISTER " + name, registry.Export());
    string line = "OK REGISTER " + name + " n=" + to_string(DatasetSize(dataset));
    return {Status::Ok, line};
}
Result OperationEngine::Update(const string& name, const vector<string>& raw) {
    Dataset dataset;
    if (!BuildDataset(name, raw, dataset)) {
        return {Status::BadArg, ""};
    }
    if (!registry.Update(dataset)) {
        return {Status::NotFound, ""};
    }
    journal.Record("UPDATE " + name, registry.Export());
    string line = "OK UPDATE " + name + " n=" + to_string(DatasetSize(dataset));
    return {Status::Ok, line};
}
Result OperationEngine::Remove(const string& name) {
    if (!registry.Remove(name)) {
        return {Status::NotFound, ""};
    }
    journal.Record("REMOVE " + name, registry.Export());
    return {Status::Ok, "OK REMOVE " + name};
}
Result OperationEngine::Rollback(int steps) {
    map<string, vector<string>> restored;
    int version = 0;
    Status status = journal.Rollback(steps, restored, version);
    if (status != Status::Ok) {
        return {status, ""};
    }
    registry.Restore(restored);
    string line = "OK ROLLBACK " + to_string(steps) + " version=" + to_string(version) +
        " datasets=" + to_string(registry.Count());
    return {Status::Ok, line};
}
}
