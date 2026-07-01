#pragma once
// -----------------------------------------------------------------------------
// ThreadSafeQueue.hpp  —  THE synchronization boundary of the whole system.
//   Producers: any thread (Python side) calls push().
//   Consumer:  the single engine thread drains via try_pop() each tick.
//   Design: non-blocking try_pop (not a blocking wait) because the engine runs
//           on a fixed clock and simply drains whatever is pending per tick.
// -----------------------------------------------------------------------------
#include <mutex>
#include <queue>
#include <utility>

template <typename T>
class ThreadSafeQueue {
public:
    void push(T item) {
        std::lock_guard lock(mutex_);
        queue_.push(std::move(item));
    }

    // Returns false when empty. Caller loops until false to fully drain.
    bool try_pop(T& out) {
        std::lock_guard lock(mutex_);
        if (queue_.empty()) return false;
        out = std::move(queue_.front());
        queue_.pop();
        return true;
    }

    std::size_t size() const {
        std::lock_guard lock(mutex_);
        return queue_.size();
    }

private:
    mutable std::mutex mutex_;
    std::queue<T> queue_;
};
