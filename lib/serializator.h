#ifndef SERIALIZATOR_H
#define SERIALIZATOR_H

#include "../model/struct.h"
#include <string>
#include <vector>
#include <unordered_map>

struct NodeInfo{
    std::string data;
    int randIndex;
};

class Serializator {
    public:
        void SerializeListNode(const std::string& inputPath, const std::string& outPath);
        void ListBuilder(const std::vector<NodeInfo>& nodesData, std::unordered_map<ListNode*, int>& nodeToIndex);
        void FileReader(const std::string& inputPath, std::vector<NodeInfo>& nodesData);
        void BinFileWriter(const std::string& outputPath, const std::unordered_map<ListNode*, int>& nodeToIndex);
        void ListCouter(ListNode* head);

    private:
        ListNode* head = nullptr;

    public:
        ~Serializator(){
            ListNode* current = head;
            while (current != nullptr)
            {
                ListNode* next = current->next;
                delete current;
                current = next;
            }
        }
};

#endif
