#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

// 判定関数のプロトタイプ宣言
void ShowResult(int roll, int userGuess);

// 遅延実行関数
void DelayReveal(void (*fn)(int, int), unsigned int delayMs, int roll, int userGuess) {
    Sleep(delayMs);           // 指定ミリ秒だけ待つ
    fn(roll, userGuess);      // 指定の関数を呼び出す
}

// サイコロの出目を決定する関数
int roll_dice() {
    // ランダム関数で1～6のどれかを返す
    return rand() % 6 + 1;
}

// 結果表示関数（判定処理）
void ShowResult(int roll, int userGuess) {
    printf("出目は %d でした。\n", roll);

    // 奇数・偶数の判定
    if ((roll % 2 == 1 && userGuess == 1) || (roll % 2 == 0 && userGuess == 0)) {
        printf("正解です！\n");
    } else {
        printf("不正解です。\n");
    }
}

// メイン関数
int main() {
    // 乱数の初期化
    srand((unsigned)time(NULL));

    int userGuess;

    // ユーザー入力
    printf("奇数＝1、偶数＝0 を入力してください：");
    scanf_s("%d", &userGuess);

    // 出目を生成
    int roll = roll_dice();

    // 遅延実行関数を使って3秒後に結果を表示
    DelayReveal(ShowResult, 3000, roll, userGuess);

    return 0;
}
