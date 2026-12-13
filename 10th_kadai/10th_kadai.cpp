#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int N = 401;      
const int T = 200;      

int main() {
    int rule;
    cin >> rule;

    int cur[N], nxt[N];
    // 初期化:全部0にして、中央だけ1
    for (int i = 0; i < N; i++) {
        cur[i] = 0;
    }
    cur[(N-1)/2] = 1;

    ofstream fout("rule" + to_string(rule) + ".txt");   //きれいにファイルの名前を出してくるため。

    for (int t = 0; t <= T; t++) {
        for (int i = 0; i < N; i++) {
            if (cur[i] == 0) {
                fout << ' ';
            } else {
                fout << '#';
            }
        }
        fout << endl;

        for (int i = 0; i < N; i++) {
            int left, right;
            if (i == 0)   left = 0;  else left  = cur[i-1];//左端
            if (i == N-1) right = 0; else right = cur[i+1];//右端
            int center = cur[i];
            int k = left*4 + center*2 + right;   // 0〜7 の番号

            int r = rule;
            for (int j = 0; j < k; j++) {
                r = r / 2;                       // k回 2で割る
            }
            nxt[i] = r % 2;                      // rule の下からk桁目
        }

        for (int i = 0; i < N; i++) {
            cur[i] = nxt[i];
        }
    }
    fout.close();
    return 0;
}