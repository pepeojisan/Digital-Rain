#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <deque>
#include <thread>
#include <chrono>
#include <windows.h>
#include <conio.h>

using namespace std;
using namespace std::chrono;

static const auto ANSI = []() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE || hOut == nullptr) return 0;
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return 0;
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    return 0;
}();

vector<string> splitUTF8(const string& s) {
    vector<string> result;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = s[i];
        size_t len = (c < 0x80) ? 1 : ((c & 0xE0) == 0xC0) ? 2 : ((c & 0xF0) == 0xE0) ? 3 : ((c & 0xF8) == 0xF0) ? 4 : 1;
        result.emplace_back(s.substr(i, len));
        i += len;
    }
    return result;
}

struct Rain {
    long long spawnTick;
    int length; // head ~ tail
    int blank; // minimam blank length
};

int H = 32;
int W = 64;
long long nowTick = 0;
constexpr long long INF = 998244353;
constexpr int spawnRate = 1;
const vector<string> text = splitUTF8("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzｱｲｳｴｵｶｷｸｹｺｻｼｽｾｿﾀﾁﾂﾃﾄﾅﾆﾇﾈﾉﾊﾋﾌﾍﾎﾏﾐﾑﾒﾓﾔﾕﾖﾗﾘﾙﾚﾛﾜｦﾝｧｨｩｪｫｬｭｮｯ!@#$%^&*()-_=+[]{}<>?/\\|:;.,");
vector<deque<Rain>> rains(W); // back -> {top, bottom} -> front

int randInt(int l, int r) {
    static mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(l, r);
    return dist(rng);
}

pair<int, int> getConsoleSize() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int height = csbi.srWindow.Bottom - csbi.srWindow.Top  + 1;
    int width  = csbi.srWindow.Right  - csbi.srWindow.Left + 1;
    return {height, width};
}

int main() {

    SetConsoleOutputCP(CP_UTF8);
    cout << "\033[2J\033[?25l\033[32m";
    
    while(true) {

        auto [nH, nW] = getConsoleSize();
        if(H != nH || W != nW) {
            H = nH;
            W = nW;
            rains.resize(W);
            for(auto& col : rains){
                col.clear();
            }
            cout << "\033[2J\033[1;1H";
            this_thread::sleep_for(milliseconds(200));
        }

        auto getHead = [&](const Rain& r){
            auto now = nowTick;
            if(now < r.spawnTick) now += INF;
            return now - r.spawnTick + 1;
        };

        for(auto& col: rains) {
            if(col.empty()) continue;
            const auto& r = col.front();
            long long head = getHead(r);
            if(head > H + r.length + r.blank + 1) {
                col.pop_front();
            }
        }

        auto spawnCecker = [&]{return randInt(0, 99) < spawnRate;};
        
        for(auto& col: rains) {
            if(col.empty()) {
                if(spawnCecker()) col.push_back({nowTick, randInt(5, 15), randInt(10, 20)});
            }
            else {
                const auto& r = col.back();
                long long head = getHead(r);
                if(head > r.length + r.blank && spawnCecker()) {
                    col.push_back({nowTick, randInt(5, 15), randInt(10, 20)});
                }
            }
        }

        auto randChar = [&]{return text[randInt(0, text.size() - 1)];};

        for(int i = 0; i < W; i++) {
            for(const auto& r: rains[i]) {
                long long head = getHead(r);
                if(head <= H + 1) {
                    cout << "\033[" << head << ";" << i + 1 << "H";
                    cout << randChar();
                }
                if(head >= r.length) {
                    cout << "\033[" << head - r.length + 1 << ";" << i + 1 << "H";
                    cout << ' ';
                }
            }
        }

        if(_kbhit() && _getch() == 27) break;

        nowTick++;
        nowTick %= INF;
        this_thread::sleep_for(milliseconds(100));
    }

    cout << "\033[2J\033[1;1H\033[0m\033[?25h";
}
