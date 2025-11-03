#ifndef ISSUE_HPP_
#define ISSUE_HPP_

#include <string>
#include <vector>
#include <optional>
#include <chrono>
#include <algorithm>
#include <stdexcept>

class Issue
{
public:
  using TimePoint = std::chrono::system_clock::time_point;

private:
  int id_{0};
  std::string authorid_;
  std::string title_;
  std::optional<int> descriptioncommentid_;
  std::optional<std::string> assignedTo_;
  std::vector<int> commentIds_;
  TimePoint createdAT_{};

public:
  Issue() = default;

  Issue(int id,
        std::string authorId,
        std::string title,
        TimePoint createdAT = std::chrono::system_clock::now());

  // id helpers
  bool hasdpersistentid() const noexcept { return id_ > 0; }
  int getId() const noexcept { return id_; }

  void setIdForPersistence(int newId);

  const std::string &getAuthorId() const noexcept { return authorid_; }
  const std::string &gettitle() const noexcept { return title_; }
  const std::optional<int> &getdescriptioncommentid() const noexcept { return descriptioncommentid_; }
  const std::optional<std::string> &getAssignedTo() const noexcept { return assignedTo_; }
  const std::vector<int> &getcommentIds() const noexcept { return commentIds_; }
  TimePoint getTimestamp() const noexcept { return createdAT_; }

  void setTitle(std::string newTitle);
  void setDescriptionCommentId(int CommentId);

  void assignTo(std::string userId) { assignedTo_ = std::move(userId); }
  void unassign() { assignedTo_.reset(); }

  void addComment(int commentId);
  bool removeComment(int commentId);
};
#endif // ISSUE_HPP_
