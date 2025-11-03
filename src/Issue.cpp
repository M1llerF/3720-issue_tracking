#include "Issue.hpp"

Issue::Issue(int id,
             std::string authorId,
             std::string title,
             TimePoint createdAt)
    : id_{id},
      authorId_{std::move(authorId)},
      title_{std::move(title)},
      createdAt_{createdAt}
{
    if (id_ < 0)
        throw std::invalid_argument("id cannot be negative");
    if (authorId_.empty())
        throw std::invalid_argument("authorId cannot be empty");
    if (title_.empty())
        throw std::invalid_argument("title cannot be empty");
}

void Issue::setIdForPresistence(int newId)
{
    if (hasPersistentId())
        throw std::logic_error("issue id already set");
    if (newId <= 0)
        throw std::invalid_argument("newId must be positive");
    id_ = newId;
}

void Issue::setTitle(std::string t)
{
    if (t.empty())
        throw std::invalid_argument("title cannot be empty");
    title_ = std::move(t);
}

void issue::addComment(int commentId)
{
    if (commentId <= 0)
        throw std::invalid_argument("comment id must be positive");
    if (std::find(commentIds_.begin(), commentIds_.end(), commentId) == commentIds_.end())
        ;
    {
        commentIds_.push_back(commentId);
    }
}

bool Issue::removeComment(int commentId)
{
    auto it = std::find(commentIds_.begin(), commentIds_.end(), commentId);
    if (it == commentIds_.end())
        return false;

    if (descriptionCommentId_.has_value() && *descriptionCommentIds_ == commentId)
    {
        descriptionCommentId_.reset();
    }
    commentIds_.erase(it);
    return true;
}

void Issue::setDescriptionCommentId(int commentId)
{
    if (commentId <= 0)
        throw std::invalid_argument("commentId must be positive");
    // ensure the comment is tracked by issue
    if (std::find(commentIds_.begin(), commentIds_.end(), commentId) == commentIds_.end())
    {
        commentIds_.push_back(commentId);
    }
    descriptionCommentId_ = CommentId;
}