#include "app.hpp"

std::string addDocument(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 5u) {
        return "ERR SYNTAX";
    }
    const std::string &docId = args[0];
    const std::string &dtypeToken = args[1];
    if (!validId(docId)) {
        return "ERR ARG";
    }
    DocType dtype = DocType::Invoice;
    if (!parseType(dtypeToken, dtype)) {
        return "ERR ARG";
    }
    int amount = 0;
    if (!validAmount(args[2], amount)) {
        return "ERR ARG";
    }
    if (!validDate(args[3])) {
        return "ERR ARG";
    }
    if (!validTag(args[4])) {
        return "ERR ARG";
    }
    if (store.contains(docId)) {
        return "ERR DUP";
    }
    int due = std::stoi(args[3]);
    history.record(store, "ADD", docId);
    Document doc;
    doc.id = docId;
    doc.dtype = dtype;
    doc.amount = amount;
    doc.due = due;
    doc.tag = args[4];
    store.add(doc);
    return "OK ADD " + docId;
}

std::string updateDocument(Store &store, History &history,
                           const std::vector<std::string> &args) {
    if (args.size() != 4u) {
        return "ERR SYNTAX";
    }
    const std::string &docId = args[0];
    if (!validId(docId)) {
        return "ERR ARG";
    }
    int amount = 0;
    if (!validAmount(args[1], amount)) {
        return "ERR ARG";
    }
    if (!validDate(args[2])) {
        return "ERR ARG";
    }
    if (!validTag(args[3])) {
        return "ERR ARG";
    }
    Document *doc = store.get(docId);
    if (doc == nullptr) {
        return "ERR NOTFOUND";
    }
    history.record(store, "UPDATE", docId);
    doc->amount = amount;
    doc->due = std::stoi(args[2]);
    doc->tag = args[3];
    return "OK UPDATE " + docId;
}

std::string deleteDocument(Store &store, History &history,
                           const std::vector<std::string> &args) {
    if (args.size() != 1u) {
        return "ERR SYNTAX";
    }
    const std::string &docId = args[0];
    if (!validId(docId)) {
        return "ERR ARG";
    }
    int index = store.find(docId);
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    history.record(store, "DELETE", docId);
    store.removeAt(index);
    return "OK DELETE " + docId;
}
