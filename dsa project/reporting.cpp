#include "reporting.h"

void Reporting::insert(ReportNode*& node, std::string category, int count) {
    if (!node) {
        node = new ReportNode(category, count);
        return;
    }
    if (category < node->category)
        insert(node->left, category, count);
    else
        insert(node->right, category, count);
}

void Reporting::addReport(std::string category, int count) {
    insert(root, category, count);
}

void Reporting::inorder(ReportNode* node) {
    if (!node) return;
    inorder(node->left);
    std::cout << "Category: " << node->category << ", Count: " << node->count << std::endl;
    inorder(node->right);
}

void Reporting::displayReports() {
    inorder(root);
}
