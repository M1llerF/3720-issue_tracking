#include "gtest/gtest.h"
#include "Issue.hpp"
#include "Comment.hpp"

using std::string;

// -------------------------------
// Basic construction & ID contract
// -------------------------------

TEST(IssueModel, NewIssue_IdZero_HasNoPersistentId) {
  Issue is{0, "u1", "Crash on save", 0};
  EXPECT_FALSE(is.hasPersistentId());
  EXPECT_EQ(is.getId(), 0);
  EXPECT_EQ(is.getAuthorId(), "u1");
  EXPECT_EQ(is.getTitle(), "Crash on save");
}

TEST(IssueModel, SetIdForPersistence_OnceOnly_PositiveOnly) {
  Issue is{0, "u1", "T", 0};
  is.setIdForPersistence(101);
  EXPECT_TRUE(is.hasPersistentId());
  EXPECT_EQ(is.getId(), 101);

  EXPECT_THROW(is.setIdForPersistence(202), std::logic_error);      // second time
  EXPECT_THROW(Issue{ -1, "u", "t", 0 }, std::invalid_argument);    // ctor guard
  EXPECT_THROW(is.setIdForPersistence(0), std::invalid_argument);   // non-positive
}

// -------------------------------
// Title rules
// -------------------------------

TEST(IssueModel, SetTitle_RejectsEmpty) {
  Issue is{0, "u1", "T", 0};
  EXPECT_NO_THROW(is.setTitle("New title"));
  EXPECT_EQ(is.getTitle(), "New title");
  EXPECT_THROW(is.setTitle(""), std::invalid_argument);
}

// -------------------------------
// ID-only comment list behavior
// -------------------------------

TEST(IssueModel, AddCommentId_DeDup_And_Validation) {
  Issue is{0, "u1", "T", 0};
  EXPECT_THROW(is.addComment(0), std::invalid_argument);
  EXPECT_THROW(is.addComment(-5), std::invalid_argument);

  is.addComment(10);
  is.addComment(10);  // de-dup
  ASSERT_EQ(is.getCommentIds().size(), 1u);
  EXPECT_EQ(is.getCommentIds()[0], 10);
}

TEST(IssueModel, SetDescription_AddsIdIfMissing) {
  Issue is{0, "u1", "T", 0};
  EXPECT_FALSE(is.hasDescriptionComment());
  is.setDescriptionCommentId(42);   // should also add 42 to ID list
  EXPECT_TRUE(is.hasDescriptionComment());
  EXPECT_EQ(is.getDescriptionCommentId(), 42);
  ASSERT_EQ(is.getCommentIds().size(), 1u);
  EXPECT_EQ(is.getCommentIds()[0], 42);
}

TEST(IssueModel, RemoveComment_ClearsDescriptionIfThatId) {
  Issue is{0, "u1", "T", 0};
  is.addComment(7);
  is.setDescriptionCommentId(7);
  EXPECT_TRUE(is.hasDescriptionComment());

  EXPECT_TRUE(is.removeComment(7));
  EXPECT_FALSE(is.hasDescriptionComment());
  EXPECT_TRUE(is.getCommentIds().empty());

  EXPECT_FALSE(is.removeComment(7));  // already removed
}

// -------------------------------------
// Full Comment object API (new methods)
// -------------------------------------

TEST(IssueModel, AddCommentObject_StoresAndSyncsIds) {
  Issue is{0, "u1", "T", 0};

  // Persisted comment (id > 0)
  Comment c{0, "u2", "first text", 0};
  c.setIdForPersistence(101);

  // Add object — should appear in objects and ids
  is.addComment(c);
  ASSERT_EQ(is.getComments().size(), 1u);
  EXPECT_EQ(is.getComments()[0].getId(), 101);
  EXPECT_EQ(is.getComments()[0].getAuthor(), "u2");
  EXPECT_EQ(is.getComments()[0].getText(), "first text");

  ASSERT_EQ(is.getCommentIds().size(), 1u);
  EXPECT_EQ(is.getCommentIds()[0], 101);

  // Update same id with new text (replace existing)
  Comment updated{101, "u2", "updated text", 0};  // directly constructed with id>0 ok
  is.addComment(updated);
  ASSERT_EQ(is.getComments().size(), 1u);
  EXPECT_EQ(is.getComments()[0].getText(), "updated text");
}

TEST(IssueModel, FindCommentById_ConstAndMutable) {
  Issue is{0, "u1", "T", 0};
  Comment c1{0, "a", "x", 0}; c1.setIdForPersistence(5);
  Comment c2{0, "b", "y", 0}; c2.setIdForPersistence(6);
  is.addComment(c1);
  is.addComment(c2);

  // const lookup
  const Issue& cis = is;
  const Comment* pc = cis.findCommentById(6);
  ASSERT_NE(pc, nullptr);
  EXPECT_EQ(pc->getAuthor(), "b");

  // mutable lookup and mutate in place
  Comment* pm = is.findCommentById(5);
  ASSERT_NE(pm, nullptr);
  pm->setText("mutated");
  const Comment* pc2 = cis.findCommentById(5);
  ASSERT_NE(pc2, nullptr);
  EXPECT_EQ(pc2->getText(), "mutated");

  // missing
  EXPECT_EQ(cis.findCommentById(999), nullptr);
}

TEST(IssueModel, RemoveCommentById_RemovesObjectsAndIds_AndClearsDescription) {
  Issue is{0, "u1", "T", 0};
  Comment c{0, "u2", "desc", 0}; c.setIdForPersistence(77);
  is.addComment(c);
  is.setDescriptionCommentId(77);

  ASSERT_TRUE(is.hasDescriptionComment());
  ASSERT_EQ(is.getComments().size(), 1u);
  ASSERT_EQ(is.getCommentIds().size(), 1u);

  EXPECT_TRUE(is.removeCommentById(77));  // removes from both stores
  EXPECT_FALSE(is.hasDescriptionComment());
  EXPECT_TRUE(is.getComments().empty());
  EXPECT_TRUE(is.getCommentIds().empty());

  // Removing again returns false
  EXPECT_FALSE(is.removeCommentById(77));
}

// -------------------------------
// Assignee helpers
// -------------------------------

TEST(IssueModel, AssignAndUnassign) {
  Issue is{0, "u1", "T", 0};
  EXPECT_FALSE(is.hasAssignee());
  is.assignTo("agent007");
  EXPECT_TRUE(is.hasAssignee());
  EXPECT_EQ(is.getAssignedTo(), "agent007");
  is.unassign();
  EXPECT_FALSE(is.hasAssignee());
  EXPECT_TRUE(is.getAssignedTo().empty());
}
