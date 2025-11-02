// include/models.hpp
// Temp for IssueRepository creation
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
  int authorId = 0;          // user id
  std::string text;
  std::time_t timestamp = 0; // use std::time(nullptr) at creation
};

struct Issue {
  int id = 0;
  int authorId = 0;                 // creator user id
  std::string title;
  Comment description;              // “Comment #1”
  std::optional<int> assignedTo;    // user id or std::nullopt
  std::vector<Comment> comments;    // additional comments (not description)
};
