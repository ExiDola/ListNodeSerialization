#include "serializator.h"
#include <fstream>
#include <string>
#include <iostream>

void Serializator::FileReader(const std::string& inputPath, std::vector<NodeInfo>& nodesData) {
    std::ifstream txtfile(inputPath);
    if (!txtfile) {
        return;
    }
    std::string line;

    while (std::getline(txtfile, line)) {
        auto pos = line.find(';');
        if (pos == std::string::npos) continue;
        nodesData.push_back({line.substr(0, pos), std::stoi(line.substr(pos + 1))});
    }
    txtfile.close();
};

void Serializator::ListBuilder(const std::vector<NodeInfo>& nodesData, std::unordered_map<ListNode*, int>& nodeToIndex) {
    if (nodesData.empty()) {
        return;
    }
    std::unordered_map<int, ListNode*> indexToNode;
    this->head = new ListNode();
    indexToNode[0] = this->head;
    nodeToIndex[this->head] = 0;
    this->head->data = nodesData[0].data;

    ListNode* node = this->head;

    for (size_t i = 1; i < nodesData.size(); i++)
    {
        auto* nextNode = new ListNode();
        indexToNode[i] = nextNode;
        nodeToIndex[nextNode] = i;
        nextNode->data = nodesData[i].data;
        node->next = nextNode;
        nextNode->prev = node;
        node = nextNode;
    }

    node = this->head;
    for (size_t i = 0; i < nodesData.size(); i++)
    {
        int randIndex = nodesData[i].randIndex;
        if (randIndex != -1)
            node->rand = indexToNode[randIndex];
        node = node->next;
    }
};

void Serializator::BinFileWriter(const std::string& outputPath, const std::unordered_map<ListNode*, int>& nodeToIndex) {
    std::ofstream out(outputPath, std::ios::binary);

    ListNode* node = this->head;
    while (node != nullptr) {
        int len = node->data.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(int));
        out.write(node->data.c_str(), len);
        int randIndex = -1;
        if (node->rand) {
            randIndex = nodeToIndex.at(node->rand);
        }
        out.write(reinterpret_cast<const char*>(&randIndex), sizeof(randIndex));
        node = node->next;
    }

    out.close();
}

void Serializator::SerializeListNode(const std::string& inputPath, const std::string& outPath) {
    std::vector<NodeInfo> nodesData;
    std::unordered_map<ListNode*, int> nodeToIndex;
    FileReader(inputPath, nodesData);
    ListBuilder(nodesData, nodeToIndex);
    ListCouter(this->head);
    BinFileWriter(outPath, nodeToIndex);
}


void Serializator::ListCouter(ListNode* head) {
    ListNode* node = head;

    std::cout << "--------1-------" << std::endl;
    while (node!=nullptr) {
        std::cout << " | "<< node << " | " << node->data;
        if (node->prev !=nullptr) {
            std::cout << " | prev: " << node->prev;
        } else {
            std::cout << " | prev: " << "nullptr";
        }
        if (node->next !=nullptr) {
            std::cout << " | next: " << node->next;
        } else {
            std::cout << " | next: " << "nullptr";
        }
        if (node->rand !=nullptr) {
            std::cout << " | rand: " << node->rand;
        } else {
            std::cout << " | rand: " << "nullptr";
        }
        std::cout << " | " << std::endl;
        node = node->next;
    }
    std::cout << "--------2-------" << std::endl;
}