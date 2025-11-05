#include "gtest/gtest.h"

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "IssueRepository.hpp"

namespace {

Issue makeIssue(const std::string& author, const std::string& title) {
  return Issue{0, author, title, 0};
}

Comment makeComment(const std::string& author, const std::string& text) {
  return Comment{0, author, text, 0};
}

User makeUser(const std::string& name, const std::string& role) {
  return User{name, role};
}

class IssueRepositoryTest : public ::testing::Test {
 protected:
  std::unique_ptr<IssueRepository> repo;

  void SetUp() override { repo = createIssueRepository(); }
};

}  // namespace

// === Issue tests ===

TEST_F(IssueRepositoryTest, SaveAssignsIdAndPersistsIssue) {
  Issue draft = makeIssue("author-1", "Freeze on Save");
  Issue saved = repo->saveIssue(draft);

  ASSERT_GT(saved.getId(), 0);

  Issue fetched = repo->getIssue(saved.getId());
  EXPECT_EQ(fetched.getId(), saved.getId());
  EXPECT_EQ(fetched.getAuthorId(), "author-1");
  EXPECT_EQ(fetched.getTitle(), "Freeze on Save");
}

TEST_F(IssueRepositoryTest, SaveRejectsUnknownIssueId) {
  Issue ghost{999, "ghost", "Phantom", 0};
  EXPECT_THROW(repo->saveIssue(ghost), std::invalid_argument);
}

TEST_F(IssueRepositoryTest, UpdateExistingIssue) {
  Issue saved = repo->saveIssue(makeIssue("author", "Initial Title"));
  ASSERT_GT(saved.getId(), 0);

  saved.setTitle("Updated Title");
  repo->saveIssue(saved);

  Issue fetched = repo->getIssue(saved.getId());
  EXPECT_EQ(fetched.getTitle(), "Updated Title");
}

TEST_F(IssueRepositoryTest, DeleteIssueRemovesIt) {
  Issue saved = repo->saveIssue(makeIssue("author", "To Delete"));
  const int id = saved.getId();

  ASSERT_TRUE(repo->deleteIssue(id));
  EXPECT_FALSE(repo->deleteIssue(id));
  EXPECT_THROW(repo->getIssue(id), std::invalid_argument);
}

TEST_F(IssueRepositoryTest, ListIssuesAndFindByPredicate) {
  repo->saveIssue(makeIssue("author-1", "Crash on Save"));
  repo->saveIssue(makeIssue("author-2", "Minor UI Glitch"));

  std::vector<Issue> all = repo->listIssues();
  EXPECT_EQ(all.size(), 2u);

  auto matches = repo->findIssues([](const Issue& issue) {
    return issue.getTitle().find("Crash") != std::string::npos;
  });
  ASSERT_EQ(matches.size(), 1u);
  EXPECT_EQ(matches[0].getTitle(), "Crash on Save");
}

TEST_F(IssueRepositoryTest, FindIssuesByAssignee) {
  Issue assigned = makeIssue("author", "Assigned Bug");
  assigned.assignTo("devA");
  repo->saveIssue(assigned);

  Issue other = makeIssue("author", "Other Bug");
  other.assignTo("devB");
  repo->saveIssue(other);

  Issue unassigned = makeIssue("author", "Unassigned Bug");
  repo->saveIssue(unassigned);

  std::vector<Issue> devAIssues = repo->findIssues("devA");
  ASSERT_EQ(devAIssues.size(), 1u);
  EXPECT_EQ(devAIssues[0].getAssignedTo(), "devA");
  EXPECT_EQ(devAIssues[0].getTitle(), "Assigned Bug");
}

TEST_F(IssueRepositoryTest, ListAllUnassignedIssues) {
  Issue assigned = makeIssue("author", "In Progress Bug");
  assigned.assignTo("devB");
  repo->saveIssue(assigned);

  repo->saveIssue(makeIssue("author", "Unassigned A"));
  repo->saveIssue(makeIssue("author", "Unassigned B"));

  std::vector<Issue> unassigned = repo->listAllUnassigned();
  ASSERT_EQ(unassigned.size(), 2u);
  for (const auto& issue : unassigned) {
    EXPECT_FALSE(issue.hasAssignee());
  }
}

// === Comment tests ===

TEST_F(IssueRepositoryTest, SaveAssignsIdAndPersistsComment) {
  Comment draft = makeComment("author", "Repro steps");
  Comment saved = repo->saveComment(draft);

  ASSERT_GT(saved.getId(), 0);
  Comment fetched = repo->getComment(saved.getId());
  EXPECT_EQ(fetched.getText(), "Repro steps");
  EXPECT_EQ(fetched.getAuthor(), "author");
}

TEST_F(IssueRepositoryTest, SaveRejectsUnknownCommentId) {
  Comment ghost{77, "author", "Ghost comment", 0};
  EXPECT_THROW(repo->saveComment(ghost), std::invalid_argument);
}

TEST_F(IssueRepositoryTest, UpdateExistingComment) {
  Comment saved = repo->saveComment(makeComment("author", "Original text"));
  saved.setText("Updated text");
  repo->saveComment(saved);

  EXPECT_EQ(repo->getComment(saved.getId()).getText(), "Updated text");
}

TEST_F(IssueRepositoryTest, DeleteCommentRemovesIt) {
  Comment saved = repo->saveComment(makeComment("author", "Temporary"));
  const int id = saved.getId();

  ASSERT_TRUE(repo->deleteComment(id));
  EXPECT_FALSE(repo->deleteComment(id));
  EXPECT_THROW(repo->getComment(id), std::invalid_argument);
}

// === User tests ===

TEST_F(IssueRepositoryTest, SaveAndFetchUser) {
  User saved = repo->saveUser(makeUser("glup", "developer"));
  EXPECT_EQ(saved.getName(), "glup");
  EXPECT_EQ(saved.getRole(), "developer");

  User fetched = repo->getUser("glup");
  EXPECT_EQ(fetched.getName(), "glup");
  EXPECT_EQ(fetched.getRole(), "developer");

  fetched.setRole("lead");
  repo->saveUser(fetched);
  EXPECT_EQ(repo->getUser("glup").getRole(), "lead");
}

TEST_F(IssueRepositoryTest, SaveUserRejectsEmptyName) {
  User invalidUser = makeUser("", "role");
  EXPECT_THROW(repo->saveUser(invalidUser), std::invalid_argument);
}

TEST_F(IssueRepositoryTest, DeleteUserRemovesIt) {
  repo->saveUser(makeUser("yaddle", "qa"));

  EXPECT_TRUE(repo->deleteUser("yaddle"));
  EXPECT_FALSE(repo->deleteUser("yaddle"));
  EXPECT_THROW(repo->getUser("yaddle"), std::invalid_argument);
}

TEST_F(IssueRepositoryTest, ListAllUsersReturnsAllSavedUsers) {
  repo->saveUser(makeUser("glup", "dev"));
  repo->saveUser(makeUser("charlie", "qa"));

  std::vector<User> users = repo->listAllUsers();
  ASSERT_EQ(users.size(), 2u);

  std::vector<std::string> names;
  names.reserve(users.size());
  for (auto user : users) {
    names.push_back(user.getName());
  }
  std::sort(names.begin(), names.end());
  EXPECT_EQ(names[0], "glup");
  EXPECT_EQ(names[1], "charlie");
}
