#include <stdio.h>
#include <iostream>
#include <list>
#include <cstring> // strcmp用
using namespace std;

void PrintStations(const list<const char*>& stations, int year) {
    cout << "Yamanote Line (" << year << "):" << endl;
    for (const auto& s : stations) {
        cout << s << " ";
    }
    cout << "\n" << endl;
}

int main() {
    // 1970年の駅（東京から時計回り、西日暮里なし）
    list<const char*> yamanote1970 = {
        "Tokyo", "Kanda", "Akihabara", "Okachimachi", "Ueno", "Uguisudani",
        "Nippori", "Tabata", "Komagome", "Sugamo", "Otsuka", "Ikebukuro",
        "Mejiro", "Takadanobaba", "Shin-Okubo", "Shinjuku", "Yoyogi",
        "Harajuku", "Shibuya", "Ebisu", "Meguro", "Gotanda", "Osaki",
        "Shinagawa", "Tamachi", "Hamamatsucho", "Shimbashi", "Yurakucho"
    };

    // 1971年以降 (2019年構成) → 西日暮里追加
    list<const char*> yamanote2019 = yamanote1970;
    {
        auto itr = yamanote2019.begin();
        while (itr != yamanote2019.end()) {
            if (strcmp(*itr, "Nippori") == 0) {
                ++itr;
                yamanote2019.insert(itr, "Nishi-Nippori"); // 挿入
                break;
            }
            ++itr;
        }
    }

    // 2020年以降 (2022年構成) → 高輪ゲートウェイ追加
    list<const char*> yamanote2022 = yamanote2019;
    {
        auto itr = yamanote2022.begin();
        while (itr != yamanote2022.end()) {
            if (strcmp(*itr, "Shinagawa") == 0) {
                ++itr;
                yamanote2022.insert(itr, "Takanawa Gateway"); // 挿入
                break;
            }
            ++itr;
        }
    }

    // 表示
    PrintStations(yamanote1970, 1970);
    PrintStations(yamanote2019, 2019);
    PrintStations(yamanote2022, 2022);

    return 0;
}
