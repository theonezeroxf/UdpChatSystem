// #include "data.h"
// #include "udp_client.h"
// #include "loginWindow.h"
// #include "window.h"
// class ChatClient{
// public:
//     ChatClient(std::string server_ip, uint16_t server_port);
//     ~ChatClient();
//     bool Login(std::string nickname,std::string school,std::string password);
//     bool Regist(std::string nickname,std::string school,std::string password);
//     void Leave();
//     void SendMsg(std::string content);
//     void RecvMsg(std::string content);
//     void Run();
// private:
//     UdpClient uc_;
//     Data  data_;

//     LoginWindow login_win_;
//     Window chat_win_;

//     bool login_success;
    
// };