#include "app.hpp"

#include <iostream>

namespace app {

Reply dispatch(Engine &engine, History &history, const ParsedLine &line) {
    Reply reply;
    reply.ok = false;
    if (line.cmd == "UNDO") {
        if (historyRollback(history, engine)) {
            reply.ok = true;
            reply.text = "OK UNDO";
        } else {
            reply.text = "ERR EMPTY_HISTORY";
        }
        return reply;
    }
    if (line.cmd == "QUERY") {
        return opQuery(engine, line.words);
    }
    Snapshot snap = historyCapture(engine);
    if (line.cmd == "INIT") {
        reply = opInit(engine, line.nums);
    } else if (line.cmd == "SET") {
        reply = opSet(engine, line.nums);
    } else if (line.cmd == "RECT") {
        reply = opRect(engine, line.nums);
    } else if (line.cmd == "FLOOD") {
        reply = opFlood(engine, line.nums);
    } else if (line.cmd == "CROP") {
        reply = opCrop(engine, line.nums);
    } else {
        reply.text = "ERR UNKNOWN_CMD";
        return reply;
    }
    if (reply.ok) {
        historyPush(history, snap);
    }
    return reply;
}

int run() {
    Engine engine;
    engine.live = false;
    engine.canvas.w = 0;
    engine.canvas.h = 0;
    History history;
    historyInit(history, static_cast<std::size_t>(MAX_UNDO));
    std::string line;
    while (std::getline(std::cin, line)) {
        ParsedLine parsed = parseLine(line);
        if (parsed.kind == KIND_SKIP) {
            continue;
        }
        if (parsed.kind == KIND_QUIT) {
            break;
        }
        if (parsed.kind == KIND_ERR) {
            std::cout << "ERR " << parsed.code << "\n";
            continue;
        }
        Reply reply = dispatch(engine, history, parsed);
        std::cout << reply.text << "\n";
    }
    return 0;
}

}  // namespace app

int main(void) {
    return app::run();
}
