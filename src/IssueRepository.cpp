#include "IssueRepository.hpp"
#include <unordered_map>
#include <algorithm>
#include <stdexcept>
#include <ctime>
#include <mutex>
namespace {
    template<typename T>
    const T& getOrThrowImpl(const std::unordered_map<int, T>& map, int id, std::string errorMessage) {
        auto it = map.find(id);
        if (it == map.end()) {
            throw std::invalid_argument(errorMessage);
        }
        return it->second;
    }
    template<typename T>
    T saveImpl(const T& in, std::unordered_map<int, T>& byId, int& nextId, std::string errorMessage) {
        T stored = in;
        if (stored.id == 0) {
            stored.id = ++nextId; // create
        } else if(byId.find(stored.id) == byId.end()) { // id already exists
            throw std::invalid_argument(errorMessage);
        }
        byId[stored.id] = stored; // upsert
        return stored;
    }
}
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
            return getOrThrowImpl(issuesById_, id, "Issue with given ID does not exist");
        }
        Issue saveIssue(const Issue& issue) override {
            const std::lock_guard<std::mutex> lock(mutex_);
            return saveImpl(issue, issuesById_, nextIssueId_, "Issue with given ID does not exist");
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
            return getOrThrowImpl(commentsById_, id, "Comment with given ID does not exist");
        }
        Comment saveComment(const Comment& comment) override {
            const std::lock_guard<std::mutex> lock(mutex_);
            return saveImpl(comment, commentsById_, nextCommentId_, "Comment with given ID does not exist");
        }
        bool deleteComment(int commentId) override {
            const std::lock_guard<std::mutex> lock(mutex_);
            return commentsById_.erase(commentId) > 0;
        }
        // === Users ===
        User getUser(int id) const override {
            const std::lock_guard<std::mutex> lock(mutex_);
            return getOrThrowImpl(userById_, id, "User with given ID does not exist");
        }
        User saveUser(const User& user) override {
            const std::lock_guard<std::mutex> lock(mutex_);
            return saveImpl(user, userById_, nextUserId_, "User with given ID does not exist");
        }

        bool deleteUser(int userId) override {
            const std::lock_guard<std::mutex> lock(mutex_);
            return userById_.erase(userId) > 0;
        }
};