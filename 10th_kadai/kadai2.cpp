#include <iostream>
#include <cstdlib>    // system
#include <unistd.h>   // usleep
using namespace std;

const int H = 20;     // 高さ
const int W = 20;     // 幅
const int T = 100;    // 最終時刻

int main() {
    int board[H][W], nxt[H][W];

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            board[y][x] = 0;
        }
    }


    // 初期状態:グライダー
    board[0][1] = 1; board[1][2] = 1;
    board[2][0] = 1; board[2][1] = 1; board[2][2] = 1;

    for (int t = 0; t <= T; t++) {
        system("clear");
        int alive = 0;                                  // 追加機能:生存数を表示できるようにする。
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (board[y][x] == 1) alive++;          
            }
        }
        cout << "time " << t << "  生存数: " << alive << endl;   
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (board[y][x] == 1) {
                    cout << '#';
                } else {
                    cout << '.';
                }
            }
            cout << endl;
        }
        usleep(100000);   // 0.1秒待つ


        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                int count = 0;
                for (int v = y - 1; v <= y + 1; v++) {
                    for (int u = x - 1; u <= x + 1; u++) {
                        if (v < 0 || v >= H || u < 0 || u >= W) continue;  // 盤面の外は死
                        if (v == y && u == x) continue;                    // 自分自身は数えない
                        if (board[v][u] == 1) count++;
                    }
                }
                if (board[y][x] == 0) {
                    if (count == 3) nxt[y][x] = 1;
                    else            nxt[y][x] = 0;
                } else {
                    if (count == 2 || count == 3) nxt[y][x] = 1;
                    else                          nxt[y][x] = 0;
                }
            }
        }

        // ★追加:今の盤面と次の盤面が1マスでも違うか調べる
        bool changed = false;
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (board[y][x] != nxt[y][x]) changed = true;
            }
        }
        if (!changed) {
            cout << "時刻 " << t << " で安定しました(これ以降は変化しません)" << endl;
            break;                                      // ループを抜けて終了
        }

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                board[y][x] = nxt[y][x];
            }
        }
    }
    return 0;
}