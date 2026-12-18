#ifndef HISTORY_H
#define HISTORY_H

#include <memory>
#include <string>

// One entry of the action log. Each node owns the next one.
struct HistoryNode {
    std::string text;
    std::unique_ptr<HistoryNode> next;
};

// Hand-built singly linked list, oldest action first.
class History {
public:
    void add(const std::string& action);
    void print() const;

private:
    std::unique_ptr<HistoryNode> head_;
    HistoryNode* tail_ = nullptr;  // not owning, makes add() O(1)
};

#endif
