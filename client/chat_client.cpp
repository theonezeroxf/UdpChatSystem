// #include "chat_client.h"

// ChatClient::ChatClient(std::string server_ip, uint16_t server_port)
// :uc_(server_ip,server_port)
// {
//     // uc=UdpClient(server_ip,server_port);
//     uc_.InitClient();
//     data_.nick_name="none";
//     data_.school="none";
//     data_.message="none";
//     data_.type="none";

//     login_win_.Init();
// }

// ChatClient::~ChatClient()
// {
//     uc_.~UdpClient();
// }

// bool ChatClient::Login(std::string nickname, std::string school, std::string password)
// {
//     data_.nick_name=nickname;
//     data_.school=school;
//     data_.message=password;
//     data_.type="login";
//     std::string packet;
//     data_.Serialize(packet);
//     uc_.SendData(packet);

//     packet="";
//     uc_.RecvData(packet);
//     data_.Unserialize(packet);
//     if(data_.message=="OK") return true;
//     return false;
// }

// bool ChatClient::Regist(std::string nickname, std::string school, std::string password)
// {    data_.nick_name=nickname;
//     data_.school=school;
//     data_.message=password;
//     data_.type="regist";
//     std::string packet;
//     data_.Serialize(packet);
//     uc_.SendData(packet);

//     packet="";
//     uc_.RecvData(packet);
//     data_.Unserialize(packet);
//     if(data_.message=="OK") return true;
//     return false;
// }

// void ChatClient::Leave()
// {
//     data_.type="quit";
//     data_.message="none";
//     std::string packet;
//     data_.Serialize(packet);
//     uc_.SendData(packet);
// }

// void ChatClient::SendMsg(std::string content)
// {
//     data_.type="msg";
//     data_.message=content;
//     std::string packet;
//     data_.Serialize(packet);
//     uc_.SendData(packet);
// }

// void ChatClient::RecvMsg(std::string content)
// {
//     // data_.message="";
//     std::string packet="";
//     uc_.RecvData(packet);
//     data_.Unserialize(packet);
    
// }

// void ChatClient::Run()
// {
    
//     while(!login_success){
//         Data login_data=login_win_.Run();
//         uc_.SendData(login_data);
//         // uc_.SendData()
//     }
// }
