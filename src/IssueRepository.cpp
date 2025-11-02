#include "IssueRepository.hpp"

#include <unordered_map>
#include <algorithm>
#include <stdexcept>
#include <ctime>
#include <mutex>

class InMemoryIssueRepository : public IssueRepository {
    private:
        mutable std::mutex mutex_;
        std::unordered_map<int, Issue> issuesById_;
        std::unordered_map<int, Comment> commentsById_;
        std::unordered_map<int, User> userById_;
        int nextIssueId_ = 0;
        int nextCommentId_ = 0;
        int nextUserId_ = 0;

    public:
        InMemoryIssueRepository() = default;

        // === Issues ===
        Issue getIssue(int id) const override {
            const std::lock_guard<std::mutex> lock(mutex_);
            auto it = issuesById_.find(id);
            if (it != issuesById_.end()) {
                return it->second;
            }
            throw std::out_of_range("Issue with given ID does not exist");
        }

        Issue saveIssue(const Issue& issue) override {
            const std::lock_guard<std::mutex> lock(mutex_);
            Issue stored = issue;
            if (stored.id == 0) {
                stored.id = ++nextIssueId_;
            } else {
                auto it = issuesById_.find(stored.id);
                if (it == issuesById_.end()) {
                    throw std::invalid_argument("Issue with given ID does not exist");
                }
            }

            issuesById_[stored.id] = stored;
            return stored;
        }

        bool deleteIssue(int id) override {
            const std::lock_guard<std::mutex> lock(mutex_);
            return issuesById_.erase(id) > 0;
        }

        std::vector<Issue> listIssues() const override {
            const std::lock_guard<std::mutex> lock(mutex_);
            std::vector<Issue> issues;
            
            // Collect all issues
            for (const auto& pair : issuesById_) {
                issues.push_back(pair.second);

            }
            return issues;
        }

        std::vector<Issue> findIssues(std::function<bool(const Issue&)> criteria) const override {
            const std::lock_guard<std::mutex> lock(mutex_);
            std::vector<Issue> results;
            for (const auto& pair : issuesById_) {
                if (criteria(pair.second)) {
                    results.push_back(pair.second);
                }
            }
            return results;
        }

        // === Comments ===
        Comment getComment(int id) const override {
            const std::lock_guard<std::mutex> lock(mutex_);
            auto it = commentsById_.find(id);
            if (it != commentsById_.end()) {
                return it->second;
            }
            return Comment{};
        }

    Comment saveComment(const Comment& c) override {
        const std::lock_guard<std::mutex> lock(mutex_);
        Comment stored = c;
        if (stored.id == 0) stored.id = ++nextCommentId_;
        commentsById_[stored.id] = stored;
        return stored;
    }

    bool deleteComment(int commentId) override {
        const std::lock_guard<std::mutex> lock(mutex_);
        return commentsById_.erase(commentId) > 0;
    }

    // === Users ===
    User getUser(int id) const override {
        const std::lock_guard<std::mutex> lock(mutex_);
        auto it = userById_.find(id);
        if (it != userById_.end()) {
            return it->second;
        }
        throw std::out_of_range("User with given ID does not exist");
    }

    User saveUser(const User& user) override {
        const std::lock_guard<std::mutex> lock(mutex_);
        User stored = user;
        if (stored.id == 0) {
            stored.id = ++nextUserId_;
        } else {
            auto it = userById_.find(stored.id);
            if (it == userById_.end()) {
                throw std::invalid_argument("User with given ID does not exist");
            }
        }

        userById_[stored.id] = stored;
        return stored;
    }
};
