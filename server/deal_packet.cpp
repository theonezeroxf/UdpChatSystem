#include "udp_server.h"
#include "data.h"
/**
 * @brief type=login,regist,txt,update_user,quit
 * 
 * @param sender_endpoint 
 * @param d 
 */

void UdpServer::DealPacket(udp::endpoint sender_endpoint,Data d)
{
    if(d.type=="regist"){
        DealRegist(sender_endpoint,d);
    }if(d.type=="login"){
        DealLogin(sender_endpoint,d);
    }else if(d.type=="quit"){
        DealQuit(sender_endpoint,d);
    }else if(d.type=="txt" && d.school!="all"){
        auto it=online.find(d.school);
        if(it!=online.end()) do_send(online[d.school],d);
        else do_broadcast_except_self(sender_endpoint,d);
        // else do_broadcast(d);
    }else{
        // online.insert({d.nick_name,sender_endpoint});
        // do_broadcast(d);
        do_broadcast_except_self(sender_endpoint,d);
    }
}

void UdpServer::DealLogin(udp::endpoint sender_endpoint, Data d)
{
    Connection con(pool_);
    char sql[128];
    sprintf(sql,"select nickname,password from user_info where nickname='%s' and password='%s';",
        d.nick_name.c_str(),d.message.c_str());
    write(1,sql,strlen(sql));
    auto query_res=con.query(sql);
    if(query_res->_is_success){
        d.type="login_ok";
        online.insert({d.nick_name,sender_endpoint});
        do_send(sender_endpoint,d);
        for(auto [k,v]:online){
            d.type="update_user";
            d.nick_name=k;
            d.message="";
            do_broadcast(d);
        }
    }else{
        d.type="login_fail";
        do_send(sender_endpoint,d);
    }

}

void UdpServer::DealQuit(udp::endpoint sender_endpoint, Data d)
{
    auto it=online.find(d.nick_name);
    if(it!=online.end()){
        online.erase(it);
        do_broadcast(d);
        printf("[INFO] %s quit\n",d.nick_name.c_str());
    }
}

void UdpServer::DealRegist(udp::endpoint sender_endpoint, Data d)
{
    Connection con(pool_);
    char sql[128];
    sprintf(sql,"insert into user_info (nickname,password) values ('%s','%s');",
        d.nick_name.c_str(),d.message.c_str());
    write(1,sql,strlen(sql));
    bool ret=con.insert_delete_update(sql);
    if(ret){
        d.type="regist_ok";
    }else{
        d.type="regist_fail";
    }
    do_send(sender_endpoint,d);
}


