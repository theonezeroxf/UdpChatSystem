#pragma once 

#include <iostream>
#include <sys/socket.h>
#include <sys/types.h>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <boost/asio.hpp>
#include <thread>
#include <atomic>
#include "data.h"

#define SIZE 1024 //发送信息的最大长度
using boost::asio::ip::udp;
class UdpClient
{
public:
  UdpClient(std::string server_ip, std::string server_port);

  void Start();

  //客户端发送数据
  void do_recv();
  void do_send(Data d);

  void do_blocking_send(Data d);
  void do_blocking_recv(Data& d);

  //客户端收数据
  virtual void dealPacket(Data d);
  // virtual void dealRegist(Data d);
  // virtual void dealLogin(Data d);
  // virtual void dealTxt(Data d);

  ~UdpClient();

public:
  boost::asio::io_context io_context_;
  std::thread t_; 
  std::atomic_bool is_runing_;
private:

  udp::socket sock_;
  udp::endpoint server_ep_;
  // server_addr;
  char buf_[SIZE];

  bool login_success_;
};
