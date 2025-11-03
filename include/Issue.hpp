#ifndef ISSUE_HPP_
#define ISSUE_HPP_

#include <algorithm>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

/**
 * Issue (Model)
 *
 * ID contract:
 *  - New Issue has id == 0 (unsaved).
 *  - Repository assigns a persistent id (>0) exactly once on first save.
 *  - If an Issue already has id > 0, saving overwrites that existing record.
 *
 * Timestamp:
 *  - TimePoint is an int64 epoch milliseconds to avoid <chrono> in the header.
 */
class Issue {
 public:
  using TimePoint = std::int64_t;  // epoch ms (or 0 if unset)

 private:
  int id_{0};
  std::string author_id_;
  std::string title_;
  std::optional<int> description_comment_id_;
  std::optional<std::string> assigned_to_;
  std::vector<int> comment_ids_;
  TimePoint created_at_{0};

 public:
  Issue() = default;

  Issue(int id,
        std::string author_id,
        std::string title,
        TimePoint created_at = 0);

  // ---- id helpers ----
  bool hasPersistentId() const noexcept { return id_ > 0; }
  int getId() const noexcept { return id_; }
  void setIdForPersistence(int new_id);  // repo calls once (new_id > 0)

  // ---- accessors ----
  const std::string& getAuthorId() const noexcept { return author_id_; }
  const std::string& getTitle() const noexcept { return title_; }
  const std::optional<int>& getDescriptionCommentId() const noexcept {
    return description_comment_id_;
  }
  const std::optional<std::string>& getAssignedTo() const noexcept {
    return assigned_to_;
  }
  const std::vector<int>& getCommentIds() const noexcept {
    return comment_ids_;
  }
  TimePoint getTimestamp() const noexcept { return created_at_; }

  // ---- mutators / rules ----
  void setTitle(std::string new_title);          // non-empty
  void setDescriptionCommentId(int comment_id);  // auto-add to comment_ids

  void assignTo(std::string user_id) { assigned_to_ = std::move(user_id); }
  void unassign() { assigned_to_.reset(); }

  void addComment(int comment_id);               // >0, de-dup
  bool removeComment(int comment_id);            // clears description if needed
};

#endif  // ISSUE_HPP_
