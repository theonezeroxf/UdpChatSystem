// #pragma once 

// #include <iostream>
// #include <ncurses.h>
// #include <cstring>
// #include "data.h"
// #define SIZE 1024

// class LoginWindow
// {
// public:
//   LoginWindow();
//   ~LoginWindow();
//   //绘制4个窗口
//   void DrawHeader();
//   void DrawNickName();
//   void DrawPassword();
//   void DrawChoice();
  
//   void Init();
//   Data Run();


//   //向该窗口写入字符串(y:高度,纵坐标 x:宽度,横坐标)
//   void PutWindow(WINDOW *w, int y, int x,std::string& message);  
//   //从该窗口获得字符串
//   void GetWindow(WINDOW *w, std::string &out_string);
//   void GetChoiceWindow(WINDOW *w, std::string &out_string);

//   //获得4个窗口的句柄
//   // WINDOW* GetNickWin();
//   // WINDOW* GetPasswordWin();
//   // WINDOW* GetChoiceWin();

// private:
//   WINDOW *header_win_;
//   WINDOW *nickname_win_;
//   WINDOW *password_win_;
//   WINDOW *choice_win_;
//   int highlight_btn;
// public:
//   Data login_data_;
//   // WINDOW *online;
// };
