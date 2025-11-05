#include "Issue.hpp"

// ---------------------------
// Constructors / validation
// ---------------------------

Issue::Issue(int id,
             std::string author_id,
             std::string title,
             TimePoint created_at)
    : id_{id},
      author_id_{std::move(author_id)},
      title_{std::move(title)},
      created_at_{created_at} {
  // Validate invariants
  if (id_ < 0) {
    throw std::invalid_argument("id must be >= 0");
  }
  if (author_id_.empty()) {
    throw std::invalid_argument("authorId must not be empty");
  }
  if (title_.empty()) {
    throw std::invalid_argument("title must not be empty");
  }
}

// ---------------------------
// Id helpers (persistence)
// ---------------------------

void Issue::setIdForPersistence(int new_id) {
  // Only assign once, and only positive ids are valid for persisted records
  if (hasPersistentId()) {
    throw std::logic_error("id already set");
  }
  if (new_id <= 0) {
    throw std::invalid_argument("new_id must be > 0");
  }
  id_ = new_id;
}

// ---------------------------
// Mutators / rules
// ---------------------------

void Issue::setTitle(std::string new_title) {
  // Enforce non-empty title at all times
  if (new_title.empty()) {
    throw std::invalid_argument("title must not be empty");
  }
  title_ = std::move(new_title);
}

void Issue::addComment(int comment_id) {
  // Add a comment id to the id list (de-dup)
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
  // Remove a comment id from the id list. If it was the description id,
  // clear it.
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
  // Link a description comment; ensure the id is tracked in comment_ids_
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

// --------------------------------------------
// Full Comment object support (in-memory store)
// --------------------------------------------

void Issue::addComment(const Comment& comment) {
  // Require persisted comment (id > 0)
  const int commentId = comment.getId();
  if (commentId <= 0) {
    throw std::invalid_argument("comment.id must be > 0");
  }

  // Upsert into comments_ by id
  auto it = std::find_if(
      comments_.begin(),
      comments_.end(),
      [commentId](const Comment& c) {
        return c.getId() == commentId;
      });

  if (it == comments_.end()) {
    comments_.push_back(comment);
  } else {
    *it = comment;  // replace with latest state
  }

  // Keep the id list in sync
  addComment(commentId);
}

void Issue::addComment(Comment&& comment) {
  // Require persisted comment (id > 0)
  const int commentId = comment.getId();
  if (commentId <= 0) {
    throw std::invalid_argument("comment.id must be > 0");
  }

  // Upsert (move) into comments_ by id
  auto it = std::find_if(
      comments_.begin(),
      comments_.end(),
      [commentId](const Comment& c) {
        return c.getId() == commentId;
      });

  if (it == comments_.end()) {
    comments_.push_back(std::move(comment));
  } else {
    *it = std::move(comment);
  }

  // Keep the id list in sync
  addComment(commentId);
}

const Comment* Issue::findCommentById(int id) const noexcept {
  // Read-only lookup by id; nullptr if not found
  auto it = std::find_if(
      comments_.begin(),
      comments_.end(),
      [id](const Comment& c) {
        return c.getId() == id;
      });
  return (it == comments_.end()) ? nullptr : &(*it);
}

Comment* Issue::findCommentById(int id) noexcept {
  // Mutable lookup by id; nullptr if not found
  auto it = std::find_if(
      comments_.begin(),
      comments_.end(),
      [id](Comment& c) {
        return c.getId() == id;
      });
  return (it == comments_.end()) ? nullptr : &(*it);
}

bool Issue::removeCommentById(int id) {
  // Remove from object store if present
  auto it = std::find_if(
      comments_.begin(),
      comments_.end(),
      [id](const Comment& c) {
        return c.getId() == id;
      });
  if (it != comments_.end()) {
    comments_.erase(it);
  }

  // Always try to remove from id list to keep both stores consistent.
  // This also clears description if it was pointing to 'id'.
  return removeComment(id);
}
