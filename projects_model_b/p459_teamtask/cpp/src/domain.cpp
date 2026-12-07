#include "common.hpp"
#include <sstream>
using namespace std;
using namespace engine;

bool engine::domValidStatus(const string &status) {
    return status == "TODO" || status == "DOING" || status == "REVIEW" || status == "DONE";
}

bool engine::domValidTransition(const string &current, const string &target) {
    if (current == target) return false;
    if (current == "TODO") return target == "DOING";
    if (current == "DOING") return target == "TODO" || target == "REVIEW";
    if (current == "REVIEW") return target == "DOING" || target == "DONE";
    if (current == "DONE") return target == "REVIEW";
    return false;
}

Task engine::domBuildTask(const string &taskId, const string &owner, i64 priority, i64 points, i64 due) {
    Task task;
    task.taskId = taskId;
    task.owner = owner;
    task.priority = priority;
    task.points = points;
    task.due = due;
    task.status = "TODO";
    return task;
}

string engine::domRenderTask(const Task &task) {
    ostringstream output;
    output << "TASK " << task.taskId << " " << task.owner << " " << task.priority
           << " " << task.points << " " << task.due << " " << task.status;
    return output.str();
}
