#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>

class NPC;

struct FightTask {
    std::shared_ptr<NPC> a;
    std::shared_ptr<NPC> b;
};

class FightQueue {
public:
    void push(FightTask task) {
        {
            std::lock_guard<std::mutex> lg(mtx_);
            q_.push(std::move(task));
        }
        cv_.notify_one();
    }

    bool pop(FightTask& out, bool stop) {
        std::unique_lock<std::mutex> lk(mtx_);
        cv_.wait(lk, [&] {
            return stop || !q_.empty(); 
        });
        if (q_.empty()) {
            return false;
        }
        out = std::move(q_.front());
        q_.pop();
        return true;
    }

private:
    std::queue<FightTask> q_;
    std::mutex mtx_;
    std::condition_variable cv_;
};