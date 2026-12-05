#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <string>
#include <thread>
#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#endif

constexpr int W = 64, H = 22, P = 5, Target = 7;
struct Game {
    int left = 8, right = 8, a = 0, b = 0;
    double x = W/2, y = H/2, vx = .65, vy = .28;
    int pause = 30;
    void serve(int direction) {
        x = W/2; y = H/2; vx = direction * .65;
        vy = (a+b)%2 ? -.28 : .28; pause = 30;
    }
    void move(char key) {
        if (key == 'w') --left;
        if (key == 's') ++left;
        if (key == 'i') --right;
        if (key == 'k') ++right;
        left = std::clamp(left, 1, H-P-1);
        right = std::clamp(right, 1, H-P-1);
    }
    void tick() {
        if (a >= Target || b >= Target) return;
        if (pause > 0) { --pause; return; }
        double nx = x+vx, ny = y+vy;
        if (ny < 1 || ny > H-2) {
            vy = -vy;
            ny = std::clamp(ny, 1.0, double(H-2));
        }
        auto bounce = [&](int paddle, int direction) {
            vx = direction * std::min(1.5, std::abs(vx)*1.07);
            vy = std::clamp((ny-(paddle+(P-1)/2.0))*.29, -.85, .85);
            nx = direction > 0 ? 3 : W-4;
        };
        if (vx < 0 && x >= 2 && nx <= 2 && ny >= left-.5 && ny <= left+P-.5)
            bounce(left, 1);
        if (vx > 0 && x <= W-3 && nx >= W-3 && ny >= right-.5 && ny <= right+P-.5)
            bounce(right, -1);
        x = nx; y = ny;
        if (x < 1) { ++b; serve(-1); }
        else if (x > W-2) { ++a; serve(1); }
    }
    std::string render() const {
        std::string frame = "PADDLE RALLY   " + std::to_string(a) + " : " + std::to_string(b) + "\n";
        for (int row=0; row<H; ++row) {
            for (int col=0; col<W; ++col) {
                char c = ' ';
                if (row==0 || row==H-1) c='-';
                else if (col==0 || col==W-1) c='|';
                else if (col==W/2 && row%2==0) c=':';
                if ((col==2 && row>=left && row<left+P) ||
                    (col==W-3 && row>=right && row<right+P)) c='#';
                if (col==std::lround(x) && row==std::lround(y)) c='O';
                frame += c;
            }
            frame += '\n';
        }
        frame += "W/S: left   I/K: right   R: restart   Q: quit\n";
        if (a>=Target || b>=Target) frame += a>=Target ? "Left wins! Press R.\n" : "Right wins! Press R.\n";
        else frame += pause ? "Get ready...\n" : "First to 7 wins.\n";
        return frame;
    }
};
struct Terminal {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD oldMode = 0;
    Terminal() { GetConsoleMode(out,&oldMode); SetConsoleMode(out,oldMode|ENABLE_VIRTUAL_TERMINAL_PROCESSING); }
    ~Terminal() { std::cout << "\033[?25h" << std::flush; SetConsoleMode(out,oldMode); }
    int key() { return _kbhit() ? _getch() : -1; }
#else
    termios old{};
    Terminal() { tcgetattr(STDIN_FILENO,&old); termios raw=old; raw.c_lflag &= ~(ICANON|ECHO); tcsetattr(STDIN_FILENO,TCSANOW,&raw); }
    ~Terminal() { tcsetattr(STDIN_FILENO,TCSANOW,&old); std::cout << "\033[?25h" << std::flush; }
    int key() {
        fd_set f; FD_ZERO(&f); FD_SET(STDIN_FILENO,&f); timeval t{};
        unsigned char c;
        return select(STDIN_FILENO+1,&f,nullptr,nullptr,&t)>0 && read(STDIN_FILENO,&c,1)==1 ? c : -1;
    }
#endif
};
int main(int argc, char** argv) {
    if (argc>1 && std::string(argv[1])=="--test") {
        Game g; for(int i=0;i<50;++i) g.move('w');
        if(g.left!=1) return 1;
        g.pause=0; g.x=2.4; g.y=2; g.vx=-.65; g.vy=0; g.tick();
        if(g.vx<=0 || g.b!=0) return 2;
        g.x=1.1; g.y=18; g.vx=-.65; g.tick();
        if(g.b!=1 || g.pause!=30) return 3;
        g.b=Target; double old=g.x; g.tick();
        if(g.x!=old) return 4;
        std::cout<<"All tests passed.\n"; return 0;
    }
    Terminal terminal;
    Game game;
    std::cout<<"\033[2J\033[?25l";
    while(true) {
        for(int key; (key=terminal.key())!=-1;) {
            if(key=='q'||key=='Q') return 0;
            if(key=='r'||key=='R') game=Game{};
            else game.move(char(key));
        }
        game.tick();
        std::cout<<"\033[H"<<game.render()<<"\033[J"<<std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(35));
    }
}
