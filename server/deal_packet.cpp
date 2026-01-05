#include "udp_server.h"
#include "data.h"

void UdpServer::DealPacket(udp::endpoint sender_endpoint,Data d)
{
    if(d.type=="regist"){
        DealRegist(sender_endpoint,d);
    }if(d.type=="login"){
        DealLogin(sender_endpoint,d);
    }else if(d.type=="quit"){
        DealQuit(sender_endpoint,d);
    }else{
        // online.insert({d.nick_name,sender_endpoint});
        do_broadcast(d);
    }
}

void UdpServer::DealLogin(udp::endpoint sender_endpoint, Data d)
{
    Connection con(pool_);
    char sql[128];
    sprintf(sql,"insert into user_info (nickname,password,school) values ('%s','%s','%s');",d.nick_name,d.message,d.school);
    auto query_res=con.query(sql);
    if(query_res->_is_success){
        d.type="login_ok";
        online.insert({d.nick_name,sender_endpoint});
    }else{
        d.type="login_fail";
    }
    do_send(sender_endpoint,d);
}

void UdpServer::DealQuit(udp::endpoint sender_endpoint, Data d)
{
    auto it=online.find(d.nick_name);
    if(it!=online.end()){
        online.erase(it);
        printf("[INFO] %s quit\n",d.nick_name);
    }
}

void UdpServer::DealRegist(udp::endpoint sender_endpoint, Data d)
{
    Connection con(pool_);
    char sql[128];
    sprintf(sql,"insert into user_info (nickname,password,school) values ('%s','%s','%s');",d.nick_name,d.message,d.school);
    bool ret=con.insert_delete_update(sql);
    if(ret){
        d.type="regist_ok";
    }else{
        d.type="regist_fail";
    }
    do_send(sender_endpoint,d);
}
