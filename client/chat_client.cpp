#include "chat_client.h"
// bool is_runing=true;
// void quit(int sig){
//     is_runing=false;
//     printf("recv SIGINT");
// };
extern Data gd;
ChatClient::ChatClient(std::string server_ip, std::string server_port)
    :UdpClient(server_ip,server_port),
      signals_(io_context_, SIGINT, SIGTERM)
{
    // uc=UdpClient(server_ip,server_port);
    // uc_.InitClient();
    // data_.nick_name="none";
    // data_.school="none";
    // data_.message="none";
    // data_.type="none";
    
    // login_win_.Init();
    // chat_win_.Init();
}

ChatClient::~ChatClient()
{
    printf("ChatClient::~ChatClient() \n");
}

void ChatClient::dealPacket(Data d)
{
    // update_user
    if(d.type=="update_user"){
        chat_win_.AppendOnline(d.nick_name);
    }else if(d.type=="quit"){
        chat_win_.RemoveOnline(d.nick_name);
    }else{
        chat_win_.AppendPakcet(d);
    }
}

void ChatClient::Run()
{
    // signal(SIGINT,quit);
    // char res[128];
    signals_.async_wait([this](const boost::system::error_code& ec, int signal){
        if (!ec) {
            if (signal == SIGINT || signal == SIGTERM){
                std::cout << "收到 SIGINT，准备退出...,double enter Confirm\n";
                io_context_.stop();
                gd.type="quit";
                gd.message="";
                gd.school="all";
                do_send(gd);
                is_runing_=false;
                
            };
        }
    });
    RunLogin();
    if(gd.type=="login_ok"){
        login_win_.~LoginWindow();
        RunChat();
    }else if(gd.type=="regist_ok"){
        // login_win_.~LoginWindow();
        char res[128]="regist success!!!\n";
        write(1,res,strlen(res));
    }else{
        // login_win_.~LoginWindow();
        char res[128]="login fail...\n";
        write(1,res,strlen(res));
    }

}

void ChatClient::RunLogin()
{
    login_win_.Init();
    gd=login_win_.Run();
    gd.school="none";
    UdpClient::do_blocking_send(gd);
    UdpClient::do_blocking_recv(gd);
    
}

void ChatClient::RunChat()
{
    // Data d(gd);
    UdpClient::Start();
    chat_win_.Init();
    while(is_runing_){
        chat_win_.Run(gd);
        if(!is_runing_) break;
        do_send(gd);
    }
    t_.join();
}
