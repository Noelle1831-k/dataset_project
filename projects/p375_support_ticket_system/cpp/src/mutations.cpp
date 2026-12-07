#include "app.hpp"

namespace app {

Outcome createTicket(Store &store, const std::vector<std::string> &args) {
    if (args.size() < 4) {
        return makeFail("ERR SYNTAX");
    }
    if (!validCode(args[0], MAX_ID_LEN)) {
        return makeFail("ERR ID");
    }
    int priority = 0;
    if (!parsePriority(args[1], priority)) {
        return makeFail("ERR PRIORITY");
    }
    int minutes = 0;
    if (!parseMinutes(args[2], minutes)) {
        return makeFail("ERR MINUTES");
    }
    if (!validCode(args[3], MAX_AGENT_LEN)) {
        return makeFail("ERR AGENT");
    }
    if (storeFind(store, args[0]) != NULL) {
        return makeFail("ERR DUP_ID");
    }
    if (storeCount(store) >= store.capacity) {
        return makeFail("ERR CAPACITY");
    }
    Ticket item;
    item.tid = args[0];
    item.priority = priority;
    item.minutes = minutes;
    item.agent = args[3];
    item.subject = makeSubject(args, 4);
    item.state = "OPEN";
    item.escalated = 0;
    storeAdd(store, item);
    return makeOk("OK CREATE " + item.tid + " " + std::to_string(score(item)));
}

Outcome updateTicket(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return makeFail("ERR SYNTAX");
    }
    if (!validCode(args[0], MAX_ID_LEN)) {
        return makeFail("ERR ID");
    }
    int priority = 0;
    if (!parsePriority(args[1], priority)) {
        return makeFail("ERR PRIORITY");
    }
    int minutes = 0;
    if (!parseMinutes(args[2], minutes)) {
        return makeFail("ERR MINUTES");
    }
    if (!validState(args[3])) {
        return makeFail("ERR STATE");
    }
    Ticket *item = storeFind(store, args[0]);
    if (item == NULL) {
        return makeFail("ERR NOT_FOUND");
    }
    item->priority = priority;
    item->minutes = minutes;
    item->state = args[3];
    return makeOk("OK UPDATE " + item->tid + " " + std::to_string(score(*item)));
}

Outcome assignTicket(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return makeFail("ERR SYNTAX");
    }
    if (!validCode(args[0], MAX_ID_LEN)) {
        return makeFail("ERR ID");
    }
    if (!validCode(args[1], MAX_AGENT_LEN)) {
        return makeFail("ERR AGENT");
    }
    Ticket *item = storeFind(store, args[0]);
    if (item == NULL) {
        return makeFail("ERR NOT_FOUND");
    }
    item->agent = args[1];
    return makeOk("OK ASSIGN " + item->tid + " " + item->agent);
}

Outcome escalateTicket(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return makeFail("ERR SYNTAX");
    }
    if (!validCode(args[0], MAX_ID_LEN)) {
        return makeFail("ERR ID");
    }
    Ticket *item = storeFind(store, args[0]);
    if (item == NULL) {
        return makeFail("ERR NOT_FOUND");
    }
    if (item->state == "CLOSED") {
        return makeFail("ERR STATE");
    }
    if (item->priority < 5) {
        item->priority += 1;
    }
    item->escalated += 1;
    return makeOk("OK ESCALATE " + item->tid + " " + std::to_string(item->priority) +
                  " " + std::to_string(score(*item)));
}

Outcome purgeTickets(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return makeFail("ERR SYNTAX");
    }
    if (!validState(args[0])) {
        return makeFail("ERR STATE");
    }
    int removed = storeRemoveState(store, args[0]);
    return makeOk("OK PURGE " + args[0] + " " + std::to_string(removed));
}

}  // namespace app
