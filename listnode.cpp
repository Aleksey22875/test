#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <fstream>
#include <memory>


struct ListNode{
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;

    std::string data;
};

std::vector<std::unique_ptr<ListNode>> buildList(const std::string& filename){
    std::vector<std::unique_ptr<ListNode>> nodes;
    std::vector<int> randIndex;
    std::string line;

    std::ifstream in(filename);
    // читаем файл и создаём узлы
    while(std::getline(in, line)){
        size_t pos = line.find(';');

        if(pos == std::string::npos) continue;

        std::string text = line.substr(0, pos);
        int index = stoi(line.substr(pos + 1));

        auto node = std::make_unique<ListNode>();
        node->data = text;

        nodes.push_back(std::move(node));
        randIndex.push_back(index);

    }
    // строим структуру двусвязоного списка
    for(size_t i = 0; i < nodes.size(); i++){
        if(i > 0){
            nodes[i]->prev = nodes[i - 1].get();
        }
        if(i + 1 < nodes.size()){
            nodes[i]->next = nodes[i + 1].get();
        }
    }
    // востанавиливаем rand ссылки
    for (int i = 0; i < nodes.size(); i++) {
        if (randIndex[i] == -1) {
            nodes[i]->rand = nullptr;
        }else if(randIndex[i] >= 0 && randIndex[i] < nodes.size()){
            nodes[i]->rand = nodes[randIndex[i]].get();
        }else {
            nodes[i]->rand = nullptr;
        }
    }
    in.close();
    return nodes;
}

void serialize(const std::string& filename,
               const std::vector<std::unique_ptr<ListNode>>& nodes)
{
    std::ofstream out(filename, std::ios::binary);

    if (!out.is_open())
        return;

    size_t n = nodes.size();

    // пишем количество узлов
    out.write(reinterpret_cast<char*>(&n), sizeof(n));

    // пишем data всех узлов
    for (const auto& node : nodes) {
        size_t len = node->data.size();

        out.write(reinterpret_cast<char*>(&len), sizeof(len));
        out.write(node->data.data(), len);
    }

    //строим таблицу: указатель -> индекс
    std::unordered_map<ListNode*, int> indexMap;
    indexMap.reserve(nodes.size());

    for (int i = 0; i < (int)nodes.size(); i++) {
        indexMap[nodes[i].get()] = i;
    }

    //пишем rand индексы
    for (const auto& node : nodes) {

        int randIndex = -1;

        if (node->rand != nullptr) {
            randIndex = indexMap[node->rand];
        }

        out.write(reinterpret_cast<char*>(&randIndex), sizeof(randIndex));
    }
}

int main(){
    auto nodes = buildList("inlet.in");
    serialize("outlet.out", nodes);
    
    return 0;
}