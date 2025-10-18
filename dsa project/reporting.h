#ifndef REPORTING_H
#define REPORTING_H

#include <iostream>
#include <string>

struct ReportNode {
    std::string category;
    int count;
    ReportNode* left;
    ReportNode* right;

    ReportNode(std::string c, int cnt) : category(c), count(cnt), left(nullptr), right(nullptr) {}
};

class Reporting {
private:
    ReportNode* root;
    void insert(ReportNode*& node, std::string category, int count);
    void inorder(ReportNode* node);

public:
    Reporting() : root(nullptr) {}
    void addReport(std::string category, int count);  // Renamed method
    void displayReports();  // Renamed method
};

#endif
