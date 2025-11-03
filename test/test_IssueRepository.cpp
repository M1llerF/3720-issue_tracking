#include "IssueRepository.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "../src/IssueRepository.cpp"

namespace {

bool titleContainsSave(const Issue& current) {
    return current.title.find("save") != std::string::npos;
}

} // namespace

std::unique_ptr<IssueRepository> makeRepository() {
    return std::make_unique<InMemoryIssueRepository>();
}

struct RepoFixture : ::testing::Test {
    std::unique_ptr<IssueRepository> repo;

    void SetUp() override {
        repo = makeRepository();
        ASSERT_NE(repo, nullptr);
    }
};

// === Users ===
TEST_F(RepoFixture, UserLifecycle) {
    User user{};
    user.name = "Glup";
    User created = repo->saveUser(user);
    EXPECT_GT(created.id, 0);
    EXPECT_EQ(created.name, "Glup");

    User retrieved = repo->getUser(created.id);
    EXPECT_EQ(retrieved.id, created.id);

    retrieved.name = "Glup Shatto";
    User updated = repo->saveUser(retrieved);
    EXPECT_EQ(updated.name, "Glup Shatto");

    User ghost{};
    ghost.id = 999999;
    ghost.name = "Ghost";
    EXPECT_THROW(repo->saveUser(ghost), std::invalid_argument);

    EXPECT_TRUE(repo->deleteUser(created.id));
    EXPECT_THROW(repo->getUser(created.id), std::invalid_argument);
}

// === Issues ===
TEST_F(RepoFixture, IssueLifecycle) {
    Issue draft{};
    draft.title = "Crash on save";
    draft.authorId = 7;
    Issue created = repo->saveIssue(draft);
    ASSERT_GT(created.id, 0);
    const int id = created.id;

    Issue issue = repo->getIssue(id);
    EXPECT_EQ(issue.title, "Crash on save");

    std::vector<Issue> allIssues = repo->listIssues();
    bool found = false;
    for (const Issue& candidate : allIssues) {
        if (candidate.id == id) {
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found);

    std::vector<Issue> matchingIssues = repo->findIssues(titleContainsSave);
    EXPECT_FALSE(matchingIssues.empty());

    issue.title = "Crash on save (Windows)";
    Issue updated = repo->saveIssue(issue);
    EXPECT_EQ(updated.title, "Crash on save (Windows)");

    Issue missing{};
    missing.id = 123456;
    missing.title = "Nope";
    EXPECT_THROW(repo->saveIssue(missing), std::invalid_argument);

    EXPECT_TRUE(repo->deleteIssue(id));
    EXPECT_THROW(repo->getIssue(id), std::invalid_argument);
}

// === Comments ===
TEST_F(RepoFixture, CommentLifecycle) {
    // Create an issue to associate with comment data
    Issue base{};
    base.title = "UI glitch";
    base.authorId = 3;
    Issue issue = repo->saveIssue(base);
    ASSERT_GT(issue.id, 0);

    Comment comment{};
    comment.authorId = 3;
    comment.text = "steps to repro";
    Comment savedComment = repo->saveComment(comment);
    ASSERT_GT(savedComment.id, 0);

    Comment retrieved = repo->getComment(savedComment.id);
    EXPECT_EQ(retrieved.text, "steps to repro");

    retrieved.text = "steps updated";
    Comment updated = repo->saveComment(retrieved);
    EXPECT_EQ(updated.text, "steps updated");

    Comment cmiss{};
    cmiss.id = 987654;
    cmiss.authorId = 3;
    cmiss.text = "nope";
    EXPECT_THROW(repo->saveComment(cmiss), std::invalid_argument);

    EXPECT_TRUE(repo->deleteComment(savedComment.id));
    EXPECT_THROW(repo->getComment(savedComment.id), std::invalid_argument);
}
