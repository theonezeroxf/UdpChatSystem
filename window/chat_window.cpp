#include "chat_window.h"

ChatWindow::ChatWindow():cur_message_idx(0)
{
    messages.reserve(MAX_MESSAGE);
    onlines.push_back("all");
    curs_set(1);
    keypad(stdscr,true);
    cbreak();
}

ChatWindow::~ChatWindow()
{
    printf("ChatWindow::~ChatWindow() \n");
}

void ChatWindow::Init()
{
    Window::Init();
}

void ChatWindow::Run(Data& d)
{
    static std::string title = "Welcome To My ChatRoom";
    int y,x;
    static int pos=0;

    static std::string tips = "Please Enter$ ";
    static std::string input_str;
    DrawHeader();
    getmaxyx(GetHeader(), y, x);//获得该窗口的行和列
    PutWindow(GetHeader(),y/2,(++pos)%x,title);

    // chat_win_.DrawOnline();
    GetOnlineInput(d.school);

    d.type="txt";
    DrawInput();
    PutWindow(GetInput(),1,2,tips);
    GetWindow(GetInput(),d.message);
    // d.message=input_str;
    AppendMessage("me<"+d.nick_name+">]"+d.message);
    DrawInput();
    PutWindow(GetInput(),1,2,tips);
}

void ChatWindow::AppendPakcet(Data d)
{   
    AppendOnline(d.nick_name);
    AppendMessage("sender<"+d.nick_name+">:"+d.message);
}

void ChatWindow::AppendMessage(std::string message)
{
    if(message=="") return;
    if(cur_message_idx<MAX_MESSAGE){
        messages[cur_message_idx++]=message;
        for(size_t i=0;i<cur_message_idx;i++){
            PutWindow(GetOutput(), i+1, 2, messages[i]);
        }
    }else{
        //cur_message_idx>=MAX_MESSAGE
        messages[(cur_message_idx++)%MAX_MESSAGE]=message;
        for(int n=MAX_MESSAGE;n>0;n--){
            // [~,cur_message_idx)
            size_t idx=(cur_message_idx+MAX_MESSAGE-n)%MAX_MESSAGE;
            PutWindow(GetOutput(),MAX_MESSAGE-n+1,3,messages[idx]);
        }
    }

}

void ChatWindow::AppendOnline(std::string online)
{   
    auto it=std::find(onlines.begin(),onlines.end(),online);
    if(it!=onlines.end()) return; 
    onlines.push_back(online);
    for(size_t j = 0; j < onlines.size(); j++)
    {
        PutWindow(GetOnline(), j+1, 2, onlines[j]);
    }
}

void ChatWindow::RemoveOnline(std::string online)
{
    auto it=std::find(onlines.begin(),onlines.end(),online);
    if(it==onlines.end()) return; 
    onlines.erase(it);
    DrawOnline();
    for(size_t j = 0; j < onlines.size(); j++)
    {
        PutWindow(GetOnline(), j+1, 2, onlines[j]);
    }
}

void ChatWindow::GetOnlineInput(std::string& dst_name)
{
    int ch;
    int send_idx=0;

    int y = LINES / 5;
    int x = COLS*3 / 4;
    int h = LINES*3 / 5;
    int w = COLS/4;
    // WINDOW* online_win=GetOnline();
    keypad(GetOnline(),true);
    while (1) {
        for(int i=0;i<onlines.size();i++) mvwprintw(GetOnline(),i+1,2,onlines[i].c_str());
        wattron(GetOnline(),A_REVERSE);
        mvwprintw(GetOnline(),send_idx+1,2,onlines[send_idx].c_str());
        wattroff(GetOnline(),A_REVERSE);
        ch = wgetch(GetOnline());
        if (ch == KEY_LEFT || ch==KEY_UP ) send_idx=std::max(0,send_idx-1);
        else if (ch == KEY_RIGHT ||ch==KEY_DOWN ) send_idx=std::min(send_idx+1,static_cast<int>(onlines.size()-1));
        else if (ch == 10) break; // Enter 确认
    }
    
    keypad(GetOnline(),false);
    dst_name=onlines[send_idx];
}
