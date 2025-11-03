#ifndef COMMENT_HPP_
#define COMMENT_HPP_

#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>

class Comment {
 public:
  using TimePoint = std::int64_t;

 private:
  int id_{0};
  std::string author_id_;
  std::string text_;
  TimePoint timestamp_{0};

 public:
  Comment() = default;

  Comment(int id,
          std::string author_id,
          std::string text,
          TimePoint timestamp = 0)
      : id_{id},
        author_id_{std::move(author_id)},
        text_{std::move(text)},
        timestamp_{timestamp} {
    if (id_ < 0) {
      throw std::invalid_argument("id must be >= 0");
    }
    if (author_id_.empty()) {
      throw std::invalid_argument("authorId must not be empty");
    }
    if (text_.empty()) {
      throw std::invalid_argument("text must not be empty");
    }
  }

  bool hasPersistentId() const noexcept { return id_ > 0; }
  int getId() const noexcept { return id_; }
  void setIdForPersistence(int new_id) {
    if (hasPersistentId()) {
      throw std::logic_error("id already set");
    }
    if (new_id <= 0) {
      throw std::invalid_argument("new_id must be > 0");
    }
    id_ = new_id;
  }

  const std::string& getAuthor() const noexcept { return author_id_; }
  const std::string& getText() const noexcept { return text_; }
  TimePoint getTimeStamp() const noexcept { return timestamp_; }

  void setText(std::string new_text) {
    if (new_text.empty()) {
      throw std::invalid_argument("text must not be empty");
    }
    text_ = std::move(new_text);
  }

  void setTimeStamp(TimePoint ts) { timestamp_ = ts; }
};

#endif  // COMMENT_HPP_
