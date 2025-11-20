#include "IssueTrackerController.hpp"

#include <algorithm>
#include <exception>
#include <stdexcept>

IssueTrackerController::IssueTrackerController(IssueRepository* repository)
    : repo(repository) {}

Issue IssueTrackerController::createIssue(const std::string& title,
    const std::string& desc, const std::string& author_id) {
    if (title.empty() || author_id.empty()) {
        return Issue();
    }

    // 1. Create the Issue (no description yet)
    Issue issue(0, author_id, title, 0);
    Issue savedIssue = repo->saveIssue(issue);

    // 2. Create the description comment
    Comment descriptionComment(0, author_id, desc, 0);
    Comment savedComment =
        repo->saveComment(savedIssue.getId(), descriptionComment);

    // 3. Link the description comment to the issue
    savedIssue.setDescriptionCommentId(savedComment.getId());
    savedIssue = repo->saveIssue(savedIssue);

    return savedIssue;
}

//Gets the issue from IR
Issue IssueTrackerController::getIssue(const int issueId) {
    return repo->getIssue(issueId);
}

//Updates the a certian issue and sends updated value to view
bool IssueTrackerController::updateIssueField(int id, const std::string& field,
    const std::string& value) {
    try {
        Issue issue = repo->getIssue(id);

        if (field == "title") {
            issue.setTitle(value);
            repo->saveIssue(issue);
            return true;

        } else if (field == "description") {
            // Get the description comment
            const Comment* descComment =
            issue.findCommentById(issue.getDescriptionCommentId());

            if (!descComment) {
                // No description comment yet, so create one
                Comment newDesc(0, issue.getAuthorId(), value, 0);
                Comment savedDesc =
                    repo->saveComment(issue.getId(), newDesc);
                issue.setDescriptionCommentId(savedDesc.getId());
                repo->saveIssue(issue);
            } else {
                // Update existing description comment
                Comment editable = *descComment;
                editable.setText(value);
                repo->saveComment(issue.getId(), editable);
            }
            return true;

        } else if (field == "status") {
            issue.setStatus(value);
            repo->saveIssue(issue);
            return true;

        } else {
            return false;
        }
    } catch (const std::out_of_range&) {
        return false;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

//Assigns a created user to a specific username
bool IssueTrackerController::assignUserToIssue(int issueId,
    const std::string& user_name) {
    try {
        repo->getUser(user_name);  // ensure user exists
        Issue issue = repo->getIssue(issueId);
        issue.assignTo(user_name);  // must exist in Issue.hpp
        repo->saveIssue(issue);
        return true;
    } catch (const std::out_of_range&) {
        return false;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

//unassigns issue from a user and retur
bool IssueTrackerController::unassignUserFromIssue(int issueId) {
    try {
        Issue issue = repo->getIssue(issueId);
        issue.unassign();
        repo->saveIssue(issue);
        return true;
    } catch (const std::out_of_range&) {
        return false;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

//deletes an Issue
bool IssueTrackerController::deleteIssue(int id) {
    return repo->deleteIssue(id);
}

//gets all comments of a given issue id
std::vector<Comment> IssueTrackerController::getallComments(int issueId) {
    return repo->getAllComments(issueId);
}

//gets a certain comment based on issueid and commentid
Comment IssueTrackerController::getComment(int issueId, int commentId) {
    return repo->getComment(issueId, commentId);
}

//adds an comment to an issue
Comment IssueTrackerController::addCommentToIssue(int issueId,
    const std::string& text, const std::string& authorId) {
    Issue iss = repo->getIssue(issueId);
    repo->getUser(authorId);
    Comment newComment(0, authorId, text, issueId);
    Comment savedComment = repo->saveComment(issueId, newComment);
    iss.addComment(savedComment);
    return savedComment;
}


//updates a comment
bool IssueTrackerController::updateComment(int issueId, int commentId,
    const std::string& text) {
    try {
        Comment comment = repo->getComment(issueId, commentId);
        comment.setText(text);
        repo->saveComment(issueId, comment);
        return true;  // Update successful
    } catch (const std::out_of_range&) {
        return false;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

//deletes a comment relating to specified issue
bool IssueTrackerController::deleteComment(int issueId, int commentId) {
    Comment com = repo->getComment(issueId, commentId);
    Issue iss = repo->getIssue(issueId);
    iss.removeComment(commentId);
    repo->saveIssue(iss);
    return repo->deleteComment(issueId, commentId);
}

//deletes comment based on its id
bool IssueTrackerController::deleteComment(int commentId) {
    return repo->deleteComment(commentId);
}

//creates a user
User IssueTrackerController::createUser(const std::string& name,
    const std::string& role) {
    if (name.empty()) {
        return User("", "");
    }
    User user(name, role);
    return repo->saveUser(user);
}

//updates user information
bool IssueTrackerController::updateUser(const std::string& userId,
    const std::string& field, const std::string& value) {
    try {
        User user = repo->getUser(userId);
        if (field == "name") {
            user.setName(value);
        } else if (field == "role") {
            user.setRole(value);
        } else {
            return false;
        }
        repo->saveUser(user);
        return true;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

//removes a created user based on specific id
bool IssueTrackerController::removeUser(const std::string& userId) {
    return repo->deleteUser(userId);
}

//list all existing Issues from IR
std::vector<Issue> IssueTrackerController::listAllIssues() {
    return repo->listIssues();
}

//lists unassigned issues in IR
std::vector<Issue> IssueTrackerController::listAllUnassignedIssues() {
    return repo->listAllUnassigned();
}

//reuturns issues by username inputted
//allows view to access issues by userid
std::vector<Issue> IssueTrackerController::findIssuesByUserId(
    const std::string& user_name) {
    return repo->findIssues(user_name);
}

//lists all the users created
std::vector<User> IssueTrackerController::listAllUsers() {
    return repo->listAllUsers();
}
