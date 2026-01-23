#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <thread>
#include <mutex>

std::vector<std::vector<int>> mapData;
std::mutex mapMutex;
bool isLoaded = false;

// CSV読み込み処理（別スレッド）
void LoadCSV(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "CSVファイルを開けません\n";
        return;
    }

    std::vector<std::vector<int>> tempMap;
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string cell;
        std::vector<int> row;

        while (std::getline(ss, cell, ',')) {
            row.push_back(std::stoi(cell));
        }
        tempMap.push_back(row);
    }

    // 共有データをロックして代入
    {
        std::lock_guard<std::mutex> lock(mapMutex);
        mapData = tempMap;
        isLoaded = true;
    }
}

// マップチップ描画
void DrawMap()
{
    std::lock_guard<std::mutex> lock(mapMutex);

    for (const auto& row : mapData) {
        for (int chip : row) {
            if (chip == 0) std::cout << ".";
            else if (chip == 1) std::cout << "#";
            else std::cout << "?";
        }
        std::cout << "\n";
    }
}

int main()
{
    // CSV読み込みを別スレッドで実行
    std::thread loadThread(LoadCSV, "map.csv");

    // 読み込み完了を待つ
    while (true) {
        {
            std::lock_guard<std::mutex> lock(mapMutex);
            if (isLoaded) break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    // 描画
    DrawMap();

    loadThread.join();
    return 0;
}
