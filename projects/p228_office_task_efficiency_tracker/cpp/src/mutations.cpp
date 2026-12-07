#include "app.hpp"

static Outcome applyAdd(Store &storeObj, const std::vector<std::string> &args)
{
    if (args.size() != 5) {
        return errResult("ARG");
    }
    if (!isWord(args[0]) || !isWord(args[1]) || !isWord(args[2])) {
        return errResult("ARG");
    }
    int deadline = 0;
    int estimate = 0;
    if (!parseNonNegative(args[3], deadline) || !parsePositive(args[4], estimate)) {
        return errResult("ARG");
    }
    if (estimate > 100000) {
        return errResult("ARG");
    }
    if (storeObj.has(args[0])) {
        return errResult("DUP");
    }
    Task task = makeTask(args[0], args[1], args[2], deadline, estimate);
    if (!storeObj.insert(task)) {
        return errResult("ARG");
    }
    std::vector<std::string> lines;
    lines.push_back("OK ADD " + args[0]);
    return okResult(lines);
}

static Outcome applyLog(Store &storeObj, const std::vector<std::string> &args)
{
    if (args.size() != 2) {
        return errResult("ARG");
    }
    int minutes = 0;
    if (!isWord(args[0]) || !parsePositive(args[1], minutes)) {
        return errResult("ARG");
    }
    if (minutes > 100000) {
        return errResult("ARG");
    }
    Task *task = storeObj.find(args[0]);
    if (task == NULL) {
        return errResult("NOENT");
    }
    if (taskFinished(*task)) {
        return errResult("STATE");
    }
    task->spent += minutes;
    if (task->status == STATUS_OPEN) {
        task->status = STATUS_ACTIVE;
    }
    std::vector<std::string> lines;
    lines.push_back("OK LOG " + args[0] + " " + std::to_string(task->spent));
    return okResult(lines);
}

static Outcome applyDone(Store &storeObj, const std::vector<std::string> &args)
{
    if (args.size() != 2) {
        return errResult("ARG");
    }
    int day = 0;
    if (!isWord(args[0]) || !parseNonNegative(args[1], day)) {
        return errResult("ARG");
    }
    Task *task = storeObj.find(args[0]);
    if (task == NULL) {
        return errResult("NOENT");
    }
    if (taskFinished(*task)) {
        return errResult("STATE");
    }
    task->status = STATUS_DONE;
    task->doneDay = day;
    int late = taskOverdue(*task) ? 1 : 0;
    std::vector<std::string> lines;
    lines.push_back("OK DONE " + args[0] + " " + std::to_string(late));
    return okResult(lines);
}

static Outcome applyDel(Store &storeObj, const std::vector<std::string> &args)
{
    if (args.size() != 1 || !isWord(args[0])) {
        return errResult("ARG");
    }
    if (!storeObj.has(args[0])) {
        return errResult("NOENT");
    }
    storeObj.remove(args[0]);
    std::vector<std::string> lines;
    lines.push_back("OK DEL " + args[0]);
    return okResult(lines);
}

Outcome applyMutation(Store &storeObj, const std::string &verb,
                      const std::vector<std::string> &args)
{
    if (verb == "ADD") {
        return applyAdd(storeObj, args);
    }
    if (verb == "LOG") {
        return applyLog(storeObj, args);
    }
    if (verb == "DONE") {
        return applyDone(storeObj, args);
    }
    if (verb == "DEL") {
        return applyDel(storeObj, args);
    }
    return errResult("CMD");
}
