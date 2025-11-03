#include <gtest/gtest.h>
#include "Comment.hpp"

TEST(Comment, ConstructNewWithIdZero) {
  Comment c{0, "u7", "first!", /*ts*/ 0};
  EXPECT_EQ(c.getId(), 0);
  EXPECT_STREQ(c.getAuthor().c_str(), "u7");
  EXPECT_STREQ(c.getText().c_str(), "first!");
  EXPECT_EQ(c.getTimeStamp(), 0);
}

TEST(Comment, RepoAssignsIdOnce) {
  Comment c{0, "u1", "assign id"};
  EXPECT_FALSE(c.hasPersistentId());
  c.setIdForPersistence(55);
  EXPECT_TRUE(c.hasPersistentId());
  EXPECT_EQ(c.getId(), 55);
  EXPECT_THROW(c.setIdForPersistence(66), std::logic_error);
}

TEST(Comment, TextValidation) {
  Comment c{0, "u1", "ok"};
  EXPECT_NO_THROW(c.setText("updated"));
  EXPECT_STREQ(c.getText().c_str(), "updated");
  EXPECT_THROW(c.setText(""), std::invalid_argument);
}

TEST(Comment, TimestampSet) {
  Comment c{0, "u1", "t", /*ts*/ 0};
  c.setTimeStamp(123456789);
  EXPECT_EQ(c.getTimeStamp(), 123456789);
}
