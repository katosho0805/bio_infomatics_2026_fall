#include <iostream>
#include <fstream>
#include <random>     // 乱数
#include <cmath>      // pow
using namespace std;

const int H = 50;
const int W = 50;
const double BETA  = 0.3;    // 感染する確率
const double GAMMA = 0.05;   // 回復する確率

enum State { S = 0, I, R };

int main() {
    random_device rnd;
    mt19937 mt(rnd());
    uniform_int_distribution<> posY(1, H);      // 内側だけ
    uniform_int_distribution<> posX(1, W);
    uniform_real_distribution<> randomProbability(0.0, 1.0);

    // 外側1周分を足して 52×52(外堀はずっとS)
    int board[H+2][W+2], nextBoard[H+2][W+2];

    // ① 初期化:外堀も含めて全部S
    for (int y = 0; y < H+2; y++) {
        for (int x = 0; x < W+2; x++) {
            board[y][x] = S;
            nextBoard[y][x] = S;
        }
    }

    // ② 内側のランダムな2か所をIにする
    int placed = 0;
    while (placed < 2) {
        int y = posY(mt), x = posX(mt);
        if (board[y][x] == S) {                 // まだSの場所なら
            board[y][x] = I;
            placed++;
        }
    }

    ofstream fout("sir.csv");
    fout << "t,S,I,R" << endl;

    int t = 0;
    while (true) {
        // ③ 内側の S, I, R の個数を数える
        int cntS = 0, cntI = 0, cntR = 0;
        for (int y = 1; y <= H; y++) {
            for (int x = 1; x <= W; x++) {
                if (board[y][x] == S)      cntS++;
                else if (board[y][x] == I) cntI++;
                else                       cntR++;
            }
        }

        // ④ 割合をファイルに書く
        fout << t << "," << (double)cntS / (H*W) << "," << (double)cntI / (H*W)<< "," << (double)cntR / (H*W) << endl;

        // ⑤ 感染者がいなくなったら終了
        if (cntI == 0) break;

        // ⑥ 次の状態を作る(内側だけ)
        for (int y = 1; y <= H; y++) {
            for (int x = 1; x <= W; x++) {
                if (board[y][x] == S) {
                    // 周り8マスのIを数える(外堀があるので範囲の判定は不要)
                    int n = 0;
                    for (int v = y - 1; v <= y + 1; v++) {
                        for (int u = x - 1; u <= x + 1; u++) {
                            if (board[v][u] == I) n++;          // Iなら数える
                        }
                    }

                    double p = 1 - pow(1 - BETA, n);      // 1-(1-β)^n

                    if (randomProbability(mt) < p) nextBoard[y][x] = I;
                    else              nextBoard[y][x] = S;
                } else if (board[y][x] == I) {
                    double randomValue = randomProbability(mt);  // 乱数は1回だけ
                    if (randomValue < GAMMA) {
                        nextBoard[y][x] = R;
                    } else {
                        nextBoard[y][x] = I;  // γの確率でR、それ以外はI
                    }
                } else {
                    nextBoard[y][x] = R;                        // Rは変わらない
                }
            }
        }

        // ⑦ nextBoard を board に写す(内側だけ)
        for (int y = 1; y <= H; y++) {
            for (int x = 1; x <= W; x++) {
                board[y][x] = nextBoard[y][x];
            }
        }
        t++;
    }

    fout.close();
    cout << "終了: t = " << t << endl;
    return 0;
}