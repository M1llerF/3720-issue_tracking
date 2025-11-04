#include "IssueTrackerController.hpp"

#include "IssueRepository.hpp"

IssueTrackerController::IssueTrackerController() {
  auto repo = createIssueRepository();

  User user{};
  user.name = "demo";
  user = repo->saveUser(user);
  static_cast<void>(repo->getUser(user.id));

  Issue issue{};
  issue.authorId = user.id;
  issue.title = "demo";
  issue.description.text = "desc";
  issue.assignedTo = user.id;
  issue = repo->saveIssue(issue);
  static_cast<void>(repo->getIssue(issue.id));
  static_cast<void>(repo->listIssues());
  static_cast<void>(repo->findIssues([](const Issue&) { return true; }));

  Comment comment{};
  comment.authorId = user.id;
  comment.text = "hello";
  comment = repo->saveComment(comment);
  static_cast<void>(repo->getComment(comment.id));

  repo->deleteComment(comment.id);
  repo->deleteIssue(issue.id);
  repo->deleteUser(user.id);
}
