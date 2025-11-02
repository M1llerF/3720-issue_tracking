#ifndef ISSUE_REPOSITORY_H_INCLUDED
#define ISSUE_REPOSITORY_H_INCLUDED

#include "models.hpp" //! Will need to change when "models" are implemented

#include <string>
#include <vector>
#include <functional>
#include <optional>

class IssueRepository {
public:
    // === Issues ===
    virtual std::optional<Issue> getIssue(int id) const = 0;
    virtual Issue saveIssue(const Issue& issue) = 0;
    virtual bool deleteIssue(int id) = 0;
    virtual std::vector<Issue> listIssues() const = 0;
    virtual std::vector<Issue> findIssues(std::function<bool(const Issue&)> criteria) const = 0;

    // == Comments ===
    virtual std::optional<Comment> getComment(int id) const = 0;
    virtual Comment saveComment(const Comment& comment) = 0;
    virtual bool deleteComment(int commentId) = 0;
    
    // === Users ===
    virtual std::optional<User> getUser(int id) const = 0;
    virtual User saveUser(const User& user) = 0;
    virtual bool deleteUser(int id) = 0;

    virtual ~IssueRepository() = default;
};

#endif // ISSUE_REPOSITORY_H_INCLUDED
