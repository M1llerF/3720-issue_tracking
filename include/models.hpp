//TODO(foum3720): Delete once real implementations added for IssueRepository creation
// include/models.hpp
#pragma once
#include <string>
#include <vector>
#include <optional>
#include <ctime>

struct User {
  int id = 0;
  std::string name;
};

struct Comment {
  int id = 0;
  int authorId = 0;
  std::string text;
  std::time_t timestamp = 0;
};

struct Issue {
  int id = 0;
  int authorId = 0;
  std::string title;
  Comment description;
  int assignedTo;
  std::vector<Comment> comments;
};
