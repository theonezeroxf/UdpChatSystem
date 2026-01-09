#pragma once 
#include <vector>
#include <string>
#include <algorithm>
#include "window.h"
#include "data.h"
class ChatWindow:public Window {

public:
    ChatWindow();
    ~ChatWindow();
    void Init();
    void Run(Data& d);

    void AppendPakcet(Data d);
    void AppendMessage(std::string message);
    void AppendOnline(std::string online);
    void RemoveOnline(std::string online);
    void GetOnlineInput(std::string& send_idx);

private:
    static constexpr int MAX_MESSAGE=20;
    std::vector<std::string> messages;
    std::vector<std::string> onlines;
    size_t cur_message_idx;

};