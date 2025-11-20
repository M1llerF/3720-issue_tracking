#ifndef ISSUE_HPP_
#define ISSUE_HPP_

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "Comment.hpp"

/**
 * @brief Domain model for an issue.
 *
 * functions as aggregate root for Comments:
 *  - New Issue starts with id == 0; repository assigns > 0 via
 *    setIdForPersistence().
 *  - Comments are linked both as ids (for persistence) and as full objects
 *    (for in-memory use).
 */
class Issue {
 public:
  /// Timestamp type in epoch milliseconds.
  using TimePoint = std::int64_t;

 private:
  // Core fields
  int id_{0};              ///< 0 => new (not yet persisted)
  std::string author_id_;  ///< non-empty creator user id
  std::string title_;      ///< non-empty short summary

  // Relationships / metadata
  int description_comment_id_{0};  ///< 0 => none linked
  std::string assigned_to_;        ///< assignee user id; empty => none
  std::string status_{"To Be Done"};  ///< issue status

  // Persistence ids + in-memory object
  std::vector<int> comment_ids_;   ///< unique attached comment ids
  std::vector<Comment> comments_;  ///< stored Comment objects

  TimePoint created_at_{0};        ///< creation time; 0 => unknown

 public:
  /// @brief Default construct (id==0, empty fields).
  Issue() = default;

  /**
   * @brief Construct and validate an issue.
   * @param id          >= 0 (0 new; >0 persisted)
   * @param author_id   non-empty creator id
   * @param title       non-empty title
   * @param created_at  epoch ms (0 allowed for unknown)
   *
   * @throws std::invalid_argument for invalid arguments
   */
  Issue(int id,
        std::string author_id,
        std::string title,
        TimePoint created_at);

  // -------- id helpers (persistence) --------

  /**
   * @brief Check if issue has a persistent (non-zero) id.
   */
  bool hasPersistentId() const { return id_ > 0; }

  /**
   * @brief Get id (0 => not yet persisted).
   */
  int getId() const { return id_; }

  /**
   * @brief Assign persistent id exactly once.
   * @param new_id  > 0
   * @throws std::logic_error if id already set
   * @throws std::invalid_argument if new_id <= 0
   */
  void setIdForPersistence(int new_id);

  // -------- accessors --------

  /**
   * @brief Get creator user id.
   * @return non-empty author id.
   */
  const std::string& getAuthorId() const { return author_id_; }

  /**
   * @brief Get title.
   */
  const std::string& getTitle() const { return title_; }

  /**
   * @brief Set title (non-empty).
   * @throws std::invalid_argument if empty
   */
  void setTitle(std::string new_title);

  /**
   * @brief Get current assignee user id (empty => unassigned).
   */
  const std::string& getAssignedTo() const { return assigned_to_; }

  /**
   * @brief Assign to a user id (no validation at this layer).
   */
  void assignTo(std::string user_id) { assigned_to_ = std::move(user_id); }

  /**
   * @brief Remove any assignee.
   */
  void unassign() { assigned_to_.clear(); }

  /**
   * @brief Returns the current status value.
   */
  const std::string& getStatus() const { return status_; }

  /**
   * @brief Updates status.
   *
   * We keep it as a free string; valid values (e.g., "To Be Done",
   * "In Progress", "Done") are enforced at higher layers.
   */
  void setStatus(std::string status) { status_ = std::move(status); }

  /**
   * @brief Get id of the comment used as description (0 => none).
   */
  int getDescriptionCommentId() const { return description_comment_id_; }

  /**
   * @brief Whether there is a description comment linked.
   */
  bool hasDescriptionComment() const { return description_comment_id_ > 0; }

  /**
   * @brief Get list of comment ids.
   */
  const std::vector<int>& getCommentIds() const { return comment_ids_; }

  /**
   * @brief Add a comment id to comment_ids_ (de-duplicated).
   * @param comment_id  > 0
   * @throws std::invalid_argument if comment_id <= 0
   */
  void addComment(int comment_id);

  /**
   * @brief Remove comment id (and clear description link if needed).
   * @param comment_id id to remove
   * @return true if removed, false if id not present
   */
  bool removeComment(int comment_id);

  /**
   * @brief Set description comment id and ensure it's in comment_ids_.
   * @param comment_id  > 0
   * @throws std::invalid_argument if comment_id <= 0
   */
  void setDescriptionCommentId(int comment_id);

  // ------------ full Comment object management ------------

  /**
   * @brief Access stored comments (const).
   */
  const std::vector<Comment>& getComments() const { return comments_; }

  /**
   * @brief Access stored comments (non-const).
   */
  std::vector<Comment>& getComments() { return comments_; }

  /**
   * @brief Add/update a full Comment object (copy).
   *
   * Requires comment.getId() > 0, and the Issue is assumed persisted.
   *
   * @throws std::invalid_argument if comment id <= 0
   */
  void addComment(const Comment& comment);

  /**
   * @brief Add/update a full Comment object (move).
   *
   * Requires comment.getId() > 0, and the Issue is assumed persisted.
   *
   * @throws std::invalid_argument if comment id <= 0
   */
  void addComment(Comment&& comment);

  /**
   * @brief Find Comment by id (const).
   * @return pointer to Comment or nullptr if not found.
   */
  const Comment* findCommentById(int id) const noexcept;

  /**
   * @brief Find Comment by id (non-const).
   * @return pointer to Comment or nullptr if not found.
   */
  Comment* findCommentById(int id) noexcept;

  /**
   * @brief Remove a stored Comment object by id, and keep comment_ids_
   *        in sync (including description id).
   * @param id comment id
   * @return true if removed from either store; false if not found
   */
  bool removeCommentById(int id);

  /**
   * @brief Getter for creation time.
   * @return TimePoint epoch milliseconds
   */
  const TimePoint& getCreatedAt() const { return created_at_; }
};

#endif  // ISSUE_HPP_
