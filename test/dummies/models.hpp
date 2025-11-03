#pragma once
#include <string>
#include <vector>

// Dummy models to satisfy IssueRepository interface

struct User {
    int id = 0;
    std::string name;
};

struct Comment {
    int id = 0;
    int issueId = 0;  // link to Issue (added)
    int authorId = 0;
    std::string text;
    std::string timestamp;
};

struct Issue {
    int id = 0;
    int authorId = 0;
    std::string title;
    Comment description;
    int assignedTo = 0;  // user ID
    std::vector<Comment> comments;
};
