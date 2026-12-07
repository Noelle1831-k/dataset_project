#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
void Registry::setVariable(const string &name, i64 value) {
    variables_[name] = Variable{name, value};
    ++setCount_;
    ++revision_;
}

const Variable *Registry::getVariable(const string &name) const {
    auto found = variables_.find(name);
    return found == variables_.end() ? nullptr : &found->second;
}

void Registry::addCalculation(const Calculation &calc) {
    if (calculations_.find(calc.calcId) == calculations_.end()) {
        order_.push_back(calc.calcId);
    }
    calculations_[calc.calcId] = calc;
    ++evalCount_;
    ++revision_;
}

const Calculation *Registry::getCalculation(const string &calcId) const {
    auto found = calculations_.find(calcId);
    return found == calculations_.end() ? nullptr : &found->second;
}

vector<Calculation> Registry::allCalculations() const {
    vector<Calculation> records;
    records.reserve(order_.size());
    for (const string &calcId : order_) {
        auto found = calculations_.find(calcId);
        if (found != calculations_.end()) records.push_back(found->second);
    }
    return records;
}

Snapshot Registry::exportState() const {
    Snapshot state;
    state.variables.reserve(variables_.size());
    for (const auto &entry : variables_) state.variables.push_back(entry.second);
    state.calculations = allCalculations();
    state.revision = revision_;
    state.setCount = setCount_;
    state.evalCount = evalCount_;
    return state;
}

void Registry::importState(const Snapshot &state) {
    variables_.clear();
    calculations_.clear();
    order_.clear();
    for (const Variable &variable : state.variables) {
        variables_[variable.name] = variable;
    }
    for (const Calculation &calc : state.calculations) {
        calculations_[calc.calcId] = calc;
        order_.push_back(calc.calcId);
    }
    revision_ = state.revision;
    setCount_ = state.setCount;
    evalCount_ = state.evalCount;
}
}  // namespace engine
