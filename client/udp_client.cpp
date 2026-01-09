#include "udp_client.h"

UdpClient::UdpClient(std::string server_ip, std::string server_port)
  :sock_(io_context_,udp::endpoint(udp::v4(), 0))
{

  udp::resolver resolver(io_context_);
  udp::resolver::results_type endpoints =
      resolver.resolve(udp::v4(), server_ip, server_port);
  server_ep_=*endpoints.begin();
}

void UdpClient::Start()
{
  is_runing_=true;
  do_recv();
//   boost::asio::signal_set signals((io_context_, SIGINT, SIGTERM));
// // 异步等待信号
//   signals.async_wait([this](const boost::system::error_code& ec, int signal){
//     if (!ec) {
//       if (signal == SIGINT || signal == SIGTERM){
//         std::cout << "收到 SIGINT，准备退出...\n";
//         io_context_.stop();
//         is_runing_=false;
//       };
//     }
//   });
  t_=std::thread([this](){
    io_context_.run();
  });
  // t_.join();
}

void UdpClient::dealPacket(Data d)
{
  if(d.type=="login_ok"){
    login_success_=true;
  }else{
    printf("[Packet ] %s",d.message.c_str());
  }
}

void UdpClient::do_recv()
{
  // size_t bytes_recvd= sock_.receive_from(
  //   boost::asio::buffer(buf_, SIZE), server_ep_);
  // buf_[bytes_recvd]='\0';
  // std::string packet=buf_;
  // Data d;
  // io_context_.post(std::bind(&UdpClient::dealPacket,this,d));
  sock_.async_receive_from(
    boost::asio::buffer(buf_,SIZE),
    server_ep_,
    [this](boost::system::error_code ec, std::size_t bytes_recvd){
      if(!ec){
        buf_[bytes_recvd]='\0';
        std::string packet=buf_;
        Data d;
        d.Unserialize(packet);
        io_context_.post(std::bind(&UdpClient::dealPacket,this,d));
        do_recv();
      }else{
        do_recv();
      }
  });
}

void UdpClient::do_send(Data d)
{
  std::string packet;
  d.Serialize(packet);
  sock_.async_send_to(
    boost::asio::buffer(packet),
    server_ep_,
    [this](boost::system::error_code ec, std::size_t bytes_recvd){
      if(ec) printf("[ERR] %s",ec.message().c_str());
    });
}

void UdpClient::do_blocking_send(Data d)
{
    std::string packet;
    d.Serialize(packet);
    sock_.send_to(boost::asio::buffer(packet),server_ep_);
}

void UdpClient::do_blocking_recv(Data &d)
{
  size_t recv_byted=sock_.receive_from(boost::asio::buffer(buf_,SIZE),server_ep_);
  buf_[recv_byted]='\0';
  std::string packet=buf_;
  d.Unserialize(packet);
}

UdpClient::~UdpClient()
{
  // close(sock);
  // t_.join();
  printf("UdpClient::~UdpClient()\n");
  sock_.close();
}

