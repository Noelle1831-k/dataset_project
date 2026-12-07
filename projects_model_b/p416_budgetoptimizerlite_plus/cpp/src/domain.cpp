#include "common.hpp"
using namespace std;
using namespace engine;

Plan engine::createPlan(const string &id, i64 income, i64 goal) {
    Plan plan;
    plan.id = id;
    plan.income = income;
    plan.goal = goal;
    return plan;
}

Transaction engine::createTransaction(const string &kind, const string &category, i64 amount) {
    return Transaction{kind, category, amount};
}

i64 engine::savingsCredit(i64 remaining, i64 goal) {
    i64 available = max<i64>(remaining, 0);
    return goal > 0 ? min<i64>(available, goal) : available;
}

string engine::classifyStatus(i64 income, i64 expenses, i64 goal, i64 credit) {
    if (expenses > income) return "over";
    if (income == 0 && expenses == 0) return "empty";
    if (goal > 0 && credit >= goal) return "goal_met";
    if (income > 0 && (expenses * 10000) / income >= 8000) return "warning";
    return "ok";
}
