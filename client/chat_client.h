#include "data.h"
#include "udp_client.h"
#include "loginWindow.h"
#include "chat_window.h"
#include <signal.h>
class ChatClient:public UdpClient{
public:
    ChatClient(std::string server_ip, std::string server_port);
    ~ChatClient();
    
    void dealPacket(Data d) override;
    void Run();
    void RunLogin();
    void RunChat();
private:

    LoginWindow login_win_;
    ChatWindow chat_win_;
    boost::asio::signal_set signals_; 
};