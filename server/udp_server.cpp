#include "udp_server.h"
#include "data.h"

//在构造函数中不要做有风险的事
// UdpServer::UdpServer(uint16_t _port,const char *ip,int db_port, const char *db_name, const char *user_name, const char *password, int maxconn, int timeout = 5)
//   :port(_port),is_run(false),
//   con_pool(ip,db_port,db_name,user_name,password,maxconn,timeout)
// {
// }
UdpServer::UdpServer(short port):
 socket_(io_context_, udp::endpoint(udp::v4(), port)),
 pool_("172.22.9.223",3306,"chat_system","root","root",3,5)
{
  do_recv();
}
void UdpServer::do_recv()
{
  // udp::endpoint sender_endpoint;
  socket_.async_receive_from(
        boost::asio::buffer(data_, max_length), sender_endpoint,
        [this](boost::system::error_code ec, std::size_t bytes_recvd)
        {
          if(!ec)
          {
            data_[bytes_recvd]=0;
            std::string str=data_;
            Data d;
            d.Unserialize(str);
            std::cout<<d<<std::endl;
            // printf("[%ld]:%s\n",bytes_recvd,d.message.c_str());
            io_context_.post(std::bind(&UdpServer::DealPacket,this,sender_endpoint,d));
            do_recv();
            // online.insert({d.nick_name,sender_endpoint});
            // pool.PutData(d);
            // do_broadcast(bytes_recvd);
          }
          else
          {
            do_recv();
          }
        });
}





  void UdpServer::do_send(udp::endpoint ep,Data d)
  {
    std::string packet;
    d.Serialize(packet);
    socket_.async_send_to(
        boost::asio::buffer(packet),ep,
        [this](boost::system::error_code ec, std::size_t bytes_sent)
        {

          if(!ec)          do_recv();
          else printf("[ERR] %s",ec.message().c_str());
        });
  }



//服务器向在线列表中的所有人发送消息
void UdpServer::do_broadcast(Data d)
{
  // std::string mess;
  // //从数据池中取到数据
  // pool.GetMess(mess);
  std::string packet;
  d.Serialize(packet);

  //遍历map,向map中的所有好友发送消息(实现转发功能)
  std::map<std::string, udp::endpoint>::iterator it = online.begin();
  for( ; it != online.end() ; it++ )
  {
    // SendData(mess, it->second);//value-->sockaddr
    socket_.async_send_to(
        boost::asio::buffer(packet), it->second,
        [this](boost::system::error_code ec, std::size_t bytes_sent)
        {
          if(ec)   std::cout<<ec.message()<<std::endl;
        });
  }
}

void UdpServer::do_broadcast_except_self(udp::endpoint ep, Data d)
{
  std::string packet;
  d.Serialize(packet);

  //遍历map,向map中的所有好友发送消息(实现转发功能)
  std::map<std::string, udp::endpoint>::iterator it = online.begin();
  for( ; it != online.end() ; it++ )
  {
    if(it->second!=ep){
      socket_.async_send_to(
          boost::asio::buffer(packet), it->second,
          [this](boost::system::error_code ec, std::size_t bytes_sent)
          {
            if(ec)   std::cout<<ec.message()<<std::endl;
          });
    }
  }
}

void UdpServer::Run()
{
  boost::asio::signal_set signals(io_context_, SIGINT, SIGTERM);

// 异步等待信号
  signals.async_wait([this](const boost::system::error_code& ec, int signal){
    if (!ec) {
      if (signal == SIGINT || signal == SIGTERM){
        std::cout << "收到 SIGINT，准备退出...\n";
        io_context_.stop();
      };

    }
  });
  t_=std::thread([this](){
    io_context_.run();
  });
  t_.join();
  std::cout << "收到 SIGINT，成功退出...\n";
}

UdpServer::~UdpServer()
{
}
