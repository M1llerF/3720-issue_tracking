#include "Issue.hpp"

// ---------------------------
// ctors / validation
// ---------------------------

Issue::Issue(int id,
             std::string author_id,
             std::string title,
             TimePoint created_at,
             std::string status)
    : id_{id},
      author_id_{std::move(author_id)},
      title_{std::move(title)},
      status_{std::move(status)},
      created_at_{created_at} {
  if (id_ < 0) {
    throw std::invalid_argument("id must be >= 0");
  }
  if (author_id_.empty()) {
    throw std::invalid_argument("authorId must not be empty");
  }
  if (title_.empty()) {
    throw std::invalid_argument("title must not be empty");
  }
  if (status_.empty()) {
    throw std::invalid_argument("status must not be empty");
  }
}

// ---------------------------
// id helpers (persistence)
// ---------------------------

void Issue::setIdForPersistence(int new_id) {
  if (hasPersistentId()) {
    throw std::logic_error("id already set");
  }
  if (new_id <= 0) {
    throw std::invalid_argument("new_id must be > 0");
  }
  id_ = new_id;
}

// ---------------------------
// mutators / rules
// ---------------------------

void Issue::setTitle(std::string new_title) {
  if (new_title.empty()) {
    throw std::invalid_argument("title must not be empty");
  }
  title_ = std::move(new_title);
}

void Issue::setStatus(const std::string& status) {
  if (status.empty()) {
    throw std::invalid_argument("status must not be empty");
  }
  status_ = status;
}

void Issue::addComment(int comment_id) {
  if (comment_id <= 0) {
    throw std::invalid_argument("comment_id must be > 0");
  }
  auto it =
      std::find(comment_ids_.begin(), comment_ids_.end(), comment_id);
  if (it == comment_ids_.end()) {
    comment_ids_.push_back(comment_id);
  }
}

bool Issue::removeComment(int comment_id) {
  auto it =
      std::find(comment_ids_.begin(), comment_ids_.end(), comment_id);
  if (it == comment_ids_.end()) {
    return false;
  }
  if (description_comment_id_ == comment_id) {
    description_comment_id_ = 0;  // clear description link
  }
  comment_ids_.erase(it);
  return true;
}

void Issue::setDescriptionCommentId(int comment_id) {
  if (comment_id <= 0) {
    throw std::invalid_argument("comment_id must be > 0");
  }
  auto it =
      std::find(comment_ids_.begin(), comment_ids_.end(), comment_id);
  if (it == comment_ids_.end()) {
    comment_ids_.push_back(comment_id);
  }
  description_comment_id_ = comment_id;
}

// ---------------------------
// full Comment object API
// ---------------------------

void Issue::addComment(const Comment& comment) {
  if (!comment.hasPersistentId()) {
    throw std::invalid_argument("Comment must have a persistent id");
  }
  addComment(comment.getId());
  comments_.push_back(comment);
}

void Issue::addComment(Comment&& comment) {
  if (!comment.hasPersistentId()) {
    throw std::invalid_argument("Comment must have a persistent id");
  }
  addComment(comment.getId());
  comments_.push_back(std::move(comment));
}

const Comment* Issue::findCommentById(int id) const noexcept {
  for (const auto& c : comments_) {
    if (c.getId() == id) {
      return &c;
    }
  }
  return nullptr;
}

Comment* Issue::findCommentById(int id) noexcept {
  for (auto& c : comments_) {
    if (c.getId() == id) {
      return &c;
    }
  }
  return nullptr;
}

bool Issue::removeStoredComment(int id) {
  bool removed = false;

  // Remove from comments_ vector
  auto it = std::remove_if(comments_.begin(), comments_.end(),
                           [id](const Comment& c) { return c.getId() == id; });
  if (it != comments_.end()) {
    comments_.erase(it, comments_.end());
    removed = true;
  }

  // Remove from comment_ids_ vector
  auto idIt = std::remove(comment_ids_.begin(), comment_ids_.end(), id);
  if (idIt != comment_ids_.end()) {
    comment_ids_.erase(idIt, comment_ids_.end());
    removed = true;
  }

  // Clear description if it pointed to this id
  if (description_comment_id_ == id) {
    description_comment_id_ = 0;
  }

  return removed;
}
