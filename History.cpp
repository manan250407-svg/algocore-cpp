#include "History.h"

#include <ctime>
#include <iostream>

// Appends a timestamped entry at the tail.
void History::add(const std::string& action) {
    const std::time_t now = std::time(nullptr);
    char stamp[32] = "unknown time";
    if (const std::tm* local = std::localtime(&now)) {
        std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", local);
    }

    auto node = std::make_unique<HistoryNode>();
    node->text = "[" + std::string(stamp) + "] " + action;
    HistoryNode* added = node.get();
    if (tail_) {
        tail_->next = std::move(node);
    } else {
        head_ = std::move(node);
    }
    tail_ = added;
}

// Walks the list and prints every entry.
void History::print() const {
    if (!head_) {
        std::cout << "No actions yet.\n";
        return;
    }
    for (const HistoryNode* n = head_.get(); n; n = n->next.get()) {
        std::cout << n->text << "\n";
    }
}
