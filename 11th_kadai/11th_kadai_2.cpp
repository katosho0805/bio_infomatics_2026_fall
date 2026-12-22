#include <iostream>
#include <fstream>
#include <random>     // 乱数
#include <cmath>      // pow
using namespace std;

const int H = 50;
const int W = 50;
const double BETA  = 0.3;    // 感染する確率
const double GAMMA = 0.05;   // 回復する確率
const double DELTA = 0.01;   // 死亡する確率(自分で決めた値)

enum State { S = 0, I, R, D };

int main() {
    random_device rnd;
    mt19937 mt(rnd());
    uniform_int_distribution<> posY(1, H);
    uniform_int_distribution<> posX(1, W);
    uniform_real_distribution<> randomProbability(0.0, 1.0);

    // 外側1周はずっとSの外堀
    int board[H+2][W+2], nextBoard[H+2][W+2];
    for (int y = 0; y < H+2; y++) {
        for (int x = 0; x < W+2; x++) {
            board[y][x] = S;
            nextBoard[y][x] = S;
        }
    }

    // ランダムな2か所をIにする
    int placed = 0;
    while (placed < 2) {
        int y = posY(mt), x = posX(mt);
        if (board[y][x] == S) {
            board[y][x] = I;
            placed++;
        }
    }

    ofstream fout("sird.csv");
    fout << "t,S,I,R,D" << endl;

    int t = 0;
    while (true) {
        // 個数を数える
        int cntS = 0, cntI = 0, cntR = 0, cntD = 0;
        for (int y = 1; y <= H; y++) {
            for (int x = 1; x <= W; x++) {
                if (board[y][x] == S)      cntS++;
                else if (board[y][x] == I) cntI++;
                else if (board[y][x] == R) cntR++;
                else                       cntD++;
            }
        }

        // 割合を書く
        double total = H * W;
        fout << t << "," << cntS / total << "," << cntI / total << ","
             << cntR / total << "," << cntD / total << endl;

        if (cntI == 0) break;   // 感染者がいなくなったら終了

        // 次の状態を作る
        for (int y = 1; y <= H; y++) {
            for (int x = 1; x <= W; x++) {
                if (board[y][x] == S) {
                    int n = 0;
                    for (int v = y - 1; v <= y + 1; v++) {
                        for (int u = x - 1; u <= x + 1; u++) {
                            if (board[v][u] == I) n++;   // Dは感染させない
                        }
                    }
                    double p = 1 - pow(1 - BETA, n);
                    if (randomProbability(mt) < p) nextBoard[y][x] = I;
                    else              nextBoard[y][x] = S;
                } else if (board[y][x] == I) {
                    double randomValue = randomProbability(mt);  // 乱数は1回だけ
                    if (randomValue < DELTA) {
                        nextBoard[y][x] = D;
                    } else if (randomValue < DELTA + GAMMA) {
                        nextBoard[y][x] = R;
                    } else {
                        nextBoard[y][x] = I;
                    }
                } else {
                    nextBoard[y][x] = board[y][x];             // RとDはそのまま
                }
            }
        }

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