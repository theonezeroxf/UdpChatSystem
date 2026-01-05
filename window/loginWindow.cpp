// #include "loginWindow.h"

// LoginWindow::LoginWindow():highlight_btn(0)
// {
//     initscr();
//     keypad(stdscr,true);
//     curs_set(1);
//     cbreak();
// }

// LoginWindow::~LoginWindow()
// {
//     endwin();
// }

// void LoginWindow::DrawHeader()
// {
//   int y = 0;
//   int x = 0;
//   int h = LINES / 5;
//   int w = COLS;

//   header_win_ = newwin(h, w, y, x);
//   box(header_win_, '+', '=');//绘制边框+代表列=代表行
//   std::string head_tips="===User Login/Regist==";
//   PutWindow(header_win_,y+h/2,w/3,head_tips);
//   wrefresh(header_win_);//刷新边框
// }

// void LoginWindow::DrawNickName()
// {
//   int y = LINES*2 / 5;
//   int x = 0;
//   int h = LINES / 5;
//   int w = COLS;

//   nickname_win_ = newwin(h, w, y, x);
//   box(nickname_win_, '|', '-');//绘制边框+代表列=代表行
//   wrefresh(nickname_win_);//刷新边框
// }


// void LoginWindow::DrawPassword()
// {  int y = LINES*3 / 5;
//   int x = 0;
//   int h = LINES / 5;
//   int w = COLS;

//   password_win_ = newwin(h, w, y, x);
//   box(password_win_, '|', '-');//绘制边框+代表列=代表行
//   wrefresh(password_win_);//刷新边框

// }

// void LoginWindow::DrawChoice()
// {
//     int y = LINES*4 / 5;;
//     int x = 0;
//     int h = LINES / 5;
//     int w = COLS;
//     choice_win_=newwin(h, w, y, x);
//     keypad(choice_win_,true);
//     const char *btn1 = "[ login ]";
//     const char *btn2 = "[ regist ]";
//     // int btn_y = 9;
//     // int btn1_x = 8;
//     // int btn2_x = w - strlen(btn2) - 8;
//     printf("choice:%c",highlight_btn);
//     if (highlight_btn == 0) wattron(choice_win_, A_REVERSE);
//     mvwprintw(choice_win_, 0, 0, "%s", btn1);
//     wattroff(choice_win_, A_REVERSE);

//     if (highlight_btn == 1) wattron(choice_win_, A_REVERSE);
//     mvwprintw(choice_win_, 0, COLS/2, "%s", btn2);
//     wattroff(choice_win_, A_REVERSE);

//     wrefresh(choice_win_);
// }

// void LoginWindow::PutWindow(WINDOW *w, int y, int x,std::string& message)
// {
//   //将光标移至矩形框并向该矩形框写入字符串
//   mvwaddstr(w, y, x, message.c_str());
//   wrefresh(w);//刷新边框
// }
// //从矩形框中获得数据
// void LoginWindow::GetWindow(WINDOW *w, std::string &out_string)
// {
//   char buf[SIZE];
//   wgetnstr(w, buf, SIZE);
//   out_string = buf;
// }
// void LoginWindow::GetChoiceWindow(WINDOW *w, std::string &out_string)
// {
//     int ch;
//     curs_set(0);
    
//     keypad(w,true);
//     while (1) {
//         DrawChoice();
//         ch = wgetch(choice_win_);
//         if (ch == KEY_LEFT) highlight_btn = 0;
//         else if (ch == KEY_RIGHT) highlight_btn = 1;
//         else if (ch == 10) break; // Enter 确认
//     }
//     keypad(w,false);
//     out_string=highlight_btn==0?"login":"regist";
// }
// void LoginWindow::Init()
// {
//   DrawHeader();
//   DrawNickName();
//   DrawPassword();
//   DrawChoice();
// }
// Data LoginWindow::Run()
// {
//   char buf[SIZE];
//   std::string tips="nickname: ";
//   std::string nickname;
//   std::string password;
//   std::string choice;
 
//     wrefresh(header_win_);
//     PutWindow(nickname_win_,1,2,tips);
//     GetWindow(nickname_win_,login_data_.nick_name);
//     tips+=login_data_.nick_name;
//     PutWindow(nickname_win_,1,2,tips);
//     tips="password: ";
//     PutWindow(password_win_,1,2,tips);
//     GetWindow(password_win_,login_data_.message);
//     tips+=login_data_.message;
//     PutWindow(password_win_,1,2,tips);

//     // DrawChoice();
//     GetChoiceWindow(choice_win_,login_data_.type);
//     return login_data_;
  
// }
