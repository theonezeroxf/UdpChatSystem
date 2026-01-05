#include <ncurses.h>
#include <string.h>

#define WIDTH 45
#define HEIGHT 12

void draw_interface(WINDOW *win, int highlight_btn, char *user, char *pass) {
    werase(win);
    box(win, 0, 0);
    mvwprintw(win, 1, (WIDTH - 12) / 2, "Welcome to UdpChatSystem");
    mvwhline(win, 2, 1, ACS_HLINE, WIDTH - 2);

    // 绘制输入内容（如果已有）
    mvwprintw(win, 4, 6, "nickname: %s", user);
    mvwprintw(win, 6, 6, "school: ");
    for(int i = 0; i < strlen(pass); i++) waddch(win, '*');

    // 绘制底部按钮：左右排列
    const char *btn1 = "[ login ]";
    const char *btn2 = "[ regist ]";
    int btn_y = 9;
    int btn1_x = 8;
    int btn2_x = WIDTH - strlen(btn2) - 8;

    if (highlight_btn == 0) wattron(win, A_REVERSE);
    mvwprintw(win, btn_y, btn1_x, "%s", btn1);
    wattroff(win, A_REVERSE);

    if (highlight_btn == 1) wattron(win, A_REVERSE);
    mvwprintw(win, btn_y, btn2_x, "%s", btn2);
    wattroff(win, A_REVERSE);

    wrefresh(win);
}

int main() {
    char username[20] = {0};
    char password[20] = {0};
    int ch, i = 0;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(1); // 显示光标

    int starty = (LINES - HEIGHT) / 2;
    int startx = (COLS - WIDTH) / 2;
    WINDOW *win = newwin(HEIGHT, WIDTH, starty, startx);
    keypad(win, TRUE);

    // 1. 输入用户名
    draw_interface(win, -1, username, password); // -1 表示还没到按钮环节
    echo();
    mvwgetnstr(win, 4, 14, username, 19);
    noecho();

    // 2. 输入密码
    i = 0;
    while (1) {
        draw_interface(win, -1, username, password);
        wmove(win, 6, 14 + i);
        ch = wgetch(win);
        if (ch == '\n' || ch == '\r') break;
        if ((ch == KEY_BACKSPACE || ch == 127 || ch == '\b') && i > 0) {
            password[--i] = '\0';
        } else if (i < 19 && ch >= 32 && ch <= 126) {
            password[i++] = ch;
        }
    }

    // 3. 选择登录或注册 (左右切换)
    int btn_sel = 0; // 0 为登录, 1 为注册
    curs_set(0);    // 进入按钮选择，隐藏光标
    while (1) {
        draw_interface(win, btn_sel, username, password);
        ch = wgetch(win);
        if (ch == KEY_LEFT) btn_sel = 0;
        else if (ch == KEY_RIGHT) btn_sel = 1;
        else if (ch == 10) break; // Enter 确认
    }

    // 4. 结果展示
    werase(win);
    box(win, 0, 0);
    mvwprintw(win, HEIGHT/2, (WIDTH - 20)/2, "exectuting: %s...", (btn_sel == 0 ? "login" : "regist"));
    mvwprintw(win, HEIGHT/2 + 1, (WIDTH - 15)/2, "nickname: %s", username);
    wrefresh(win);
    
    getch();
    endwin();
    return 0;
}