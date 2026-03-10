#ifndef LISTNODE_H
#define LISTNODE_H
#include <string>

struct ListNode { // ListNode модифицировать нельзя
    ListNode* prev = nullptr; // указатель на предыдущий элемент или nullptr
    ListNode* next = nullptr;
    ListNode* rand = nullptr; // указатель на произвольный элементданного списка, либо `nullptr`
    std::string data; // произвольные пользовательские данные
};

#endif
