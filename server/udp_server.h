#pragma once 

#include <iostream>
#include  <map>
#include <string>
#include <stdlib.h>
#include <thread>
#include <boost/asio.hpp>
#include "data.h"
#include "connection_pool.h"
#include "connection.h"
#define SIZE 1024 //发送信息的最大长度
using boost::asio::ip::udp;
class UdpServer
{
public:
  // UdpServer(uint16_t _port,const char *ip,int db_port, const char *db_name, const char *user_name, const char *password, int maxconn, int timeout = 5);
  UdpServer(short port);

  //服务器收数据
  void do_recv();
  //服务器向目的地址单向发送消息
  void do_send(udp::endpoint ep,Data d);
  //服务器向在线列表中的所有人发送消息
  void do_broadcast(Data d);
  void do_broadcast_except_self(udp::endpoint ep,Data d);

  void Run();

  void DealPacket(udp::endpoint sender_endpoint,Data d);
  void DealLogin(udp::endpoint sender_endpoint,Data d);
  void DealQuit(udp::endpoint sender_endpoint,Data d);
  void DealRegist(udp::endpoint sender_endpoint,Data d);

  // void DealTxt(Data d);

  ~UdpServer();

private:
  boost::asio::io_context io_context_;
  udp::socket socket_;
  std::thread t_;

  udp::endpoint sender_endpoint;

  enum { max_length = 1024 };
  char data_[max_length];
  

  // DataPool pool; // 数据池
  ConnectionPool pool_;
  std::map<std::string, udp::endpoint> online;// 在线列表
  std::atomic_bool is_run;
};
